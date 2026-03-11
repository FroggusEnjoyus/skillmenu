#include "House.h"
#include <algorithm>

using json = nlohmann::json;

std::vector<PlayerClass> classRegistry;

void CharSheet::populateClassRegistry(const std::string &path) {
  std::ifstream f(path);
  if (!f.good()) {
    std::cerr << "ERROR: Cannot open classes file: " << path << std::endl;
    return;
  }
  json j;
  try {
    j = json::parse(f);
  } catch (const json::parse_error &e) {
    std::cerr << "ERROR: Failed to parse classes JSON: " << e.what()
              << std::endl;
    return;
  }

  if (DEBUG_MODE)
    std::cout << "=== LOADING CLASSES ===\n";
  if (DEBUG_MODE)
    std::cout << "Skills vector size: " << skills.size() << "\n";

  classRegistry.clear();

  for (const auto &jc : j["classes"]) {
    PlayerClass pclass;
    pclass.ID = jc["id"].get<uint32_t>();
    pclass.name = jc["name"].get<std::string>();
    pclass.description = jc["description"].get<std::string>();

    pclass.favoredAttributes.clear();
    pclass.majorSkills.clear();
    pclass.minorSkills.clear();
    pclass.requiredSkills.clear();
    pclass.classPerks.clear();

    if (DEBUG_MODE)
      std::cout << "\nLoading class: " << pclass.name << " (ID " << pclass.ID
                << ")\n";

    if (jc.contains("favoredAttributes")) {
      for (const auto &attrName : jc["favoredAttributes"]) {
        pclass.favoredAttributes.push_back(
            parseAttrName(attrName.get<std::string>()));
      }
    }
    if (jc.contains("majorSkills")) {
      if (DEBUG_MODE)
        std::cout << "  JSON majorSkills: " << jc["majorSkills"].dump() << "\n";

      if (DEBUG_MODE)
        std::cout << "  Processing " << jc["majorSkills"].size()
                  << " major skills...\n";

      for (const auto &skillName : jc["majorSkills"]) {

        std::string name = skillName.get<std::string>();
        if (DEBUG_MODE)
          std::cout << "    Looking for: '" << name << "'\n";

        auto it =
            std::find_if(skills.begin(), skills.end(), [&](const Skill &s) {
              return s.name == skillName.get<std::string>();
            });

        if (it != skills.end()) {
          if (DEBUG_MODE)
            std::cout << "      FOUND! ID = " << it->ID << "\n";
          pclass.majorSkills.push_back(it->ID);
        } else {
          if (DEBUG_MODE)
            std::cout << "      NOT FOUND\n";
        }
      }
    }

    if (jc.contains("minorSkills")) {
      for (const auto &skillName : jc["minorSkills"]) {
        auto it =
            std::find_if(skills.begin(), skills.end(), [&](const Skill &s) {
              return s.name == skillName.get<std::string>();
            });
        if (it != skills.end()) {
          pclass.minorSkills.push_back(it->ID);
        }
      }
    }

    if (jc.contains("requiredSkills")) {
      for (const auto &[skillName, lvl] : jc["requiredSkills"].items()) {
        auto it =
            std::find_if(skills.begin(), skills.end(),
                         [&](const Skill &s) { return s.name == skillName; });
        if (it != skills.end()) {
          pclass.requiredSkills[it->ID] = lvl.get<float>();
        }
      }
    }

    Perk perk;
    if (jc.contains("perks")) {
      for (const auto &jp : jc["perks"]) {
        perk.ID = jp["id"].get<uint16_t>();
        perk.lvlToUnlock = jp["lvlToUnlock"].get<uint8_t>();
        perk.name = jp["name"].get<std::string>();
        perk.description = jp["description"].get<std::string>();
        pclass.classPerks.push_back(perk);
      }
    }
    classRegistry.push_back(pclass);
  }
}

void CharSheet::evaluatePlayerClass() {
  if (DEBUG_MODE)
    std::cout << "Evaluating level... \n";
  if (!activeClass)
    return;

  // Calculating the level - 10 skill lvl increases across all major and minor
  // skills for 1 player level increase

  float skillLvlAccumulation = 0.0f;
  SkillID skillID;

  if (DEBUG_MODE)
    std::cout << "Accumulating major and minor skills...\n";

  if (activeClass->majorSkills.empty() && activeClass->minorSkills.empty()) {
    if (DEBUG_MODE)
      std::cout << "No skills to accumulate (classless character)\n";
    activeClassLVL[activeClass->ID] = 0;
    return;
  }

  for (size_t i = 0; i < activeClass->majorSkills.size(); i++) {
    skillID = activeClass->majorSkills[i];
    skills[skillID].isMajor = true;
    skillLvlAccumulation += skills[skillID].currentLvl;
    if (DEBUG_MODE)
      std::cout << "Accumulating major skill " << skillID << ";\n";
  }

  for (size_t i = 0; i < activeClass->minorSkills.size(); i++) {
    skillID = activeClass->minorSkills[i];
    skills[skillID].isMinor = true;
    skillLvlAccumulation += skills[skillID].currentLvl;
    if (DEBUG_MODE)
      std::cout << "Accumulating minor skill " << skillID << ";\n";
  }

  activeClassLVL[activeClass->ID] =
      static_cast<uint16_t>(skillLvlAccumulation / 10);
  recalcAttr();
}

bool CharSheet::meetsClassRequirements(ClassID id) const {
  auto it = std::find_if(classRegistry.begin(), classRegistry.end(),
                         [id](const PlayerClass &c) { return c.ID == id; });
  if (it == classRegistry.end())
    return false;

  for (const auto &[skillID, requiredLevel] : it->requiredSkills) {
    if (skills[skillID].currentLvl < requiredLevel)
      return false;
  }
  return true;
}

void CharSheet::assignClass(ClassID id) {

  // Check requirements
  if (DEBUG_MODE)
    std::cout << "Loading class... \n";
  if (DEBUG_MODE)
    std::cout << "Checking class requirements... \n";
  if (!meetsClassRequirements(id)) {
    // Handle failure - throw exception, return early, log message, etc.
    auto it2 = std::find_if(classRegistry.begin(), classRegistry.end(),
                            [id](const PlayerClass &c) { return c.ID == id; });
    std::cerr << "Requirements not met for class "
              << (it2 != classRegistry.end() ? it2->name : "unknown") << "\n";
    return;
  }

  // clearing old major skill flags and attribute bonus values

  for (auto &attr : attributes) {
    attr.classBonusValue = 0;
  }
  if (DEBUG_MODE)
    std::cout << "clearing old major and minor skill flags and attribute bonus "
                 "values...\n";
  if (activeClass) {
    if (DEBUG_MODE)
      std::cout << "Active class has " << activeClass->majorSkills.size()
                << " major skills and " << activeClass->minorSkills.size()
                << "minor skills. \n";
    if (DEBUG_MODE)
      std::cout << "Skills vector size: " << skills.size() << "\n";
    for (SkillID skillID : activeClass->majorSkills) {
      skills[skillID].isMajor = false;
    }
    for (SkillID skillID : activeClass->minorSkills) {
      skills[skillID].isMinor = false;
    }
  }

  // assign the class from here and evaluate major flags, attr bonuses etc
  if (DEBUG_MODE)
    std::cout << "Assigning the class and evaluating major flags, attr "
                 "bonuses etc...\n";

  auto it = std::find_if(classRegistry.begin(), classRegistry.end(),
                         [id](const PlayerClass &c) { return c.ID == id; });
  if (it == classRegistry.end()) {
    std::cerr << "Class ID " << id << " not found in registry\n";
    return;
  }

  // replace all classRegistry[id] accesses with it-> or a reference
  activeClass = &(*it);
  // activeClass = &classRegistry[id];
  if (DEBUG_MODE)
    std::cout << "Active class ID = " << activeClass->ID << "\n";

  size_t numFavored = activeClass->favoredAttributes.size();
  if (numFavored == 0)
    return;

  // 30 points across all favored Attributes, the remainder going to the first
  // in the list

  uint8_t baseBonus = 30 / numFavored;
  uint8_t remainder = 30 % numFavored;

  if (DEBUG_MODE)
    std::cout << "Giving out points across favored attributes... \n";
  AttributeID attrID;
  uint8_t bonus;

  for (size_t i = 0; i < numFavored; i++) {
    attrID = activeClass->favoredAttributes[i];
    auto idx = static_cast<size_t>(attrID);
    if (DEBUG_MODE)
      std::cout << "Attribute " << idx << "\n";
    bonus = baseBonus;
    if (i == 0)
      bonus += remainder;
    attributes[idx].classBonusValue = bonus;
  }

  if (DEBUG_MODE)
    std::cout << "Assigned class " << activeClass->name << " ! \n ";
  evaluatePlayerClass();
}

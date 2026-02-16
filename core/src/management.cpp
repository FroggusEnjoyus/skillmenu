#include "House.h"

bool DEBUG_MODE = false;

using json = nlohmann::json;

void CharSheet::logActivity(SkillID id, float units) {
  uint32_t xp = static_cast<uint32_t>(skills[id].xpPerUnit * units);
  addXP(id, xp);
}

XPInputType parseInputType(const std::string &name) {
  if (name == "rep")
    return XPInputType::REP;
  if (name == "hourly")
    return XPInputType::HOURLY;
  if (name == "event")
    return XPInputType::EVENT;
  return XPInputType::EVENT;
}

void CharSheet::save(const std::string &path) {
  if (DEBUG_MODE)
    std::cout << "Save: Creating JSON object\n";
  json j;
  j["PlayerName"] = playerName;
  if (DEBUG_MODE)
    std::cout << "Save: Set player name\n";

  if (activeClass) {
    if (DEBUG_MODE)
      std::cout << "Save: Saving active class\n";
    j["activeClassID"] = activeClass->ID;
    j["activeClassName"] = activeClass->name;

    // Save class LVL
    auto it = activeClassLVL.find(activeClass->ID);
    if (it != activeClassLVL.end()) {
      j["classLVL"] = it->second;
    }

    // Perk Info
    // json perks = json::array();
    // for (const auto &[classID, perkID] : unlockedPerks) {
    //   perks.push_back({
    //       {"classID", classID},
    //       {"perkID", perkID},
    //   });
    // }
    // j["unlockedPerks"] = perks;
  }

  if (DEBUG_MODE)
    std::cout << "Save: Starting skills loop (" << skills.size()
              << " skills)\n";
  for (const auto &skill : skills) {
    json skillJson;
    if (DEBUG_MODE)
      std::cout << "Save: Processing skill " << skill.ID << " - " << skill.name
                << "\n";

    // Default keys (always saved)
    skillJson["id"] = skill.ID;
    skillJson["name"] = skill.name;
    skillJson["description"] = skill.description;

    // Weights - convert back to string keys for readability
    json w;
    for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
      if (skill.weights[i] != 0.0f) {
        w[attrNameFromID(static_cast<AttributeID>(i))] = skill.weights[i];
      }
    }
    skillJson["weights"] = w;

    skillJson["daysUntilDecay"] = skill.daysUntilDecay;
    skillJson["decayRate"] = skill.decayRate;
    skillJson["isCustom"] = skill.isCustom;
    skillJson["inputType"] = inputTypeToString(skill.inputType);
    skillJson["xpPerUnit"] = skill.xpPerUnit;
    skillJson["unitName"] = skill.unitName;
    skillJson["hasCustomTiers"] = skill.hasCustomTiers;

    // Custom tiers if present
    if (skill.hasCustomTiers) {
      json tierDefs = json::array();
      for (size_t i = 0; i < 5; i++) {
        json tierDef;
        tierDef["tier"] = tierNameFromEnum(skill.customTiers[i].tier);
        tierDef["xpThreshold"] = skill.customTiers[i].xpThreshold;
        tierDef["exponent"] = skill.customTiers[i].exponent;
        tierDef["divisor"] = skill.customTiers[i].divisor;
        tierDefs.push_back(tierDef);
      }
      skillJson["tierDefs"] = tierDefs;
    }

    // Player-specific state (XP, level, etc.)
    skillJson["xp"] = skill.XP;
    skillJson["currentLvl"] = skill.currentLvl;
    skillJson["isMajor"] = skill.isMajor;
    skillJson["tier"] = static_cast<int>(skill.tier);
    skillJson["decayMultiplier"] = skill.decayMultiplier;

    // Timestamps
    skillJson["firstActivity"] = std::chrono::duration_cast<std::chrono::hours>(
                                     skill.firstActivity.time_since_epoch())
                                     .count();

    auto epochTime = std::chrono::system_clock::time_point();
    skillJson["lastActivity"] =
        (skill.lastActivity != epochTime)
            ? std::chrono::duration_cast<std::chrono::hours>(
                  skill.lastActivity.time_since_epoch())
                  .count()
            : -1;

    j["skills"].push_back(skillJson);
  }

  // Save attributes
  if (DEBUG_MODE)
    std::cout << "Save: Starting attributes loop\n";

  for (const auto &attr : attributes) {

    if (DEBUG_MODE)
      std::cout << "Save: Processing attribute " << attr.name << "\n";
    j["attributes"].push_back({{"id", static_cast<int>(attr.ID)},
                               {"name", attr.name},
                               {"description", attr.description},
                               {"baseValue", attr.baseValue},
                               {"calculatedValue", attr.calculatedValue}});
  }

  if (DEBUG_MODE)
    std::cout << "Save: Writing to file\n";
  std::ofstream f(path);
  f << j.dump(2);
  if (DEBUG_MODE)
    std::cout << "Save: Done\n";
}

CharSheet CharSheet::load(const std::string &path) {
  std::ifstream f(path);
  json j = json::parse(f);

  CharSheet sheet;
  if (j.contains("PlayerName"))
    sheet.playerName = j["PlayerName"].get<std::string>();

  // if (j.contains("unlockedPerks")) {
  //   for (const auto &jp : j["unlockedPerks"]) {
  //     ClassID classID = jp["classID"].get<ClassID>();
  //     uint8_t perkID = jp["perkID"].get<uint8_t>();
  //     sheet.unlockedPerks.insert({classID, perkID});
  //   }
  // }

  if (DEBUG_MODE)
    std::cout << "Loading skills... \n";

  for (const auto &js : j["skills"]) {
    Skill skill;
    // default keys
    skill.ID = js["id"].get<uint32_t>();
    skill.name = js["name"].get<std::string>();
    skill.description = js["description"].get<std::string>();
    skill.weights = {};
    for (const auto &[key, val] : js["weights"].items()) {
      AttributeID attr = parseAttrName(key);
      skill.weights[static_cast<size_t>(attr)] = val.get<float>();
    }
    skill.daysUntilDecay = js["daysUntilDecay"].get<uint8_t>();
    skill.decayRate = js["decayRate"].get<float>();
    skill.isCustom = js["isCustom"].get<bool>();
    skill.inputType = parseInputType(js["inputType"].get<std::string>());
    skill.xpPerUnit = js["xpPerUnit"].get<uint32_t>();
    skill.unitName = js["unitName"].get<std::string>();

    if (js.contains("hasCustomTiers") && js["hasCustomTiers"].get<bool>()) {
      skill.hasCustomTiers = true;
      if (js.contains("tierDefs") && js["tierDefs"].size() == 5) {
        for (size_t i = 0; i < 5; i++) {
          const auto &jt = js["tierDefs"][i];
          skill.customTiers[i].tier =
              parseSkillTier(jt["tier"].get<std::string>());
          skill.customTiers[i].xpThreshold = jt["xpThreshold"].get<uint32_t>();
          skill.customTiers[i].exponent = jt["exponent"].get<float>();
          skill.customTiers[i].divisor = jt["divisor"].get<float>();
        }
      }
    } else {
      skill.hasCustomTiers = false;
    }
    // player-defined keys - only loads if loading a charcheet, not a skillsheet
    if (js.contains("xp")) {
      skill.XP = js["xp"].get<uint32_t>();
      skill.currentLvl = js["currentLvl"].get<float>();
      skill.isMajor = js["isMajor"].get<bool>();
      skill.tier = static_cast<SkillTier>(js["tier"].get<int>());
      skill.decayMultiplier = js["decayMultiplier"].get<float>();
      // Timestamps
      int64_t fa = js["firstActivity"].get<int64_t>();
      skill.firstActivity =
          std::chrono::system_clock::time_point(std::chrono::hours(fa));

      int64_t la = js["lastActivity"].get<int64_t>();
      if (la >= 0) {
        skill.lastActivity =
            std::chrono::system_clock::time_point(std::chrono::hours(la));
      }
    }

    if (DEBUG_MODE)
      std::cout << "Loaded skill " << skill.name << "; XP = " << skill.XP
                << "; skillLvl - " << skill.currentLvl << "; \n";

    sheet.skills.push_back(std::move(skill));
    if (DEBUG_MODE)
      std::cout << "New skill vector size = " << sheet.skills.size() << "; \n";
  }
  // attributes - only loads if loading a charcheet, not a skillsheet

  if (j.contains("attributes")) {
    if (DEBUG_MODE)
      std::cout << "Loading attributes... \n";
    for (const auto &ja : j["attributes"]) {
      auto id = static_cast<AttributeID>(ja["id"].get<int>());
      auto idx = static_cast<size_t>(id);
      sheet.attributes[idx].ID = id;
      sheet.attributes[idx].name = ja["name"].get<std::string>();
      sheet.attributes[idx].description = ja["description"].get<std::string>();
      sheet.attributes[idx].baseValue = ja["baseValue"].get<uint8_t>();
      sheet.attributes[idx].calculatedValue =
          ja["calculatedValue"].get<uint8_t>();
      if (DEBUG_MODE)
        std::cout << sheet.attributes[idx].name << " -- BV = "
                  << static_cast<int>(sheet.attributes[idx].baseValue)
                  << "; \n";
    }
  }

  // for class need only to load the ID, everything else depends on the skills.
  if (j.contains("activeClassID")) {
    uint16_t classID = j["activeClassID"].get<uint16_t>();
    if (DEBUG_MODE)
      std::cout << "Active class ID = " << classID << "\n";
    sheet.savedClassID = classID;
  }

  return sheet;
}

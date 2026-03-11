#include "House.h"

bool DEBUG_MODE = false;

using json = nlohmann::json;

void CharSheet::logActivity(SkillID id, float units) {
  uint32_t xp = static_cast<uint32_t>(skills[id].xpPerUnit * units);
  addXP(id, xp);
  evaluatePlayerClass();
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

CharSheet createBlankCharacter(const std::string &skillsPath,
                               const std::string &classesPath) {
  CharSheet sheet = CharSheet::load(skillsPath);
  for (auto &skill : sheet.skills) {
    skill.XP = 0;
    skill.currentLvl = 0.0f;
    skill.isMajor = false;
    skill.tier = SkillTier::NOVICE;
    skill.decayMultiplier = 0.0f;
    skill.firstActivity = std::chrono::system_clock::now();
    skill.lastActivity = std::chrono::system_clock::time_point(); // Epoch
  }

  for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
    sheet.attributes[i] = *attributeDefinitions[i];
    sheet.attributes[i].baseValue = 10;
    sheet.attributes[i].calculatedValue = 10;
    sheet.attributes[i].classBonusValue = 0;
  }

  sheet.populateClassRegistry(classesPath);
  if (DEBUG_MODE)
    std::cout << "Available classes:\n";
  for (const auto &pclass : classRegistry) {
    std::cout << "  [" << pclass.ID << "] " << pclass.name << "\n";
  }

  if (!classRegistry.empty()) {
    sheet.assignClass(0);
    std::cout << "Assigned class \"Commoner\"... \n";
  }

  sheet.playerName = "New Character";
  sheet.totalXP = 0;
  sheet.savedClassID = 0xFFFF;

  return sheet;
}

void initializePlayerSkillFields(std::vector<Skill> &skills) {
  for (auto &skill : skills) {
    skill.XP = 0;
    skill.currentLvl = 0.0f;
    skill.isMajor = false;
    skill.isMinor = false;
    skill.tier = SkillTier::NOVICE;
    skill.decayMultiplier = 0.0f;
    skill.firstActivity = std::chrono::system_clock::now();
    skill.lastActivity = std::chrono::system_clock::time_point();
  }
}

void applyClassStartingXP(CharSheet &sheet, uint16_t classID) {
  auto it = std::find_if(classRegistry.begin(), classRegistry.end(),
                         [&](const PlayerClass &c) { return c.ID == classID; });

  if (it == classRegistry.end())
    return;

  const auto &pclass = *it;

  // Journeyman tier (50,000 XP) for major skills
  for (SkillID skillID : pclass.majorSkills) {
    if (skillID < sheet.skills.size()) {
      sheet.logActivity(skillID,
                        (int)(50000 / sheet.skills[skillID].xpPerUnit));
    }
  }

  // Apprentice tier (10,000 XP) for minor skills
  for (SkillID skillID : pclass.minorSkills) {
    if (skillID < sheet.skills.size()) {
      sheet.logActivity(skillID,
                        (int)(11000 / sheet.skills[skillID].xpPerUnit));
    }
  }
}

void saveConfig(const Config &cfg, const std::filesystem::path &exeDir) {
  json j;
  // Convert to absolute paths - if already absolute, this is a no-op
  auto makeRelativeIfPossible = [&](const std::string &path) -> std::string {
    std::filesystem::path absPath = std::filesystem::absolute(path);
    std::filesystem::path absExeDir = std::filesystem::absolute(exeDir);

    // If path is inside exeDir, make it relative
    auto [rootEnd, nothing] = std::mismatch(absExeDir.begin(), absExeDir.end(),
                                            absPath.begin(), absPath.end());

    if (rootEnd == absExeDir.end()) {
      // Path is inside exeDir, make relative
      return std::filesystem::relative(absPath, absExeDir).string();
    }

    // Path is outside, keep absolute
    return absPath.string();
  };

  j["charSheetPath"] = makeRelativeIfPossible(cfg.charSheetPath);
  j["classesPath"] = makeRelativeIfPossible(cfg.classesPath);
  j["skillsPath"] = makeRelativeIfPossible(cfg.skillsPath);

  std::string configPath = (exeDir / "config.json").string();
  std::ofstream f(configPath);
  f << j.dump(2);
}

bool loadConfig(Config &cfg, const std::filesystem::path &exeDir) {
  std::string configPath =
      (exeDir / "config.json").string(); // Load from exeDir too!
  std::ifstream f(configPath);

  if (!f.good()) {
    // No config file, use defaults
    cfg.charSheetPath = (exeDir / "charsheet.json").string();
    cfg.classesPath = (exeDir / "classes.json").string();
    cfg.skillsPath = (exeDir / "skills.json").string();
    return false;
  }

  try {
    json j = json::parse(f);
    std::string charPath = j["charSheetPath"].get<std::string>();
    std::string classPath = j["classesPath"].get<std::string>();
    std::string skillPath = j["skillsPath"].get<std::string>();
    // Convert relative paths to absolute
    // Make absolute relative to exeDir
    cfg.charSheetPath = (std::filesystem::path(charPath).is_absolute())
                            ? charPath
                            : (exeDir / charPath).string();

    cfg.classesPath = (std::filesystem::path(classPath).is_absolute())
                          ? classPath
                          : (exeDir / classPath).string();

    cfg.skillsPath = (std::filesystem::path(skillPath).is_absolute())
                         ? skillPath
                         : (exeDir / skillPath).string();
    return true;
  } catch (...) {
    cfg.charSheetPath = (exeDir / "charsheet.json").string();
    cfg.classesPath = (exeDir / "classes.json").string();
    cfg.skillsPath = (exeDir / "skills.json").string();
    return false;
  }
}

void saveClassRegistry(const std::string &path, const CharSheet &sheet) {
  json j;
  j["classes"] = json::array();

  for (const auto &pclass : classRegistry) {
    json classJson;

    classJson["id"] = pclass.ID;
    classJson["name"] = pclass.name;
    classJson["description"] = pclass.description;
    classJson["isCustom"] = pclass.isCustom;

    // Favored attributes as names
    json favoredAttrs = json::array();
    for (AttributeID attrID : pclass.favoredAttributes) {
      favoredAttrs.push_back(attrNameFromID(attrID));
    }
    classJson["favoredAttributes"] = favoredAttrs;

    // Major skills as names
    json majorSkills = json::array();
    for (SkillID skillID : pclass.majorSkills) {
      majorSkills.push_back(sheet.skills[skillID].name);
    }
    classJson["majorSkills"] = majorSkills;

    // Minor skills as names
    json minorSkills = json::array();
    for (SkillID skillID : pclass.minorSkills) {
      minorSkills.push_back(sheet.skills[skillID].name);
    }
    classJson["minorSkills"] = minorSkills;

    // Required skills with names as keys
    if (!pclass.requiredSkills.empty()) {
      json reqSkills = json::object();
      for (const auto &[skillID, level] : pclass.requiredSkills) {
        reqSkills[sheet.skills[skillID].name] = level;
      }
      classJson["requiredSkills"] = reqSkills;
    }

    // Perks with ID
    if (!pclass.classPerks.empty()) {
      json perks = json::array();
      for (size_t i = 0; i < pclass.classPerks.size(); i++) {
        const Perk &perk = pclass.classPerks[i];
        json perkJson;
        perkJson["id"] = i;
        perkJson["name"] = perk.name;
        perkJson["description"] = perk.description;
        perkJson["lvlToUnlock"] = perk.lvlToUnlock;
        perks.push_back(perkJson);
      }
      classJson["perks"] = perks;
    }

    j["classes"].push_back(classJson);
  }

  std::ofstream f(path);
  f << j.dump(2);
}

void saveSkillDefinitions(const std::vector<Skill> &skills,
                          const std::string &path) {
  json j = json::object();     // Explicitly create empty object
  j["skills"] = json::array(); // Explicitly create empty array

  for (const auto &skill : skills) {
    json skillJson;

    // Core definition fields only
    skillJson["id"] = skill.ID;
    skillJson["name"] = skill.name;
    skillJson["description"] = skill.description;

    // Weights
    json w = json::object(); // Explicitly create object
    for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
      if (skill.weights[i] != 0.0f) {
        w[attrNameFromID(static_cast<AttributeID>(i))] = skill.weights[i];
      }
    }
    skillJson["weights"] = w;

    // Configuration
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

    j["skills"].push_back(skillJson);
  }

  // DO NOT add attributes or totalXP - only skills

  std::ofstream f(path);
  if (!f.good()) {
    std::cerr << "Failed to open " << path << " for writing!\n";
    return;
  }
  f << j.dump(2);
}

std::vector<Skill> loadSkillDefinitions(const std::string &path) {
  std::ifstream f(path);
  json j = json::parse(f);

  std::vector<Skill> skills;

  for (const auto &js : j["skills"]) {
    Skill skill;

    // Core definition fields
    skill.ID = js["id"].get<uint32_t>();
    skill.name = js["name"].get<std::string>();
    skill.description = js["description"].get<std::string>();

    // Weights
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

    // Custom tiers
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

    // Initialize player-specific fields to defaults
    skill.XP = 0;
    skill.currentLvl = 0.0f;
    skill.isMajor = false;
    skill.isMinor = false;
    skill.tier = SkillTier::NOVICE;
    skill.decayMultiplier = 0.0f;
    skill.firstActivity = std::chrono::system_clock::time_point();
    skill.lastActivity = std::chrono::system_clock::time_point();

    skills.push_back(std::move(skill));
  }

  return skills;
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
  j["totalXP"] = totalXP;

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
    skillJson["isMinor"] = skill.isMinor;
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
  // Completed quizzes
  json completedArr = json::array();
  for (const auto &name : completedQuizzes)
    completedArr.push_back(name);
  j["completedQuizzes"] = completedArr;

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
  if (j.contains("totalXP")) {
    sheet.totalXP = j["totalXP"].get<uint32_t>();
  }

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
      skill.isMinor = js["isMinor"].get<bool>();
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

  // completed quizzes
  if (j.contains("completedQuizzes")) {
    for (const auto &name : j["completedQuizzes"])
      sheet.completedQuizzes.insert(name.get<std::string>());
  }

  return sheet;
}

void CharSheet::removeCustomSkill(SkillID id) {
  if (id >= skills.size())
    return;
  if (!skills[id].isCustom)
    return;

  skills.erase(skills.begin() + id);

  // Re-index IDs after the removed slot
  for (size_t i = id; i < skills.size(); ++i)
    skills[i].ID = static_cast<SkillID>(i);

  // Fix up class registry references
  for (auto &pclass : classRegistry) {
    auto fixList = [&](std::vector<SkillID> &list) {
      list.erase(std::remove(list.begin(), list.end(), id), list.end());
      for (auto &sid : list)
        if (sid > id)
          --sid;
    };
    fixList(pclass.majorSkills);
    fixList(pclass.minorSkills);
  }

  // Fix active class pointers
  if (activeClass) {
    auto fixList = [&](std::vector<SkillID> &list) {
      list.erase(std::remove(list.begin(), list.end(), id), list.end());
      for (auto &sid : list)
        if (sid > id)
          --sid;
    };
    fixList(activeClass->majorSkills);
    fixList(activeClass->minorSkills);
  }
}

void CharSheet::removeCustomClass(ClassID id) {
  auto it = std::find_if(classRegistry.begin(), classRegistry.end(),
                         [id](const PlayerClass &c) { return c.ID == id; });

  if (it == classRegistry.end())
    return;
  if (!it->isCustom)
    return;

  bool wasActive = (activeClass && activeClass->ID == id);

  activeClass = nullptr; // kill the pointer before the vector shifts

  classRegistry.erase(it);

  // Re-index IDs
  for (size_t i = 0; i < classRegistry.size(); ++i)
    classRegistry[i].ID = static_cast<ClassID>(i);

  activeClassLVL.erase(id);
  classSkillIncreases.erase(id);

  if (savedClassID == id)
    savedClassID = 0xFFFF;

  if (wasActive)
    assignClass(0); // Fall back to Commoner
}

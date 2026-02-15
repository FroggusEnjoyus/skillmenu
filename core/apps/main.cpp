#include "House.h"
#include <algorithm>
#include <filesystem>
#include <iostream>

std::filesystem::path getExecutableDir() {
  return std::filesystem::canonical("/proc/self/exe").parent_path();
}

bool DEBUG_MODE = false;

void printCharSheet(const CharSheet &sheet) {
  std::cout << "\n";
  std::cout << "═══════════════════════════════════════\n";
  std::cout << "  " << sheet.playerName << "\n";
  if (sheet.activeClass) {
    std::cout << "  Level " << sheet.getCurrentClassLevel() << " "
              << sheet.activeClass->name << "\n";
  }
  std::cout << "═══════════════════════════════════════\n\n";

  std::cout << "ATTRIBUTES:\n";
  for (const auto &attr : sheet.attributes) {
    if (attr.name.empty())
      continue;
    std::cout << "  " << attr.name << ": " << (int)attr.calculatedValue << "\n";
  }

  std::cout << "\nTOP SKILLS:\n";
  std::vector<const Skill *> topSkills;
  for (const auto &skill : sheet.skills) {
    if (skill.currentLvl > 0) {
      topSkills.push_back(&skill);
    }
  }
  std::sort(topSkills.begin(), topSkills.end(),
            [](const Skill *a, const Skill *b) {
              return a->currentLvl > b->currentLvl;
            });

  for (size_t i = 0; i < std::min(size_t(10), topSkills.size()); i++) {
    std::cout << "  " << topSkills[i]->name << ": "
              << (int)topSkills[i]->currentLvl << "\n";
  }
  std::cout << "\n";
}

void printUsage() {
  std::cout
      << "Usage:\n"
      << "  skillmenu init <name>              - Create new character\n"
      << "  skillmenu add-xp <skill> <amount>  - Add XP to skill\n"
      << "  skillmenu show                     - Display character sheet\n"
      << "  skillmenu decay                    - Apply skill decay\n";
}

int main(int argc, char *argv[]) {

  for (int i = 1; i < argc; i++) {
    if (std::string(argv[i]) == "--debug") {
      DEBUG_MODE = true;
      break;
    }
  }

  if (argc < 2) {
    printUsage();
    return 1;
  }

  auto exeDir = std::filesystem::path(argv[0]).parent_path();
  std::string charsheetPath = (exeDir / "charsheet.json").string();
  std::string classesPath = (exeDir / "classes.json").string();
  std::string skillsPath = (exeDir / "skills.json").string();

  std::string command = argv[1];

  if (command == "init") {
    if (argc != 3) {
      std::cerr << "Usage: skillmenu init <name>\n";
      return 1;
    }

    CharSheet sheet = CharSheet::load(skillsPath);
    std::cout << "Loaded " << sheet.skills.size() << " skills\n";

    // Initialize ALL skill state fields that save() expects
    for (auto &skill : sheet.skills) {
      skill.XP = 0;
      skill.currentLvl = 0.0f;
      skill.isMajor = false;
      skill.tier = SkillTier::NOVICE;
      skill.decayMultiplier = 0.0f;
      skill.firstActivity = std::chrono::system_clock::now();
      skill.lastActivity = std::chrono::system_clock::time_point(); // Epoch
    }

    // Initialize attributes
    for (size_t i = 0; i < 8; i++) {
      sheet.attributes[i] = *attributeDefinitions[i];
      sheet.attributes[i].baseValue = 10;
      sheet.attributes[i].calculatedValue = 10;
      sheet.attributes[i].classBonusValue = 0;
    }

    std::cout << "Loading classes...\n";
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

    // Set name
    sheet.playerName = argv[2];

    // NOW it's safe to save
    std::cout << "Saving character...\n";
    sheet.save(charsheetPath);
    std::cout << "Created character: " << sheet.playerName << "\n";

  } else if (command == "add-xp") {
    if (argc != 4) {
      std::cerr << "Usage: skillmenu add-xp <skill name> <amount>\n";
      return 1;
    }

    CharSheet sheet = CharSheet::load(charsheetPath);

    sheet.populateClassRegistry(classesPath);
    if (sheet.savedClassID != 0xFFFF) {
      sheet.assignClass(sheet.savedClassID);
    }

    std::string skillName = argv[2];
    uint32_t xp = std::stoul(argv[3]);

    if (DEBUG_MODE)
      std::cout << "Finding skill by name...\n";
    auto it = std::find_if(sheet.skills.begin(), sheet.skills.end(),
                           [&](const Skill &s) { return s.name == skillName; });
    if (it != sheet.skills.end()) {
      float oldLevel = it->currentLvl;
      sheet.addXP(it->ID, xp);

      std::cout << "Added " << xp << " XP to " << skillName << "\n";
      std::cout << "Level: " << oldLevel << " → " << it->currentLvl << "\n";

      sheet.save(charsheetPath);
    } else {
      std::cerr << "Error: Skill '" << skillName << "' not found\n";
      return 1;
    }
  } else if (command == "show") {
    CharSheet sheet = CharSheet::load(charsheetPath);
    sheet.populateClassRegistry(classesPath);
    if (sheet.savedClassID != 0xFFFF) {
      sheet.assignClass(sheet.savedClassID);
    }
    printCharSheet(sheet);
  } else if (command == "decay") {
    CharSheet sheet = CharSheet::load(charsheetPath);
    sheet.populateClassRegistry(classesPath);
    if (sheet.savedClassID != 0xFFFF) {
      sheet.assignClass(sheet.savedClassID);
    }

    sheet.applyDecay(std::chrono::system_clock::now());
    sheet.save(charsheetPath);
    std::cout << "Applied skill decay based on time since last activity\n";
  }

  return 0;
}

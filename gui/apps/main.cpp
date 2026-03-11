#include "Painting.h"
#include <iostream>

std::filesystem::path getDataDir() {
#ifdef _WIN32
  const char *appdata = std::getenv("APPDATA");
  std::filesystem::path base = appdata ? appdata : ".";
#elif __APPLE__
  const char *home = std::getenv("HOME");
  std::filesystem::path base =
      home ? std::filesystem::path(home) / "Library" / "Application Support"
           : ".";
#else
  // Linux/XDG
  const char *xdgConfig = std::getenv("XDG_CONFIG_HOME");
  const char *home = std::getenv("HOME");
  std::filesystem::path base = xdgConfig ? xdgConfig
                               : home ? std::filesystem::path(home) / ".config"
                                      : ".";
#endif
  std::filesystem::path dataDir = base / "skillmenu";
  std::filesystem::create_directories(dataDir);
  return dataDir;
}

int main(int argc, char *argv[]) {
  // auto exeDir = std::filesystem::path(argv[0]).parent_path();
  auto dataDir = getDataDir();
  auto copyIfMissing = [&](const std::string &filename) {
    auto dest = dataDir / filename;
    if (!std::filesystem::exists(dest)) {
      auto src = std::filesystem::path(argv[0]).parent_path() / filename;
      if (std::filesystem::exists(src))
        std::filesystem::copy_file(src, dest);
    }
  };
  copyIfMissing("skills.json");
  copyIfMissing("classes.json");

  GUIContext gui;
  gui.exeDir = dataDir;

  std::cout << "Exedir = " << gui.exeDir << "\n";

  if (!SetupGUI(gui)) {
    return -1;
  }

  Config config;
  loadConfig(config, dataDir);
  gui.cfg = config;
  std::cout << "charsheet : " << gui.cfg.charSheetPath << "\n";
  std::cout << "skills: " << gui.cfg.skillsPath << "\n";
  std::cout << "classes: " << gui.cfg.classesPath << "\n";

  // Making sure we can load, then loading charsheet and classes

  std::filesystem::path fallbackPath =
      std::filesystem::path(argv[0]).parent_path() / "charsheet.json";

  CharSheet sheet;
  bool characterExists = std::filesystem::exists(gui.cfg.charSheetPath);

  if (!characterExists) {
    // First-time setup - create blank character and launch creation wizard
    std::cout << "Charsheet doesn't exist, running char creation.\n";
    sheet = createBlankCharacter(gui.cfg.skillsPath, gui.cfg.classesPath);
    gui.state.charCreation.isFirstTimeSetup = true;
  } else {
    // Load existing character
    sheet = CharSheet::load(gui.cfg.charSheetPath);
    if (sheet.playerName == std::string("New Character"))
      gui.state.charCreation.isFirstTimeSetup = true;
  }

  std::cout << "Loaded Charsheet for: " << sheet.playerName << "\n";

  fallbackPath = std::filesystem::path(argv[0]).parent_path() / "classes.json";

  sheet.populateClassRegistry(gui.cfg.classesPath);
  if (classRegistry.empty()) {
    sheet.populateClassRegistry(fallbackPath);
    if (classRegistry.empty())
      std::cerr << "Failed to load classes from any specified path.\n Try "
                   "modifying config.json \n";
  }

  if (sheet.savedClassID != 0xFFFF) {
    sheet.assignClass(sheet.savedClassID);
  }

  // apply decay on startup
  std::vector<DecayInfo> decayedSkills;

  // Store old levels
  std::map<SkillID, float> oldLevels;
  for (const auto &skill : sheet.skills) {
    oldLevels[skill.ID] = skill.currentLvl;
  }

  sheet.applyDecay(std::chrono::system_clock::now());

  for (const auto &skill : sheet.skills) {
    float levelLost = oldLevels[skill.ID] - skill.currentLvl;
    if (levelLost > 0.01f) { // More than 0.01 level lost
      decayedSkills.push_back({skill.name, levelLost});
    }
  }
  gui.state.decayedSkills = decayedSkills;
  gui.state.showDecayPopup = !decayedSkills.empty();

  // autosave!
  auto lastSave = std::chrono::steady_clock::now();
  const auto saveInterval = std::chrono::seconds(60);

  if (gui.state.charCreation.isFirstTimeSetup) {
    gui.state.showCharacterCreationPopup = true;
  }

  while (gui.running) {
    if (!ProcessEvents(gui))
      break;

    BeginFrame(gui);

    RenderCharSheet(sheet, gui);

    EndFrame(gui);
  }

  // Save on exit
  sheet.save(gui.cfg.charSheetPath);
  saveSkillDefinitions(sheet.skills, gui.cfg.skillsPath);
  saveClassRegistry(gui.cfg.classesPath, sheet);
  saveConfig(gui.cfg, gui.exeDir);

  DestroyGUI(gui);

  return 0;
}

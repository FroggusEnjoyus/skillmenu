#include "Painting.h"
#include <iostream>

std::filesystem::path getExecutableDir() {
  return std::filesystem::canonical("/proc/self/exe").parent_path();
}

int main(int argc, char *argv[]) {
  auto exeDir = std::filesystem::path(argv[0]).parent_path();

  GUIContext gui;
  gui.exeDir = exeDir;

  std::cout << "Exedir = " << gui.exeDir << "\n";

  if (!SetupGUI(gui)) {
    return -1;
  }

  Config config;
  loadConfig(config, exeDir);
  gui.cfg = config;
  std::cout << "charsheet : " << gui.cfg.charSheetPath << "\n";
  std::cout << "skills: " << gui.cfg.skillsPath << "\n";
  std::cout << "classes: " << gui.cfg.classesPath << "\n";

  // Making sure we can load, then loading charsheet and classes

  std::filesystem::path fallbackPath =
      std::filesystem::path(argv[0]).parent_path() / "charsheet.json";

  auto tryLoad =
      [](const std::filesystem::path &p) -> std::optional<CharSheet> {
    if (!std::filesystem::exists(p))
      return std::nullopt;
    return CharSheet::load(p);
  };

  auto greyMaybe = tryLoad(gui.cfg.charSheetPath);
  if (!greyMaybe)
    greyMaybe = tryLoad(fallbackPath);
  if (!greyMaybe) {
    std::cerr << "Failed to load charsheet from any specified path.\n Try "
                 "modifying config.json \n";
    return -1;
  }
  CharSheet sheet = std::move(*greyMaybe);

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

  while (gui.running) {
    if (!ProcessEvents(gui))
      break;

    BeginFrame(gui);

    RenderCharSheet(sheet, gui);

    EndFrame(gui);
  }

  // Save on exit
  sheet.save(gui.cfg.charSheetPath);
  saveConfig(gui.cfg, gui.exeDir);

  DestroyGUI(gui);

  return 0;
}

#include "Painting.h"

std::filesystem::path getExecutableDir() {
  return std::filesystem::canonical("/proc/self/exe").parent_path();
}

int main(int argc, char *argv[]) {
  auto exeDir = std::filesystem::path(argv[0]).parent_path();

  GUIContext gui;
  gui.exeDir = exeDir;

  if (!SetupGUI(gui)) {
    return -1;
  }

  Config config;
  loadConfig(config, exeDir);
  gui.cfg = config;

  CharSheet sheet = CharSheet::load(gui.cfg.charSheetPath);
  sheet.populateClassRegistry(gui.cfg.classesPath);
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

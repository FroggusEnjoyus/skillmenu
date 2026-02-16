#include "Painting.h"
#include <filesystem>

std::filesystem::path getExecutableDir() {
  return std::filesystem::canonical("/proc/self/exe").parent_path();
}

int main(int argc, char *argv[]) {
  auto exeDir = std::filesystem::path(argv[0]).parent_path();
  std::string charsheetPath = (exeDir / "charsheet.json").string();
  std::string classesPath = (exeDir / "classes.json").string();
  std::string skillsPath = (exeDir / "skills.json").string();

  GUIContext gui;
  if (!SetupGUI(gui)) {
    return -1;
  }

  CharSheet sheet = CharSheet::load(charsheetPath);
  sheet.populateClassRegistry(classesPath);
  if (sheet.savedClassID != 0xFFFF) {
    sheet.assignClass(sheet.savedClassID);
  }

  while (gui.running) {
    if (!ProcessEvents(gui))
      break;

    BeginFrame(gui);

    // Your UI rendering
    RenderCharSheet(sheet);

    EndFrame(gui);
  }

  DestroyGUI(gui);

  return 0;
}

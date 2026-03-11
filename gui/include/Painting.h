#pragma once
#include "House.h"

#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_sdl2.h"
#include "imgui_internal.h"
#include <SDL2/SDL.h>
#include <SDL_events.h>
#include <SDL_image.h>
#include <SDL_opengl.h>
#include <SDL_surface.h>
#include <SDL_video.h>
#include <map>
#include <vector>

enum class MenuTab : uint8_t {
  GENERAL = 0,
  ATTRIBUTES,
  SKILLS,
  CLASS,
  STATS,
  SYSTEM
};

struct BackgroundTexture {
  GLuint textureID = 0;
  int width = 0;
  int height = 0;
};

struct DecayInfo {
  std::string skillName;
  float levelsLost;
};

struct GUIState {
  MenuTab currentTab = MenuTab::GENERAL;
  bool unsavedChanges = false;
  uint8_t selectedAttributeID = -1;
  uint16_t selectedSkillID = -1;
  uint16_t selectedClassID = -1;

  std::vector<DecayInfo> decayedSkills;
  bool showDecayPopup;
  bool showCreateSkillPopup = false;
  bool showCreateClassPopup = false;
  bool showEditSkillPopup = false;
  bool showEditClassPopup = false;

  CharacterCreationState charCreation;
  bool showCharacterCreationPopup = false;
};

struct GUIContext {
  SDL_Window *window = nullptr;
  SDL_GLContext gl_context = nullptr;
  const char *glsl_version = "#version 130";
  bool running = true;
  GUIState state;
  BackgroundTexture background;
  BackgroundTexture scrollbarTrack;
  BackgroundTexture scrollbarHandle;

  std::filesystem::path exeDir;
  Config cfg;
};

bool SetupGUI(GUIContext &ctx);
void DestroyGUI(GUIContext &ctx);

void BeginFrame(GUIContext &ctx);
void EndFrame(GUIContext &ctx);
bool ProcessEvents(GUIContext &ctx);

void RenderBackground(const BackgroundTexture &bg, float windowWidth,
                      float windowHeight);

void RenderCharSheet(CharSheet &sheet, GUIContext &ctx);
// void RenderSkillList(CharSheet &sheet);
// void RenderClassRegistry();
void RenderAttributePanel(CharSheet &sheet);

void RenderTabBar(GUIContext &ctx, CharSheet &sheet);
void RenderGeneralPage(CharSheet &sheet);
void RenderAttributesPage(CharSheet &sheet, GUIContext &ctx);
void RenderSkillsPage(CharSheet &sheet, GUIContext &ctx);
void RenderClassPage(CharSheet &sheet, GUIContext &ctx);
void RenderStatsPage(CharSheet &sheet);

void RenderAttributeDetail(CharSheet &sheet, uint8_t attrID);
void RenderSkillDetail(CharSheet &sheet, uint16_t skillID);

bool LoadBackgroundTexture(BackgroundTexture &bg, const char *filepath);
void ApplyOblivionTheme();

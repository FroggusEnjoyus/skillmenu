#pragma once
#include "House.h"

#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_sdl2.h"
#include <SDL2/SDL.h>
#include <SDL_events.h>
#include <SDL_opengl.h>
#include <SDL_video.h>

enum class MenuTab : uint8_t { GENERAL = 0, ATTRIBUTES, SKILLS, CLASS, STATS };

struct GUIState {
  MenuTab currentTab = MenuTab::GENERAL;
  bool unsavedChanges = false;
  uint8_t selectedAttributeID = -1;
  uint16_t selectedSkillID = -1;
  uint16_t selectedClassID = -1;
};

struct GUIContext {
  SDL_Window *window = nullptr;
  SDL_GLContext gl_context = nullptr;
  const char *glsl_version = "#version 130";
  bool running = true;
  GUIState state;
};

bool SetupGUI(GUIContext &ctx);
void DestroyGUI(GUIContext &ctx);

void BeginFrame(GUIContext &ctx);
void EndFrame(GUIContext &ctx);
bool ProcessEvents(GUIContext &ctx);

void RenderCharSheet(CharSheet &sheet, GUIContext &ctx);
// void RenderSkillList(CharSheet &sheet);
// void RenderClassRegistry();
void RenderAttributePanel(CharSheet &sheet);

void RenderTabBar(GUIContext &ctx, CharSheet &sheet);
void RenderGeneralPage(CharSheet &sheet);
void RenderAttributesPage(CharSheet &sheet, GUIState &state);
void RenderSkillsPage(CharSheet &sheet, GUIState &state);
void RenderClassPage(CharSheet &sheet);
void RenderStatsPage(CharSheet &sheet);

void RenderAttributeDetail(CharSheet &sheet, uint8_t attrID);
void RenderSkillDetail(CharSheet &sheet, uint16_t skillID);

void ApplyOblivionTheme();

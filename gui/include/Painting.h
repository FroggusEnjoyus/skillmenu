#pragma once
#include "House.h"

#include "imgui.h"
#include "imgui_impl_opengl3.h"
#include "imgui_impl_sdl2.h"
#include <SDL2/SDL.h>
#include <SDL_events.h>
#include <SDL_opengl.h>
#include <SDL_video.h>

struct GUIContext {
  SDL_Window *window = nullptr;
  SDL_GLContext gl_context = nullptr;
  const char *glsl_version = "#version 130";
  bool running = true;
};

bool SetupGUI(GUIContext &ctx);
void DestroyGUI(GUIContext &ctx);

void BeginFrame(GUIContext &ctx);
void EndFrame(GUIContext &ctx);
bool ProcessEvents(GUIContext &ctx);

void RenderCharSheet(CharSheet &sheet);
void RenderSkillList(CharSheet &sheet);
// void RenderClassRegistry();
void RenderAttributePanel(CharSheet &sheet);

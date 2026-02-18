#include "Painting.h"

bool SetupGUI(GUIContext &ctx) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
    return false;
  }

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);

  ctx.window = SDL_CreateWindow(
      "Skillmenu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720,
      SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);

  if (!ctx.window)
    return false;

  ctx.gl_context = SDL_GL_CreateContext(ctx.window);
  SDL_GL_MakeCurrent(ctx.window, ctx.gl_context);
  SDL_GL_SetSwapInterval(1);

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();

  // ImGui::StyleColorsDark();
  io.Fonts->AddFontFromFileTTF("gui/assets/Kingthings Petrock.ttf", 32.0f);
  io.Fonts->AddFontFromFileTTF("gui/assets/Kingthings Petrock light.ttf",
                               32.0f);

  ApplyOblivionTheme();

  ImGui_ImplSDL2_InitForOpenGL(ctx.window, ctx.gl_context);
  ImGui_ImplOpenGL3_Init(ctx.glsl_version);

  return true;
}

void DestroyGUI(GUIContext &ctx) {
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplSDL2_Shutdown();
  ImGui::DestroyContext();

  if (ctx.gl_context)
    SDL_GL_DeleteContext(ctx.gl_context);
  if (ctx.window)
    SDL_DestroyWindow(ctx.window);

  SDL_Quit();
}

bool ProcessEvents(GUIContext &ctx) {
  SDL_Event event;

  while (SDL_PollEvent(&event)) {
    ImGui_ImplSDL2_ProcessEvent(&event);
    if (event.type == SDL_QUIT) {
      ctx.running = false;
      return false;
    }
  }
  return true;
}

void BeginFrame(GUIContext &ctx) {
  ImGui_ImplOpenGL3_NewFrame();
  ImGui_ImplSDL2_NewFrame();
  ImGui::NewFrame();
}

void EndFrame(GUIContext &ctx) {
  ImGui::Render();
  ImGuiIO &io = ImGui::GetIO();
  glViewport(0, 0, (int)io.DisplaySize.x, (int)io.DisplaySize.y);
  glClearColor(0.1f, 0.1f, 0.1f, 1.0f);
  glClear(GL_COLOR_BUFFER_BIT);
  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  SDL_GL_SwapWindow(ctx.window);
}

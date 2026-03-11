#include "Painting.h"

bool LoadBackgroundTexture(BackgroundTexture &bg, const char *filepath) {
  SDL_Surface *surface = IMG_Load(filepath);
  if (!surface) {
    std::cerr << "Failed to load background texture";
    return false;
  }
  bg.width = surface->w;
  bg.height = surface->h;

  glGenTextures(1, &bg.textureID);
  glBindTexture(GL_TEXTURE_2D, bg.textureID);

  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  GLenum format = (surface->format->BytesPerPixel == 4) ? GL_RGBA : GL_RGB;
  glTexImage2D(GL_TEXTURE_2D, 0, format, surface->w, surface->h, 0, format,
               GL_UNSIGNED_BYTE, surface->pixels);
  SDL_FreeSurface(surface);
  return true;
}

void RenderBackground(const BackgroundTexture &bg, float windowWidth,
                      float windowHeight) {
  bool landscape = windowWidth > windowHeight;
  ImGui::SetNextWindowPos(ImVec2(0, 0));
  ImGui::SetNextWindowSize(ImVec2(windowWidth, windowHeight));
  ImGui::Begin("Background", nullptr,
               ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                   ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoScrollbar |
                   ImGuiWindowFlags_NoScrollWithMouse |
                   ImGuiWindowFlags_NoCollapse |
                   ImGuiWindowFlags_NoBringToFrontOnFocus |
                   ImGuiWindowFlags_NoFocusOnAppearing |
                   ImGuiWindowFlags_NoNavFocus | ImGuiWindowFlags_NoBackground);

  ImDrawList *dl = ImGui::GetWindowDrawList();

  if (landscape) {
    dl->AddImageQuad((ImTextureID)(intptr_t)bg.textureID, ImVec2(0, 0),
                     ImVec2(windowWidth, 0), ImVec2(windowWidth, windowHeight),
                     ImVec2(0, windowHeight), ImVec2(0.0f, 1.0f),
                     ImVec2(0.0f, 0.0f), ImVec2(1.0f, 0.0f),
                     ImVec2(1.0f, 1.0f));
  } else {
    dl->AddImage((ImTextureID)(intptr_t)bg.textureID, ImVec2(0, 0),
                 ImVec2(windowWidth, windowHeight), ImVec2(0, 0), ImVec2(1, 1));
  }

  ImGui::End();
}

bool SetupGUI(GUIContext &ctx) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
    return false;
  }

  SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, 0);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);

  // Set within display with the aspect ratio
  SDL_DisplayMode displayMode;
  SDL_GetCurrentDisplayMode(0, &displayMode);

  float aspectRatio = 1080.0f / 1200.0f;
  int initialHeight = std::min(1200, displayMode.h - 100);
  int initialWidth = static_cast<int>(initialHeight * aspectRatio);

  // Clamp to reasonable sizes
  initialWidth = std::min(initialWidth, displayMode.w - 100);
  initialHeight = std::min(initialHeight, displayMode.h - 100);

  ctx.window = SDL_CreateWindow(
      "Skillmenu", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, initialWidth,
      initialHeight,
      SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);

  SDL_SetWindowMinimumSize(ctx.window, 400, 450);

  if (!ctx.window)
    return false;

  ctx.gl_context = SDL_GL_CreateContext(ctx.window);
  SDL_GL_MakeCurrent(ctx.window, ctx.gl_context);
  SDL_GL_SetSwapInterval(1);

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();

  // ImGui::StyleColorsDark();
  std::string fontPath =
      (ctx.exeDir / "assets" / "Kingthings Petrock.ttf").string();
  std::string fontPathLight =
      (ctx.exeDir / "assets" / "Kingthings Petrock light.ttf").string();
  io.Fonts->AddFontFromFileTTF(fontPath.c_str(), 32.0f);
  io.Fonts->AddFontFromFileTTF(fontPathLight.c_str(), 24.0f);
  ApplyOblivionTheme();
  ImGui_ImplSDL2_InitForOpenGL(ctx.window, ctx.gl_context);
  ImGui_ImplOpenGL3_Init(ctx.glsl_version);
  std::string bgPath = (ctx.exeDir / "assets" / "skillmenuBG.png").string();
  if (!LoadBackgroundTexture(ctx.background, bgPath.c_str())) {
    return false;
  }
  std::string sbPath = (ctx.exeDir / "assets" / "scrollbar.png").string();
  if (!LoadBackgroundTexture(ctx.scrollbarTrack, sbPath.c_str())) {
    return false;
  }
  std::string sbHandlePath =
      (ctx.exeDir / "assets" / "scrollbarHandle.png").string();
  if (!LoadBackgroundTexture(ctx.scrollbarHandle, sbHandlePath.c_str())) {
    return false;
  }
  GLint boundTexture;
  glGetIntegerv(GL_TEXTURE_BINDING_2D, &boundTexture);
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

  ImDrawList *bgDrawList = ImGui::GetBackgroundDrawList();

  ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
  SDL_GL_SwapWindow(ctx.window);
}

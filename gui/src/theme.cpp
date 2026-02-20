#include "Painting.h"

void ApplyOblivionTheme() {
  ImGuiStyle &style = ImGui::GetStyle();
  ImVec4 *colors = style.Colors;
  // style.WindowPadding = ImVec2(100, 100);

  // Light parchment color palette (like the screenshot)
  ImVec4 parchmentBg = ImVec4(0.92f, 0.87f, 0.75f, 0.0f); // Light tan/cream
  ImVec4 parchmentDark =
      ImVec4(0.85f, 0.80f, 0.68f, 0.8f); // Slightly darker parchment
  ImVec4 textColor = ImVec4(0.25f, 0.15f, 0.10f, 1.0f);   // Dark brown text
  ImVec4 redProgress = ImVec4(0.75f, 0.15f, 0.12f, 1.0f); // Oblivion dark red
  ImVec4 beigeProgress =
      ImVec4(0.89f, 0.85f, 0.72f, 1.0f); // Light Beige/tan for unfilled
  ImVec4 goldAccent = ImVec4(0.85f, 0.65f, 0.25f, 1.0f);  // Darker gold
  ImVec4 borderColor = ImVec4(0.45f, 0.35f, 0.25f, 0.8f); // Brown border

  // Window
  colors[ImGuiCol_WindowBg] = parchmentBg;
  colors[ImGuiCol_ChildBg] = parchmentBg;
  colors[ImGuiCol_Border] = borderColor;

  // Text
  colors[ImGuiCol_Text] = textColor;
  colors[ImGuiCol_TextDisabled] = ImVec4(0.5f, 0.45f, 0.40f, 1.0f);

  // Headers
  colors[ImGuiCol_Header] = parchmentDark;
  colors[ImGuiCol_HeaderHovered] = ImVec4(0.80f, 0.75f, 0.63f, 1.0f);
  colors[ImGuiCol_HeaderActive] = ImVec4(0.75f, 0.70f, 0.58f, 1.0f);

  // Buttons
  colors[ImGuiCol_Button] = parchmentDark;
  colors[ImGuiCol_ButtonHovered] = ImVec4(0.80f, 0.75f, 0.63f, 1.0f);
  colors[ImGuiCol_ButtonActive] = ImVec4(0.75f, 0.70f, 0.58f, 1.0f);

  // Progress bars - Oblivion style (red fill, beige background)
  colors[ImGuiCol_PlotHistogram] = redProgress;
  colors[ImGuiCol_PlotHistogramHovered] = ImVec4(0.85f, 0.25f, 0.20f, 1.0f);
  colors[ImGuiCol_FrameBg] = beigeProgress; // Background of progress bar

  // Input frames
  colors[ImGuiCol_FrameBgHovered] = ImVec4(0.88f, 0.83f, 0.71f, 1.0f);
  colors[ImGuiCol_FrameBgActive] = ImVec4(0.85f, 0.80f, 0.68f, 1.0f);

  // Checkboxes
  colors[ImGuiCol_CheckMark] = textColor;

  // Popups
  colors[ImGuiCol_PopupBg] = ImVec4(0.90f, 0.85f, 0.73f, 0.98f);

  // Scrollbars
  colors[ImGuiCol_ScrollbarBg] = ImVec4(0.85f, 0.80f, 0.68f, 0.6f);
  colors[ImGuiCol_ScrollbarGrab] = ImVec4(0.65f, 0.55f, 0.45f, 0.8f);
  colors[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.70f, 0.60f, 0.48f, 1.0f);
  colors[ImGuiCol_ScrollbarGrabActive] = ImVec4(0.75f, 0.65f, 0.50f, 1.0f);

  // Separator
  colors[ImGuiCol_Separator] = borderColor;
  colors[ImGuiCol_SeparatorHovered] = ImVec4(0.55f, 0.45f, 0.35f, 1.0f);
  colors[ImGuiCol_SeparatorActive] = ImVec4(0.65f, 0.55f, 0.45f, 1.0f);

  // Style settings
  style.WindowRounding = 0.0f;
  style.FrameRounding = 2.0f;
  style.ScrollbarRounding = 3.0f;
  style.GrabRounding = 2.0f;
  style.WindowBorderSize = 2.0f;
  style.FrameBorderSize = 1.0f;
  style.PopupBorderSize = 2.0f;
  style.WindowPadding = ImVec2(12, 12);
  style.FramePadding = ImVec2(8, 4);
  style.ItemSpacing = ImVec2(8, 6);
}

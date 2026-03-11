#include "Painting.h"
#include "imgui.h"
#include "imgui_internal.h"
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <unordered_map>
#include <vector>

void RenderTabBar(GUIContext &ctx, CharSheet &sheet) {

  const char *tabNames[] = {"Gen", "Attr", "Skill", "Class", "Stat", "Sys"};
  float buttonWidth = 75.0f;

  float spacing = ImGui::GetStyle().ItemSpacing.x;
  float totalWidth = (buttonWidth * 6) + (spacing * 5);
  float windowWidth = ImGui::GetContentRegionAvail().x;
  float offsetX = (windowWidth - totalWidth) * 0.5f;

  if (offsetX > 0) {
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + offsetX);
  }

  for (int i = 0; i < 6; i++) {
    if (i > 0)
      ImGui::SameLine();
    bool selected = (ctx.state.currentTab == static_cast<MenuTab>(i));

    if (selected) {
      ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.70f, 0.58f, 1.0f));
    }

    if (ImGui::Button(tabNames[i], ImVec2(buttonWidth, 75))) {
      ctx.state.currentTab = static_cast<MenuTab>(i);
    };

    if (selected) {
      ImGui::PopStyleColor();
    }
  }
}

void RenderCustomScrollbar(const BackgroundTexture &track,
                           const BackgroundTexture &handle, ImGuiWindow *window,
                           float contentHeight) {
  if (!window || contentHeight <= window->Size.y)
    return;

  static bool isDragging = false;
  static std::string draggingWindow = "";

  ImDrawList *drawList = ImGui::GetWindowDrawList();
  ImVec2 windowPos = window->Pos;
  ImVec2 windowSize = window->Size;

  float scrollbarWidth = 20.0f;
  float scrollbarX = windowPos.x + windowSize.x - scrollbarWidth;
  float scrollbarY = windowPos.y;
  float scrollbarHeight = windowSize.y;

  drawList->AddImage(
      (ImTextureID)(intptr_t)track.textureID, ImVec2(scrollbarX, scrollbarY),
      ImVec2(scrollbarX + scrollbarWidth, scrollbarY + scrollbarHeight),
      ImVec2(0, 0), ImVec2(1, 1));

  // Track area where handle can move (between arrows)
  float trackStartY = scrollbarY + 30.0f;
  float trackHeight = scrollbarHeight - 50.0f;

  // Calculate handle size and position
  float visibleRatio = windowSize.y / contentHeight;
  float handleHeight = 50.0f;

  float scrollMax = contentHeight - windowSize.y;
  float scrollRatio = (scrollMax > 0) ? (window->Scroll.y / scrollMax) : 0.0f;

  // Handle constrained to track area
  float handleY = trackStartY + (trackHeight - handleHeight) * scrollRatio;

  drawList->AddImage(
      (ImTextureID)(intptr_t)handle.textureID, ImVec2(scrollbarX, handleY),
      ImVec2(scrollbarX + scrollbarWidth, handleY + handleHeight), ImVec2(0, 0),
      ImVec2(1, 1));

  ImVec2 mousePos = ImGui::GetMousePos();

  bool inTrack =
      (mousePos.x >= scrollbarX && mousePos.x <= scrollbarX + scrollbarWidth &&
       mousePos.y >= trackStartY && mousePos.y <= trackStartY + trackHeight);

  if (inTrack && ImGui::IsMouseClicked(0)) {
    isDragging = true;
    draggingWindow = window->Name;
  }

  if (isDragging && draggingWindow == window->Name) {
    if (ImGui::IsMouseDown(0)) {
      float clickY = mousePos.y - trackStartY - handleHeight * 0.5f;
      float newScrollRatio = clickY / (trackHeight - handleHeight);
      newScrollRatio = std::clamp(newScrollRatio, 0.0f, 1.0f);
      window->Scroll.y = newScrollRatio * scrollMax;
    } else {
      // Release drag when mouse button released
      isDragging = false;
      draggingWindow = "";
    }
  }
}

void RenderAttributePanel(CharSheet &sheet) {
  ImGui::BeginChild("Attributes", ImVec2(300, 0), false,
                    ImGuiWindowFlags_NoScrollbar);
  ImGui::Text("Attributes:");
  ImGui::Separator();

  for (const auto &attr : sheet.attributes) {
    if (attr.name.empty())
      continue;

    ImGui::Text("%s", attr.name.c_str());
    ImGui::SameLine(ImGui::GetContentRegionAvail().x -
                    ImGui::CalcTextSize("0000").x);
    ImGui::TextColored(ImVec4(0.35f, 0.39f, 0.55f, 1.0f), "%d",
                       attr.calculatedValue);

    float progress = attr.calculatedValue / 100.0f;
    ImGui::ProgressBar(progress, ImVec2(-1, 12.0f), "");
  }
  ImGui::EndChild();
};

void RenderAttributesPage(CharSheet &sheet, GUIContext &ctx) {
  auto &state = ctx.state;
  ImGui::BeginTable("AttributesLayout", 2, ImGuiTableFlags_BordersInnerV);
  ImGui::TableSetupColumn("Left", ImGuiTableColumnFlags_WidthFixed, 220.0f);
  ImGui::TableSetupColumn("Right", ImGuiTableColumnFlags_WidthStretch);

  ImGui::TableNextRow();

  // Left column - Attribute list (clickable)
  ImGui::TableNextColumn();
  ImGui::Text("Attributes:");
  ImGui::Separator();

  for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
    const auto &attr = sheet.attributes[i];
    if (attr.name.empty())
      continue;

    ImGui::PushID(i);

    // Clickable attribute row
    bool isSelected = (state.selectedAttributeID == static_cast<int>(i));
    if (isSelected) {
      ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.70f, 0.58f, 1.0f));
    }

    if (ImGui::Button(attr.name.c_str(), ImVec2(150, 0))) {
      state.selectedAttributeID = static_cast<int>(i);
    }

    if (isSelected) {
      ImGui::PopStyleColor();
    }

    // Show value next to name
    ImGui::SameLine();
    ImGui::TextColored(ImVec4(0.35f, 0.39f, 0.55f, 1.0f), "%d",
                       attr.calculatedValue);

    ImGui::PopID();
  }

  // Right column - scrollable details pane
  ImGui::TableNextColumn();

  ImGui::BeginChild("AttributeDetails", ImVec2(0, 0), false,
                    ImGuiWindowFlags_NoScrollbar);

  if (state.selectedAttributeID >= 0 &&
      state.selectedAttributeID < static_cast<int>(AttributeID::COUNT)) {

    const auto &attr = sheet.attributes[state.selectedAttributeID];

    ImGui::Text("%s", attr.name.c_str());
    ImGui::Separator();

    // Attribute value breakdown
    ImGui::Text("Base Value: %d", attr.baseValue);
    ImGui::Text("Class Bonus: ");
    ImGui::SameLine();
    ImGui::TextColored(ImVec4(0.35f, 0.39f, 0.55f, 1.0f), "%d",
                       attr.classBonusValue);
    ImGui::Text("Total: ");
    ImGui::SameLine();
    ImGui::TextColored(ImVec4(0.35f, 0.39f, 0.55f, 1.0f), "%d",
                       attr.calculatedValue);
    ImGui::Separator();
    ImGui::Text("Description:");

    float wrapWidth =
        ImGui::GetContentRegionAvail().x - 20.0f; // Leave 20px on right
    ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + wrapWidth);
    ImGui::TextWrapped("%s", attr.description.c_str());
    ImGui::PopTextWrapPos();

    ImGui::Separator();
    ImGui::Text("Governing Skills:");

    // Show skills that affect this attribute
    if (!attr.governedBy.empty()) {
      for (const auto &[skillName, weight] : attr.governedBy) {
        ImGui::Text("  %s (%.2f)", skillName.c_str(), weight);
      }
      ImGui::Separator();
      ImGui::Text("Total Skill Leverage: ");

      ImGui::SameLine();
      ImGui::TextColored(ImVec4(0.35f, 0.39f, 0.55f, 1.0f), "%.2f",
                         attr.totalSkillLeverage);
    } else {
      ImGui::Text("  No skills governing this attribute");
    }

  } else {
    ImGui::TextWrapped("Select an attribute to view details");
  }

  float detailsHeight = ImGui::GetCursorPosY();
  ImGuiWindow *detailsWindow = ImGui::GetCurrentWindow();

  ImGui::EndChild(); // AttributeDetails

  ImGui::EndTable();
  RenderCustomScrollbar(ctx.scrollbarTrack, ctx.scrollbarHandle, detailsWindow,
                        detailsHeight);
}

// static bool openPopup = false;

void RenderSkillProgressionPlot(const Skill &skill, float width, float height) {
  ImDrawList *drawList = ImGui::GetWindowDrawList();
  ImVec2 plotPos = ImGui::GetCursorScreenPos();

  // Margins for axis labels
  float marginLeft = 5.0f;
  float marginBottom = 20.0f;
  float marginTop = 20.0f;
  float marginRight = 10.0f;

  ImVec2 plotSize(width - marginLeft - marginRight,
                  height - marginTop - marginBottom);

  plotPos = ImVec2(plotPos.x + marginLeft, plotPos.y + marginTop);

  drawList->AddRectFilled(
      plotPos, ImVec2(plotPos.x + plotSize.x, plotPos.y + plotSize.y),
      ImGui::GetColorU32(ImVec4(0.85f, 0.83f, 0.79f, 1.0f)));

  drawList->AddRect(
      plotPos, ImVec2(plotPos.x + plotSize.x, plotPos.y + plotSize.y),
      ImGui::GetColorU32(ImVec4(0.45f, 0.35f, 0.25f, 1.0f)), 0.0f, 0, 2.0f);

  const auto &tiers = skill.hasCustomTiers ? skill.customTiers : globalTiers;

  // Get the actual Master tier threshold
  uint32_t masterThreshold = 500000; // Default
  for (const auto &tier : tiers) {
    if (tier.tier == SkillTier::MASTER) {
      masterThreshold = tier.xpThreshold;
      break;
    }
  }

  // Set max XP to slightly beyond Master for visualization
  uint32_t maxXP = masterThreshold * 1.2f; // 20% beyond Master
  float maxLvl = 0.0f;

  uint32_t tierStart, tierEnd, xpInTier;

  for (size_t i = 0; i < tiers.size(); i++) {
    tierStart = tiers[i].xpThreshold;
    tierEnd = (i + 1 < tiers.size()) ? tiers[i + 1].xpThreshold : maxXP;
    xpInTier = tierEnd - tierStart;
    maxLvl += std::pow(xpInTier, tiers[i].exponent) / tiers[i].divisor;
  }

  // Progression curve
  ImVec2 prevPoint = plotPos;
  float lvl;

  for (uint32_t xp = 0; xp <= maxXP; xp += maxXP / 300) {
    lvl = 0.0f;
    for (size_t i = 0; i < tiers.size(); i++) {
      tierStart = tiers[i].xpThreshold;
      tierEnd = (i + 1 < tiers.size()) ? tiers[i + 1].xpThreshold : UINT32_MAX;
      if (xp <= tierStart)
        break;

      uint32_t xpInTier = std::min(xp, tierEnd) - tierStart;
      lvl += std::pow(xpInTier, tiers[i].exponent) / tiers[i].divisor;
    }

    float screenX = plotPos.x + (float(xp) / maxXP) * plotSize.x;
    float screenY = plotPos.y + plotSize.y - (lvl / maxLvl) * plotSize.y;

    ImVec2 point(screenX, screenY);
    if (xp > 0) {
      drawList->AddLine(prevPoint, point,
                        ImGui::GetColorU32(ImVec4(0.75f, 0.15f, 0.12f, 1.0f)),
                        2.0f);
    }
    prevPoint = point;
  }

  ImGuiIO &io = ImGui::GetIO();
  ImFont *smallFont = io.Fonts->Fonts[1];

  // vertical tier boundaries with labels

  drawList->PushClipRect(
      plotPos, ImVec2(plotPos.x + plotSize.x, plotPos.y + plotSize.y), true);

  for (size_t i = 1; i < tiers.size(); i++) {
    float tierX =
        plotPos.x + (float(tiers[i].xpThreshold) / maxXP) * plotSize.x;

    // vertical line

    drawList->AddLine(ImVec2(tierX, plotPos.y),
                      ImVec2(tierX, plotPos.y + plotSize.y),
                      ImGui::GetColorU32(ImVec4(0.5f, 0.4f, 0.3f, 0.5f)), 1.0f);

    // tier initial on top

    char tierInitial[2] = {tierNameFromEnum(tiers[i].tier).c_str()[0], '\0'};
    drawList->AddText(smallFont, smallFont->LegacySize * 0.8f,
                      ImVec2(tierX + 5, plotPos.y + 5),
                      ImGui::GetColorU32(ImVec4(0.25f, 0.15f, 0.10f, 1.0f)),
                      tierInitial);
  }

  drawList->PopClipRect();

  // xp threshold at bottom
  for (size_t i = 1; i < tiers.size(); i++) {
    float tierX =
        plotPos.x + (float(tiers[i].xpThreshold) / maxXP) * plotSize.x;
    char xpLabel[32];
    if (tiers[i].xpThreshold >= 1000) {
      snprintf(xpLabel, sizeof(xpLabel), "%.0fK",
               tiers[i].xpThreshold / 1000.0f);
    } else {
      snprintf(xpLabel, sizeof(xpLabel), "%u", tiers[i].xpThreshold);
    }
    ImVec2 textSize = smallFont->CalcTextSizeA(smallFont->LegacySize * 0.7f,
                                               FLT_MAX, 0.0f, xpLabel);
    drawList->AddText(smallFont, smallFont->LegacySize * 0.7f,
                      ImVec2(tierX - textSize.x * 0.5f, plotPos.y + plotSize.y),
                      ImGui::GetColorU32(ImVec4(0.25f, 0.15f, 0.10f, 1.0f)),
                      xpLabel);
  }

  // Current skill XP marker
  if (skill.XP && skill.XP > 0 && skill.XP <= maxXP) {
    float markerX = plotPos.x + (float(skill.XP) / maxXP) * plotSize.x;
    float markerY =
        plotPos.y + plotSize.y - (skill.currentLvl / maxLvl) * plotSize.y;

    drawList->AddCircleFilled(
        ImVec2(markerX, markerY), 5.0f,
        ImGui::GetColorU32(ImVec4(0.0f, 0.6f, 0.0f, 1.0f)));
  }

  // Y-axis label (Level)

  drawList->AddText(smallFont, smallFont->LegacySize * 0.9f,
                    ImVec2(plotPos.x, plotPos.y - 25),
                    ImGui::GetColorU32(ImVec4(0.25f, 0.15f, 0.10f, 1.0f)),
                    "Lvl");

  // X-axis label (XP)

  ImVec2 xpTextSize = smallFont->CalcTextSizeA(smallFont->LegacySize * 0.9f,
                                               FLT_MAX, 0.0f, "XP");
  drawList->AddText(
      smallFont, smallFont->LegacySize * 0.9f,
      ImVec2(plotPos.x + plotSize.x + 5, plotPos.y + plotSize.y - xpTextSize.y),
      ImGui::GetColorU32(ImVec4(0.25f, 0.15f, 0.10f, 1.0f)), "XP");

  // Reserve space in ImGui layout
  ImGui::Dummy(plotSize);
}

void RenderEditSkillPopup(CharSheet &sheet, GUIContext &ctx) {
  // Set up buffers (static so they persist)
  static bool skillBuffersInitialized = false;
  static char skillNameBuf[128];
  static char skillDescBuf[512];
  static char unitNameBuf[64];
  static struct TierInput {
    uint32_t xpThreshold;
    float wantedLevel;
    float exponent;
    float calculatedDivisor;
  } tierInputs[5];
  static int inputType;
  static int xpPerUnit;
  static int daysUntilDecay;
  static float decayRate;
  static float attributeWeights[8];
  static bool useCustomTiers;

  if (ctx.state.showEditSkillPopup) {
    ImVec2 winCenter = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(winCenter, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

    // Initialize buffers when popup opens
    const auto &skill = sheet.skills[ctx.state.selectedSkillID];

    strncpy(skillNameBuf, skill.name.c_str(), sizeof(skillNameBuf) - 1);
    skillNameBuf[sizeof(skillNameBuf) - 1] = '\0';

    strncpy(skillDescBuf, skill.description.c_str(), sizeof(skillDescBuf) - 1);
    skillDescBuf[sizeof(skillDescBuf) - 1] = '\0';

    strncpy(unitNameBuf, skill.unitName.c_str(), sizeof(unitNameBuf) - 1);
    unitNameBuf[sizeof(unitNameBuf) - 1] = '\0';

    inputType = static_cast<int>(skill.inputType);
    xpPerUnit = skill.xpPerUnit;
    daysUntilDecay = skill.daysUntilDecay;
    decayRate = skill.decayRate;

    for (size_t i = 0; i < 8; i++)
      attributeWeights[i] = skill.weights[i];

    useCustomTiers = skill.hasCustomTiers;

    if (useCustomTiers) {
      float cumulativeLevel = 0.0f;

      for (size_t i = 0; i < 5; i++) {
        tierInputs[i].xpThreshold = skill.customTiers[i].xpThreshold;
        tierInputs[i].exponent = skill.customTiers[i].exponent;
        tierInputs[i].calculatedDivisor = skill.customTiers[i].divisor;

        // Calculate XP in this tier
        uint32_t xpInTier;
        if (i < 4)
          xpInTier = skill.customTiers[i + 1].xpThreshold -
                     skill.customTiers[i].xpThreshold;
        else
          xpInTier = 500000; // Assume 500k XP beyond master threshold

        // Calculate level gain in this tier
        float levelGainInTier =
            std::pow(xpInTier, skill.customTiers[i].exponent) /
            skill.customTiers[i].divisor;

        // Add to cumulative
        cumulativeLevel += levelGainInTier;

        // Store cumulative level (what UI displays as "Next Tier Target Level")
        tierInputs[i].wantedLevel = cumulativeLevel;
      }
    } else {
      tierInputs[0] = {1, 20.0f, 0.6f, 1.0f};
      tierInputs[1] = {10000, 45.0f, 0.5f, 1.0f};
      tierInputs[2] = {50000, 70.0f, 0.4f, 1.0f};
      tierInputs[3] = {250000, 90.0f, 0.3f, 1.0f};
      tierInputs[4] = {500000, 110.0f, 0.2f, 1.0f};
    }

    ImGui::OpenPopup("Edit Skill");
    ctx.state.showEditSkillPopup = false;
  }

  if (ImGui::BeginPopupModal("Edit Skill", nullptr,
                             ImGuiWindowFlags_AlwaysAutoResize |
                                 ImGuiWindowFlags_NoMove)) {

    ImGui::BeginChild("SkillEditPopup", ImVec2(700, 500), false,
                      ImGuiWindowFlags_NoScrollbar);

    ImGui::Text("Skill Name:");
    ImGui::InputText("##name", skillNameBuf, sizeof(skillNameBuf));

    ImGui::Text("Description:");
    ImGui::InputTextMultiline("##desc", skillDescBuf, sizeof(skillDescBuf),
                              ImVec2(650, 100), ImGuiInputTextFlags_None);

    ImGui::Separator();

    ImGui::Text("Input Type:");
    ImGui::RadioButton("Hourly", &inputType, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Event", &inputType, 1);
    ImGui::SameLine();
    ImGui::RadioButton("Reps", &inputType, 2);

    ImGui::Text("XP per Unit:");
    ImGui::InputInt("##xpPerUnit", &xpPerUnit);

    ImGui::Text("Unit Name:");
    ImGui::InputText("##unitName", unitNameBuf, sizeof(unitNameBuf));

    ImGui::Separator();

    ImGui::Text("Decay Settings:");
    ImGui::SliderInt("Days Until Decay", &daysUntilDecay, 0, 30);
    ImGui::SliderFloat("Decay Rate", &decayRate, 0.0f, 0.1f, "%.3f");

    ImGui::Separator();

    ImGui::Text("Attribute Weights:");
    for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
      std::string attrName = attrNameFromID(static_cast<AttributeID>(i));
      ImGui::SliderFloat(attrName.c_str(), &attributeWeights[i], -1.0f, 2.0f);
    }

    ImGui::Separator();
    ImGui::Checkbox("Use Custom Tiers", &useCustomTiers);

    // Build preview skill
    Skill previewSkill =
        sheet.skills[ctx.state.selectedSkillID]; // Copy existing

    previewSkill.name = std::string(skillNameBuf);
    previewSkill.description = std::string(skillDescBuf);
    previewSkill.unitName = std::string(unitNameBuf);
    previewSkill.inputType = static_cast<XPInputType>(inputType);
    previewSkill.xpPerUnit = xpPerUnit;
    previewSkill.daysUntilDecay = daysUntilDecay;
    previewSkill.decayRate = decayRate;
    previewSkill.hasCustomTiers = useCustomTiers;

    for (size_t i = 0; i < 8; i++) {
      previewSkill.weights[i] = attributeWeights[i];
    }

    if (useCustomTiers) {
      ImGui::Separator();
      ImGui::Text("Custom Tier Configuration:");
      const char *tierNames[] = {"Novice", "Apprentice", "Journeyman", "Expert",
                                 "Master"};

      for (int i = 0; i < 5; i++) {
        ImGui::PushID(i);
        ImGui::Text("%s:", tierNames[i]);

        if (i == 0) {
          tierInputs[i].xpThreshold = 1;
          ImGui::BeginDisabled();
          ImGui::InputScalar("XP Threshold", ImGuiDataType_U32,
                             &tierInputs[i].xpThreshold);
          ImGui::EndDisabled();
        } else {
          ImGui::InputScalar("XP Threshold", ImGuiDataType_U32,
                             &tierInputs[i].xpThreshold);
        }

        ImGui::SliderFloat("Next Tier Target Level", &tierInputs[i].wantedLevel,
                           1.0f, 120.0f);
        ImGui::SliderFloat("Exponent", &tierInputs[i].exponent, 0.1f, 1.9f,
                           "%.2f");

        uint32_t xpInTier =
            (i == 4)
                ? 500000
                : (tierInputs[i + 1].xpThreshold - tierInputs[i].xpThreshold);

        float levelGain =
            (i == 0)
                ? tierInputs[i].wantedLevel
                : (tierInputs[i].wantedLevel - tierInputs[i - 1].wantedLevel);

        if (levelGain > 0 && xpInTier > 0) {
          tierInputs[i].calculatedDivisor =
              std::pow(xpInTier, tierInputs[i].exponent) / levelGain;
        } else {
          tierInputs[i].calculatedDivisor = 1.0f;
        }

        ImGui::Text("Divisor: %.2f", tierInputs[i].calculatedDivisor);
        ImGui::Separator();

        previewSkill.customTiers[i].tier = static_cast<SkillTier>(i);
        previewSkill.customTiers[i].xpThreshold = tierInputs[i].xpThreshold;
        previewSkill.customTiers[i].exponent = tierInputs[i].exponent;
        previewSkill.customTiers[i].divisor = tierInputs[i].calculatedDivisor;

        ImGui::PopID();
      }
    }

    ImGuiWindow *editWindow = ImGui::GetCurrentWindow();
    float editHeight = ImGui::GetCursorPosY();
    ImGui::EndChild();

    RenderCustomScrollbar(ctx.scrollbarTrack, ctx.scrollbarHandle, editWindow,
                          editHeight);

    ImGui::Separator();
    ImGui::Text("Progression Preview:");
    RenderSkillProgressionPlot(previewSkill, 650.0f, 200.0f);
    ImGui::Dummy(ImVec2(0, 30));
    ImGui::Separator();

    if (ImGui::Button("Save Edits", ImVec2(150, 0))) {
      // UPDATE the existing skill (don't push new one!)
      sheet.skills[ctx.state.selectedSkillID] = previewSkill;
      sheet.save(ctx.cfg.charSheetPath);
      ImGui::CloseCurrentPopup();
    }

    ImGui::SameLine();
    if (ImGui::Button("Cancel", ImVec2(150, 0))) {
      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }
}

void RenderCreateSkillPopup(CharSheet &sheet, GUIContext &ctx) {
  if (ctx.state.showCreateSkillPopup) {
    ImVec2 winCenter = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(winCenter, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

    ImGui::OpenPopup("Create Custom Skill");
    ctx.state.showCreateSkillPopup = false;
  }

  if (ImGui::BeginPopupModal("Create Custom Skill", nullptr,
                             ImGuiWindowFlags_AlwaysAutoResize |
                                 ImGuiWindowFlags_NoMove)) {
    ImGui::BeginChild("SkillCreationPopup", ImVec2(700, 500), false,
                      ImGuiWindowFlags_NoScrollbar);
    static char skillName[128] = "";
    static char skillDesc[1024] = "";
    static char unitName[64] = "units";
    static int inputType = 0; // 0=Hourly, 1=Event, 2=Rep
    static int xpPerUnit = 100;
    static int daysUntilDecay = 3;
    static float decayRate = 0.01f;
    static float attributeWeights[8] = {0};
    static bool useCustomTiers = false;
    // Custom tier data (static so it persists)
    static struct TierInput {
      uint32_t xpThreshold;
      float wantedLevel;
      float exponent;
      float calculatedDivisor;
    } tierInputs[5] = {
        {1, 20.0f, 0.6f, 1.0f},      // Novice (always starts at 1)
        {10000, 45.0f, 0.5f, 1.0f},  // Apprentice
        {50000, 70.0f, 0.4f, 1.0f},  // Journeyman
        {250000, 90.0f, 0.3f, 1.0f}, // Expert
        {500000, 110.0f, 0.2f, 1.0f} // Master
    };

    ImGui::Text("Skill Name:");
    ImGui::InputText("##name", skillName, sizeof(skillName));

    ImGui::Text("Description:");
    ImGui::InputTextMultiline("##desc", skillDesc, sizeof(skillDesc),
                              ImVec2(650, 100), ImGuiInputTextFlags_None);
    ImGui::Separator();

    ImGui::Text("Input Type:");
    ImGui::RadioButton("Hourly", &inputType, 0);
    ImGui::SameLine();
    ImGui::RadioButton("Event", &inputType, 1);
    ImGui::SameLine();
    ImGui::RadioButton("Reps", &inputType, 2);

    ImGui::Text("XP per Unit:");
    ImGui::InputInt("##xpPerUnit", &xpPerUnit);

    ImGui::Text("Unit Name (e.g., 'hours', 'reps', 'meters'):");
    ImGui::InputText("##unitName", unitName, sizeof(unitName));

    ImGui::Separator();

    ImGui::Text("Decay Settings:");
    ImGui::SliderInt("Days Until Decay", &daysUntilDecay, 1, 30);
    ImGui::SliderFloat("Decay Rate", &decayRate, 0.001f, 0.1f, "%.3f");

    ImGui::Separator();

    ImGui::Text("Attribute Weights:");
    for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
      std::string attrName = attrNameFromID(static_cast<AttributeID>(i));
      ImGui::SliderFloat(attrName.c_str(), &attributeWeights[i], 0.0f, 2.0f);
    }
    ImGui::Separator();
    ImGui::Checkbox("Use Custom Tiers", &useCustomTiers);

    Skill newSkill;

    newSkill.ID = static_cast<SkillID>(sheet.skills.size());
    newSkill.name = std::string(skillName);
    newSkill.description = std::string(skillDesc);
    newSkill.unitName = std::string(unitName);
    newSkill.inputType = static_cast<XPInputType>(inputType);
    newSkill.xpPerUnit = xpPerUnit;
    newSkill.daysUntilDecay = daysUntilDecay;
    newSkill.decayRate = decayRate;
    newSkill.isCustom = true;
    newSkill.isMajor = false;
    newSkill.isMinor = false;
    newSkill.XP = 0;

    for (size_t i = 0; i < 8; i++) {
      newSkill.weights[i] = attributeWeights[i];
    }

    if (useCustomTiers) {
      ImGui::Separator();
      ImGui::Text("Custom Tier Configuration:");
      const char *tierNames[] = {"Novice", "Apprentice", "Journeyman", "Expert",
                                 "Master"};
      newSkill.hasCustomTiers = true;

      for (int i = 0; i < 5; i++) {
        ImGui::PushID(i);
        ImGui::Text("%s:", tierNames[i]);

        // Novice always starts at 1
        if (i == 0) {
          tierInputs[i].xpThreshold = 1;
          ImGui::BeginDisabled();
          ImGui::InputScalar("XP Threshold", ImGuiDataType_U32,
                             &tierInputs[i].xpThreshold);
          ImGui::EndDisabled();
        } else {
          ImGui::InputScalar("XP Threshold", ImGuiDataType_U32,
                             &tierInputs[i].xpThreshold);
        }

        ImGui::SliderFloat("Next Tier Target Level", &tierInputs[i].wantedLevel,
                           1.0f, 120.0f);
        ImGui::SliderFloat("Exponent", &tierInputs[i].exponent, 0.1f, 1.9f,
                           "%.2f");
        // Calculate divisor
        uint32_t xpInTier;
        if (i == 4) {        // Master tier
          xpInTier = 500000; // Assume some XP beyond master
        } else {
          xpInTier = tierInputs[i + 1].xpThreshold - tierInputs[i].xpThreshold;
        }

        float levelGain =
            (i == 0)
                ? tierInputs[i].wantedLevel
                : (tierInputs[i].wantedLevel - tierInputs[i - 1].wantedLevel);

        if (levelGain > 0 && xpInTier > 0) {
          tierInputs[i].calculatedDivisor =
              std::pow(xpInTier, tierInputs[i].exponent) / levelGain;
        } else {
          tierInputs[i].calculatedDivisor = 1.0f;
        }
        ImGui::Text("Divisor: %.2f", tierInputs[i].calculatedDivisor);
        ImGui::Separator();
        // Add to skill's custom tiers
        newSkill.customTiers[i].tier = static_cast<SkillTier>(i);
        newSkill.customTiers[i].xpThreshold = tierInputs[i].xpThreshold;
        newSkill.customTiers[i].exponent = tierInputs[i].exponent;
        newSkill.customTiers[i].divisor = tierInputs[i].calculatedDivisor;

        ImGui::PopID();
      }
    } else {
      newSkill.hasCustomTiers = false;
    }

    ImGuiWindow *creationWindow = ImGui::GetCurrentWindow();
    float creationHeight = ImGui::GetCursorPosY();

    ImGui::EndChild();
    RenderCustomScrollbar(ctx.scrollbarTrack, ctx.scrollbarHandle,
                          creationWindow, creationHeight);

    ImGui::Separator();
    ImGui::Text("Progression Preview:");
    RenderSkillProgressionPlot(newSkill, 650.0f, 200.0f);
    ImGui::Dummy(ImVec2(0, 30));
    ImGui::Separator();

    if (ImGui::Button("Create Skill", ImVec2(150, 0))) {
      sheet.skills.push_back(newSkill);
      sheet.save(ctx.cfg.charSheetPath);

      memset(skillName, 0, sizeof(skillName));
      memset(skillDesc, 0, sizeof(skillDesc));
      strcpy(unitName, "units");
      inputType = 0;
      xpPerUnit = 100;
      daysUntilDecay = 3;
      decayRate = 0.01f;
      memset(attributeWeights, 0, sizeof(attributeWeights));
      useCustomTiers = false;

      ImGui::CloseCurrentPopup();
    }
    ImGui::SameLine();
    if (ImGui::Button("Cancel", ImVec2(150, 0))) {
      // clear skill

      ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
  }
}

void RenderSkillsPage(CharSheet &sheet, GUIContext &ctx) {
  auto &state = ctx.state;
  ImGui::BeginTable("SkillsLayout", 2, ImGuiTableFlags_BordersInnerV);
  ImGui::TableSetupColumn("Left", ImGuiTableColumnFlags_WidthFixed, 280.0f);
  ImGui::TableSetupColumn("Right", ImGuiTableColumnFlags_WidthStretch);

  ImGui::TableNextRow();

  // Left column - Skill list (clickable, scrollable)
  ImGui::TableNextColumn();

  ImGui::Text("Skills");
  ImGui::Separator();

  static bool showAllSkills = false;
  ImGui::Checkbox("Show all skills", &showAllSkills);

  // Sort options
  static int sortMode = 0; // 0=Level, 1=Name, 2=Major/Minor
  const char *sortLabels[] = {"Sort: Lvl", "Sort: Name", "Sort: Maj/Min"};

  if (ImGui::Button(sortLabels[sortMode], ImVec2(-1, 0))) {
    sortMode = (sortMode + 1) % 3; // Cycle through 0 -> 1 -> 2 -> 0
  }

  ImGui::Separator();

  ImGui::BeginChild("SkillList", ImVec2(0, 0), false,
                    ImGuiWindowFlags_NoScrollbar);

  // Collect skills
  std::vector<Skill *> skills;
  for (auto &skill : sheet.skills) {
    if (showAllSkills || skill.currentLvl > 0) {
      skills.push_back(&skill);
    }
  }
  // Sort based on selected mode
  switch (sortMode) {
  case 0: // By Level (descending)
    std::sort(skills.begin(), skills.end(), [](const Skill *a, const Skill *b) {
      return a->currentLvl > b->currentLvl;
    });
    break;
  case 1: // By Name (alphabetical)
    std::sort(skills.begin(), skills.end(),
              [](const Skill *a, const Skill *b) { return a->name < b->name; });
    break;
  case 2: // By Major/Minor (major first, then by level)
    std::sort(skills.begin(), skills.end(), [](const Skill *a, const Skill *b) {
      if (a->isMajor != b->isMajor)
        return a->isMajor; // Major skills first
      if (a->isMinor != b->isMinor)
        return a->isMinor;                  // Minor skills second
      return a->currentLvl > b->currentLvl; // Then by level
    });
    break;
  }

  // Render skill rows
  for (auto *skill : skills) {
    ImGui::PushID(skill->ID);

    bool isSelected = (state.selectedSkillID == skill->ID);
    if (isSelected) {
      ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.70f, 0.58f, 1.0f));
    }

    // Clickable skill button
    if (ImGui::Button(skill->name.c_str(), ImVec2(200, 0))) {
      state.selectedSkillID = skill->ID;
    }

    if (isSelected) {
      ImGui::PopStyleColor();
    }

    // Skill level
    ImGui::SameLine();
    if (skill->isMajor) {
      ImGui::TextColored(ImVec4(0.86f, 0.34f, 0.34f, 1.0f), "%.1f",
                         skill->currentLvl);
    } else if (skill->isMinor) {
      ImGui::TextColored(ImVec4(0.2f, 0.66f, 0.41f, 1.0f), "%.1f",
                         skill->currentLvl);
    } else {
      ImGui::TextColored(ImVec4(0.35f, 0.39f, 0.55f, 1.0f), "%.1f",
                         skill->currentLvl);
    }

    // Progress bar to next level
    float lvlProgress = std::min(skill->currentLvl / 100.0f, 100.0f);
    float textHeight = ImGui::GetTextLineHeight();
    float barHeight = 10.0f;
    float yOffset = (textHeight - barHeight) * 0.5f;

    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + yOffset);
    ImGui::ProgressBar(lvlProgress, ImVec2(250.0f, 10), "");

    ImGui::PopID();
  }

  float skillListHeight = ImGui::GetCursorPosY();
  ImGuiWindow *skillListWindow = ImGui::GetCurrentWindow();

  ImGui::Separator();
  if (ImGui::Button("Create Custom Skill", ImVec2(220, 0))) {
    ctx.state.showCreateSkillPopup = true;
  }

  ImGui::EndChild(); // SkillList
  // Right column - Selected skill details
  ImGui::TableNextColumn();

  ImGui::BeginChild("SkillDetails", ImVec2(0, 0), false,
                    ImGuiWindowFlags_NoScrollbar);

  static int n_units = 5;
  static bool openPopup = false;

  if (state.selectedSkillID >= 0 &&
      state.selectedSkillID < sheet.skills.size()) {
    const auto &skill = sheet.skills[state.selectedSkillID];

    // Skill name with Add XP button
    ImGui::Text("%s", skill.name.c_str());

    char buttonLabel[64];

    // Edit skill button
    ImGui::SameLine();
    if (ImGui::Button("Edit Skill..."))
      ctx.state.showEditSkillPopup = true;

    if (skill.isCustom) {
      ImGui::SameLine();
      if (ImGui::Button("Remove Skill")) {
        ImGui::OpenPopup("ConfirmRemoveSkill");
      }
      if (ImGui::BeginPopupModal("ConfirmRemoveSkill", nullptr,
                                 ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Remove \"%s\"?", skill.name.c_str());
        ImGui::Text("This cannot be undone.");
        ImGui::Separator();
        if (ImGui::Button("Remove", ImVec2(120, 0))) {
          sheet.removeCustomSkill(state.selectedSkillID);
          state.selectedSkillID = -1;
          ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120, 0))) {
          ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
      }
    }

    // Add XP button based on input type
    if (skill.inputType == XPInputType::HOURLY) {
      snprintf(buttonLabel, sizeof(buttonLabel), "+ %s",
               skill.unitName.c_str());
      if (ImGui::SmallButton(buttonLabel)) {
        sheet.logActivity(skill.ID, 1);
        sheet.recalcAttr();
      }
    } else if (skill.inputType == XPInputType::EVENT) {
      snprintf(buttonLabel, sizeof(buttonLabel), "+ %s",
               skill.unitName.c_str());
      if (ImGui::SmallButton(buttonLabel)) {
        sheet.logActivity(skill.ID, 1);
        sheet.recalcAttr();
      }
    } else {
      if (ImGui::SmallButton("+ Units")) {
        openPopup = true;
      }
    }

    ImGui::Separator();

    // Skill stats
    ImGui::Text("Level: ");
    ImGui::SameLine();
    ImGui::TextColored(ImVec4(0.35f, 0.39f, 0.55f, 1.0f), "%.1f",
                       skill.currentLvl);
    ImGui::Text("XP: %u", skill.XP);
    ImGui::Text("Tier: %s", tierNameFromEnum(getTier(skill).tier).c_str());
    if (skill.isMajor) {
      ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), "MAJOR SKILL");
    }
    if (skill.isMinor) {
      ImGui::TextColored(ImVec4(0.2f, 0.66f, 0.41f, 1.0f), "Minor Skill");
    }

    ImGui::Separator();

    // Progress bar to next level
    float lvlProgress = skill.currentLvl - std::floor(skill.currentLvl);
    int currentLvl = static_cast<int>(std::floor(skill.currentLvl));

    ImGui::Text("Progress to Level %d:", currentLvl + 1);
    ImGui::ProgressBar(lvlProgress, ImVec2(300, 12), "");

    ImGui::Separator();
    ImGui::Text("Description:");
    ImGui::TextWrapped("%s", skill.description.c_str());

    ImGui::Separator();
    ImGui::Text("Affects Attributes:");
    for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
      if (skill.weights[i] > 0.0f) {
        ImGui::Text("  %s: %.2f",
                    attrNameFromID(static_cast<AttributeID>(i)).c_str(),
                    skill.weights[i]);
      }
    }
    ImGui::Separator();

    std::chrono::system_clock::time_point now =
        std::chrono::system_clock::now();
    auto hours =
        std::chrono::duration_cast<std::chrono::hours>(now - skill.lastActivity)
            .count();
    int days = hours / 24;
    int daysNowUntilDecay = skill.daysUntilDecay - days;

    if (daysNowUntilDecay >= 0)
      ImGui::Text("Days until decay: %d", daysNowUntilDecay);
    else
      ImGui::Text("Skill Decaying for %d days", -daysNowUntilDecay);

    ImGui::Text("Decay rate: %.2f %%", skill.decayRate * 100);
    ImGui::Separator();
    ImGui::Text("Learning curve :");

    // Render learning curve
    RenderSkillProgressionPlot(skill, 330.0f, 170.0f);
    // Add padding at bottom
    ImGui::Dummy(ImVec2(0, 40.0f));

    // XP Input Popup
    if (openPopup) {
      ImGui::OpenPopup("AddUnitsPopup");
      openPopup = false;
    }

    if (ImGui::BeginPopup("AddUnitsPopup")) {
      ImGui::Text("Add %s to %s", skill.unitName.c_str(), skill.name.c_str());
      ImGui::Separator();

      ImGui::InputInt("Units", &n_units);

      if (ImGui::Button("Add", ImVec2(120, 0))) {
        if (n_units > 0) {
          sheet.logActivity(skill.ID, n_units);
          sheet.recalcAttr();
        }
        ImGui::CloseCurrentPopup();
      }

      ImGui::SameLine();
      if (ImGui::Button("Cancel", ImVec2(120, 0))) {
        ImGui::CloseCurrentPopup();
      }

      ImGui::EndPopup();
    }

  } else {
    ImGui::TextWrapped("Select a skill to view details");
  }

  ImGuiWindow *skilldetailWindow = ImGui::GetCurrentWindow();
  float skilldetailHeight = ImGui::GetCursorPosY();

  ImGui::EndChild(); // SkillDetails

  RenderCreateSkillPopup(sheet, ctx);
  RenderEditSkillPopup(sheet, ctx);

  ImGui::EndTable();

  RenderCustomScrollbar(ctx.scrollbarTrack, ctx.scrollbarHandle,
                        skillListWindow, skillListHeight);
  RenderCustomScrollbar(ctx.scrollbarTrack, ctx.scrollbarHandle,
                        skilldetailWindow, skilldetailHeight);
}

void RenderGeneralPage(CharSheet &sheet) {
  // ImGui::BeginChild("General", ImVec2(0, 0), false,
  // ImGuiWindowFlags_NoScrollbar);

  ImGui::BeginTable("GeneralLayout", 2, ImGuiTableFlags_BordersInnerV);
  ImGui::TableSetupColumn("Left", ImGuiTableColumnFlags_WidthFixed, 320.0f);
  ImGui::TableSetupColumn("Right", ImGuiTableColumnFlags_WidthStretch);

  ImGui::TableNextRow();

  ImGui::TableNextColumn();
  RenderAttributePanel(sheet);

  ImGui::TableNextColumn();

  if (sheet.activeClass) {
    ImGui::Text("Active Class: %s", sheet.activeClass->name.c_str());
    ImGui::Text("Level: %d", sheet.getCurrentClassLevel());
    ImGui::Separator();

    // Major skills
    if (!sheet.activeClass->majorSkills.empty()) {
      ImGui::Text("Major skills:");
      for (SkillID id : sheet.activeClass->majorSkills) {
        const auto &skill = sheet.skills[id];
        ImGui::Text(" %s: ", skill.name.c_str());
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.35f, 0.39f, 0.55f, 1.0f), "%.1f",
                           skill.currentLvl);
      }
    }
    ImGui::Separator();

    // Minor skills
    if (!sheet.activeClass->minorSkills.empty()) {
      ImGui::Text("Minor skills: ");
      for (SkillID id : sheet.activeClass->minorSkills) {
        const auto &skill = sheet.skills[id];
        ImGui::Text(" %s: ", skill.name.c_str());
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(0.35f, 0.39f, 0.55f, 1.0f), "%.1f",
                           skill.currentLvl);
      }
    }
  } else {
    ImGui::Text("No class assigned");
  }

  ImGui::EndTable();

  // ImGui::EndChild();
}

void RenderEditClassPopup(CharSheet &sheet, GUIContext &ctx) {
  // Static buffers
  static char className[128];
  static char classDesc[1024];
  static bool selectedFavoredAttrs[8];
  static bool selectedMajorSkills[64];
  static bool selectedMinorSkills[64];
  static float requiredSkillLevels[64];

  static std::vector<Perk> perks;

  if (ctx.state.showEditClassPopup) {
    ImVec2 winCenter = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(winCenter, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

    // Find the class to edit
    auto it = std::find_if(classRegistry.begin(), classRegistry.end(),
                           [&](const PlayerClass &c) {
                             return c.ID == ctx.state.selectedClassID;
                           });

    if (it != classRegistry.end()) {
      const auto &pclass = *it;

      // Populate buffers
      strncpy(className, pclass.name.c_str(), sizeof(className) - 1);
      className[sizeof(className) - 1] = '\0';

      strncpy(classDesc, pclass.description.c_str(), sizeof(classDesc) - 1);
      classDesc[sizeof(classDesc) - 1] = '\0';

      // Clear and populate favored attributes
      memset(selectedFavoredAttrs, 0, sizeof(selectedFavoredAttrs));
      for (AttributeID attrID : pclass.favoredAttributes) {
        selectedFavoredAttrs[static_cast<size_t>(attrID)] = true;
      }

      // Clear and populate major skills
      memset(selectedMajorSkills, 0, sizeof(selectedMajorSkills));
      for (SkillID skillID : pclass.majorSkills) {
        if (skillID < sheet.skills.size()) {
          selectedMajorSkills[skillID] = true;
        }
      }

      // Clear and populate minor skills
      memset(selectedMinorSkills, 0, sizeof(selectedMinorSkills));
      for (SkillID skillID : pclass.minorSkills) {
        if (skillID < sheet.skills.size()) {
          selectedMinorSkills[skillID] = true;
        }
      }

      // Clear and populate required skills
      memset(requiredSkillLevels, 0, sizeof(requiredSkillLevels));
      for (const auto &[skillID, level] : pclass.requiredSkills) {
        if (skillID < sheet.skills.size()) {
          requiredSkillLevels[skillID] = level;
        }
      }

      // Clear and populate perks
      perks.clear();
      for (const auto &perk : pclass.classPerks) {
        perks.push_back(perk);
      }
    }

    ImGui::OpenPopup("Edit Class");
    ctx.state.showEditClassPopup = false;
  }

  if (ImGui::BeginPopupModal("Edit Class", nullptr,
                             ImGuiWindowFlags_AlwaysAutoResize |
                                 ImGuiWindowFlags_NoMove)) {

    ImGui::BeginChild("ClassEditPopup", ImVec2(700, 500), false,
                      ImGuiWindowFlags_NoScrollbar);

    ImGui::Text("Class Name:");
    ImGui::InputText("##className", className, sizeof(className));

    ImGui::Text("Description:");
    ImGui::InputTextMultiline("##classDesc", classDesc, sizeof(classDesc),
                              ImVec2(650, 100), ImGuiInputTextFlags_None);

    ImGui::Separator();
    ImGui::Text("Favored Attributes (choose 0-5):");

    int favoredCount = 0;
    for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
      if (selectedFavoredAttrs[i])
        favoredCount++;
    }

    uint8_t baseBonus = (favoredCount > 0) ? 30 / favoredCount : 0;
    uint8_t remainder = (favoredCount > 0) ? 30 % favoredCount : 0;

    ImGui::BeginTable("AttributeSelection", 2,
                      ImGuiTableFlags_SizingStretchSame);
    for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
      ImGui::TableNextColumn();
      std::string attrName = attrNameFromID(static_cast<AttributeID>(i));

      bool shouldDisable = (favoredCount >= 5 && !selectedFavoredAttrs[i]);

      if (shouldDisable) {
        ImGui::BeginDisabled();
      }

      ImGui::Checkbox(attrName.c_str(), &selectedFavoredAttrs[i]);

      if (selectedFavoredAttrs[i]) {
        ImGui::SameLine();
        uint8_t bonus = baseBonus;

        int selectedIndex = 0;
        for (size_t j = 0; j < i; j++) {
          if (selectedFavoredAttrs[j])
            selectedIndex++;
        }
        if (selectedIndex == 0)
          bonus += remainder;

        ImGui::TextColored(ImVec4(0.4f, 0.8f, 0.4f, 1.0f), "+%d", bonus);
      }

      if (shouldDisable) {
        ImGui::EndDisabled();
      }
    }
    ImGui::EndTable();

    ImGui::Separator();
    ImGui::Text("Major Skills (choose 0-7):");

    int majorCount = 0;
    for (size_t i = 0; i < sheet.skills.size(); i++) {
      if (selectedMajorSkills[i])
        majorCount++;
    }

    ImGui::BeginChild("MajorSkillsList", ImVec2(650, 150), true);
    for (size_t i = 0; i < sheet.skills.size(); i++) {
      const auto &skill = sheet.skills[i];

      bool isMinor = selectedMinorSkills[i];
      bool atLimit = (majorCount >= 7 && !selectedMajorSkills[i]);
      bool shouldDisable = isMinor || atLimit;

      if (shouldDisable) {
        ImGui::BeginDisabled();
      }

      ImGui::Checkbox(skill.name.c_str(), &selectedMajorSkills[i]);

      if (shouldDisable) {
        ImGui::EndDisabled();
      }
    }
    ImGui::EndChild();

    ImGui::Separator();
    ImGui::Text("Minor Skills (choose 0-10):");

    int minorCount = 0;
    for (size_t i = 0; i < sheet.skills.size(); i++) {
      if (selectedMinorSkills[i])
        minorCount++;
    }

    ImGui::BeginChild("MinorSkillsList", ImVec2(650, 150), true);
    for (size_t i = 0; i < sheet.skills.size(); i++) {
      const auto &skill = sheet.skills[i];

      bool isMajor = selectedMajorSkills[i];
      bool atLimit = (minorCount >= 10 && !selectedMinorSkills[i]);
      bool shouldDisable = isMajor || atLimit;

      if (shouldDisable) {
        ImGui::BeginDisabled();
      }

      ImGui::Checkbox(skill.name.c_str(), &selectedMinorSkills[i]);

      if (shouldDisable) {
        ImGui::EndDisabled();
      }
    }
    ImGui::EndChild();

    ImGui::Separator();
    ImGui::Text("Required Skills (optional):");

    ImGui::BeginChild("RequiredSkillsList", ImVec2(650, 150), true);
    for (size_t i = 0; i < sheet.skills.size(); i++) {
      const auto &skill = sheet.skills[i];

      ImGui::PushID(i);
      ImGui::Text("%s", skill.name.c_str());
      ImGui::SameLine(250);
      ImGui::SetNextItemWidth(200);
      ImGui::SliderFloat("##req", &requiredSkillLevels[i], 0.0f, 100.0f,
                         "%.0f");
      ImGui::PopID();
    }
    ImGui::EndChild();

    ImGui::Separator();
    ImGui::Text("Class Perks (optional):");

    ImGui::BeginChild("PerksInput", ImVec2(650, 300), true);

    for (size_t i = 0; i < perks.size(); i++) {
      ImGui::PushID(i);

      ImGui::Text("Perk %zu:", i + 1);

      ImGui::Text("Name:");
      ImGui::SameLine(100);
      ImGui::SetNextItemWidth(300);
      char nameBuf[128];
      strncpy(nameBuf, perks[i].name.c_str(), sizeof(nameBuf) - 1);
      if (ImGui::InputText("##perkName", nameBuf, sizeof(nameBuf))) {
        perks[i].name = nameBuf;
      };

      ImGui::Text("Unlock Lvl:");
      ImGui::SameLine();
      int lvl = perks[i].lvlToUnlock;
      if (ImGui::InputInt("##perkLvl", &lvl)) {
        perks[i].lvlToUnlock = std::max(1, lvl);
      }

      ImGui::Text("Description:");
      char descBuf[512];
      strncpy(descBuf, perks[i].description.c_str(), sizeof(descBuf) - 1);
      if (ImGui::InputTextMultiline("##perkDesc", descBuf, sizeof(descBuf),
                                    ImVec2(600, 100))) {
        perks[i].description = descBuf;
      }

      if (ImGui::Button("Remove", ImVec2(100, 0))) {
        perks.erase(perks.begin() + i);
        ImGui::PopID();
        break; // Exit loop after erase
      }

      ImGui::Separator();
      ImGui::PopID();
    }

    ImGui::EndChild();

    if (ImGui::Button("Add Perk", ImVec2(150, 0))) {
      Perk newPerk;
      newPerk.ID = perks.size();
      newPerk.name = "New Perk";
      newPerk.description = "";
      newPerk.lvlToUnlock = (perks.size() + 1) * 5; // Default: 5, 10, 15...
      perks.push_back(newPerk);
    }

    ImGuiWindow *editWindow = ImGui::GetCurrentWindow();
    float editHeight = ImGui::GetCursorPosY();

    ImGui::EndChild();

    RenderCustomScrollbar(ctx.scrollbarTrack, ctx.scrollbarHandle, editWindow,
                          editHeight);

    ImGui::Separator();

    if (ImGui::Button("Save Changes", ImVec2(150, 0))) {
      if (strlen(className) == 0) {
        ImGui::OpenPopup("ValidationError");
      } else {
        // Find and update the class
        auto it = std::find_if(classRegistry.begin(), classRegistry.end(),
                               [&](const PlayerClass &c) {
                                 return c.ID == ctx.state.selectedClassID;
                               });

        if (it != classRegistry.end()) {
          PlayerClass &editClass = *it;

          // Update basic info
          editClass.name = std::string(className);
          editClass.description = std::string(classDesc);

          // Update favored attributes
          editClass.favoredAttributes.clear();
          for (size_t i = 0; i < 8; i++) {
            if (selectedFavoredAttrs[i]) {
              editClass.favoredAttributes.push_back(
                  static_cast<AttributeID>(i));
            }
          }

          // Update major skills
          editClass.majorSkills.clear();
          for (size_t i = 0; i < sheet.skills.size(); i++) {
            if (selectedMajorSkills[i]) {
              editClass.majorSkills.push_back(sheet.skills[i].ID);
            }
          }

          // Update minor skills
          editClass.minorSkills.clear();
          for (size_t i = 0; i < sheet.skills.size(); i++) {
            if (selectedMinorSkills[i]) {
              editClass.minorSkills.push_back(sheet.skills[i].ID);
            }
          }

          // Update required skills
          editClass.requiredSkills.clear();
          for (size_t i = 0; i < sheet.skills.size(); i++) {
            if (requiredSkillLevels[i] > 0.0f) {
              editClass.requiredSkills[sheet.skills[i].ID] =
                  requiredSkillLevels[i];
            }
          }

          // Update perks
          editClass.classPerks.clear();
          for (size_t i = 0; i < perks.size(); i++) {
            if (!perks[i].name.empty()) {
              perks[i].ID = i; // Update ID
              editClass.classPerks.push_back(perks[i]);
            }
          }

          // Reset form
          perks.clear();

          // If this is the active class, reassign it to update major/minor
          // skills
          if (sheet.activeClass && sheet.activeClass->ID == editClass.ID) {
            sheet.assignClass(editClass.ID);
            sheet.recalcAttr();
          }
        }

        ImGui::CloseCurrentPopup();
      }
    }

    ImGui::SameLine();
    if (ImGui::Button("Cancel", ImVec2(150, 0))) {
      ImGui::CloseCurrentPopup();
    }

    // Validation error popup
    if (ImGui::BeginPopup("ValidationError")) {
      ImGui::Text("Please fill in all required fields:");
      ImGui::BulletText("Class name");

      if (ImGui::Button("OK", ImVec2(120, 0))) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }

    ImGui::EndPopup();
  }
}

void RenderCreateClassPopup(CharSheet &sheet, GUIContext &ctx) {
  if (ctx.state.showCreateClassPopup) {
    ImVec2 winCenter = ImGui::GetMainViewport()->GetCenter();
    ImGui::SetNextWindowPos(winCenter, ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));

    ImGui::OpenPopup("Create Custom Class");
    ctx.state.showCreateClassPopup = false;
  }

  if (ImGui::BeginPopupModal("Create Custom Class", nullptr,
                             ImGuiWindowFlags_AlwaysAutoResize |
                                 ImGuiWindowFlags_NoMove)) {

    ImGui::BeginChild("ClassCreationPopup", ImVec2(700, 500), false,
                      ImGuiWindowFlags_NoScrollbar);

    static char className[128] = "";
    static char classDesc[1024] = "";
    static bool selectedFavoredAttrs[8] = {false};
    static bool selectedMajorSkills[64] = {false}; // Max skill count
    static bool selectedMinorSkills[64] = {false};

    ImGui::Text("Class Name:");
    ImGui::InputText("##className", className, sizeof(className));

    ImGui::Text("Description:");
    ImGui::InputTextMultiline("##classDesc", classDesc, sizeof(classDesc),
                              ImVec2(650, 100), ImGuiInputTextFlags_None);

    ImGui::Separator();
    ImGui::Text("Favored Attributes (choose 0-5):");

    int favoredCount = 0;
    for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
      if (selectedFavoredAttrs[i])
        favoredCount++;
    }
    // Calculate bonuses
    uint8_t baseBonus = (favoredCount > 0) ? 30 / favoredCount : 0;
    uint8_t remainder = (favoredCount > 0) ? 30 % favoredCount : 0;

    ImGui::BeginTable("AttributeSelection", 2,
                      ImGuiTableFlags_SizingStretchSame);
    for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
      ImGui::TableNextColumn();
      std::string attrName = attrNameFromID(static_cast<AttributeID>(i));

      bool shouldDisable = (favoredCount >= 5 && !selectedFavoredAttrs[i]);

      if (shouldDisable) {
        ImGui::BeginDisabled();
      }

      ImGui::Checkbox(attrName.c_str(), &selectedFavoredAttrs[i]);

      if (selectedFavoredAttrs[i]) {
        ImGui::SameLine();
        uint8_t bonus = baseBonus;

        // First attribute gets remainder
        int selectedIndex = 0;
        for (size_t j = 0; j < i; j++) {
          if (selectedFavoredAttrs[j])
            selectedIndex++;
        }
        if (selectedIndex == 0)
          bonus += remainder;

        ImGui::TextColored(ImVec4(0.4f, 0.8f, 0.4f, 1.0f), "+%d", bonus);
      }

      if (shouldDisable) {
        ImGui::EndDisabled();
      }

      if ((i + 1) % 2 == 0)
        ImGui::SameLine(); // Two columns
    }

    ImGui::EndTable();

    ImGui::NewLine();

    ImGui::Separator();
    ImGui::Text("Major Skills (choose 0-5):");

    int majorCount = 0;
    for (size_t i = 0; i < sheet.skills.size(); i++) {
      if (selectedMajorSkills[i])
        majorCount++;
    }

    ImGui::BeginChild("MajorSkillsList", ImVec2(650, 300), true);
    for (size_t i = 0; i < sheet.skills.size(); i++) {
      const auto &skill = sheet.skills[i];

      bool isMinor = selectedMinorSkills[i];
      bool atLimit = (majorCount >= 7 && !selectedMajorSkills[i]);
      bool shouldDisable = isMinor || atLimit;

      if (shouldDisable) {
        ImGui::BeginDisabled();
      }

      ImGui::Checkbox(skill.name.c_str(), &selectedMajorSkills[i]);

      if (shouldDisable) {
        ImGui::EndDisabled();
      }
    }
    ImGui::EndChild();

    ImGui::Separator();
    ImGui::Text("Minor Skills (choose 0-10):");

    int minorCount = 0;
    for (size_t i = 0; i < sheet.skills.size(); i++) {
      if (selectedMinorSkills[i])
        minorCount++;
    }

    ImGui::BeginChild("MinorSkillsList", ImVec2(650, 300), true);
    for (size_t i = 0; i < sheet.skills.size(); i++) {
      const auto &skill = sheet.skills[i];

      bool isMajor = selectedMajorSkills[i];
      bool atLimit = (minorCount >= 10 && !selectedMinorSkills[i]);
      bool shouldDisable = isMajor || atLimit;

      if (shouldDisable) {
        ImGui::BeginDisabled();
      }

      ImGui::Checkbox(skill.name.c_str(), &selectedMinorSkills[i]);

      if (shouldDisable) {
        ImGui::EndDisabled();
      }
    }
    ImGui::EndChild();

    ImGui::Separator();
    ImGui::Text("Required Skills (optional - set minimum skill levels):");

    static float requiredSkillLevels[64] = {0}; // One per skill

    ImGui::BeginChild("RequiredSkillsList", ImVec2(650, 300), true);
    for (size_t i = 0; i < sheet.skills.size(); i++) {
      const auto &skill = sheet.skills[i];

      ImGui::PushID(i);
      ImGui::Text("%s", skill.name.c_str());
      ImGui::SameLine(250);
      ImGui::SetNextItemWidth(200);
      ImGui::SliderFloat("##req", &requiredSkillLevels[i], 0.0f, 100.0f,
                         "%.0f");
      ImGui::PopID();
    }
    ImGui::EndChild();

    ImGui::Separator();
    ImGui::Text("Class Perks (optional):");

    static std::vector<Perk> perks;

    ImGui::BeginChild("PerksInput", ImVec2(650, 300), true);

    for (size_t i = 0; i < perks.size(); i++) {
      ImGui::PushID(i);

      ImGui::Text("Perk %zu:", i + 1);

      ImGui::Text("Name:");
      ImGui::SameLine(100);
      ImGui::SetNextItemWidth(300);
      char nameBuf[128];
      strncpy(nameBuf, perks[i].name.c_str(), sizeof(nameBuf) - 1);
      if (ImGui::InputText("##perkName", nameBuf, sizeof(nameBuf))) {
        perks[i].name = nameBuf;
      };

      ImGui::Text("Unlock Lvl:");
      ImGui::SameLine();
      int lvl = perks[i].lvlToUnlock;
      if (ImGui::InputInt("##perkLvl", &lvl)) {
        perks[i].lvlToUnlock = std::max(1, lvl);
      }

      ImGui::Text("Description:");
      char descBuf[512];
      strncpy(descBuf, perks[i].description.c_str(), sizeof(descBuf) - 1);
      if (ImGui::InputTextMultiline("##perkDesc", descBuf, sizeof(descBuf),
                                    ImVec2(600, 100))) {
        perks[i].description = descBuf;
      }
      if (ImGui::Button("Remove", ImVec2(100, 0))) {
        perks.erase(perks.begin() + i);
        ImGui::PopID();
        break; // Exit loop after erase
      }

      ImGui::Separator();
      ImGui::PopID();
    }

    ImGui::EndChild();
    if (ImGui::Button("Add Perk", ImVec2(150, 0))) {
      Perk newPerk;
      newPerk.ID = perks.size();
      newPerk.name = "New Perk";
      newPerk.description = "";
      newPerk.lvlToUnlock = (perks.size() + 1) * 5; // Default: 5, 10, 15...
      perks.push_back(newPerk);
    }

    ImGuiWindow *creationWindow = ImGui::GetCurrentWindow();
    float creationHeight = ImGui::GetCursorPosY();

    ImGui::EndChild();
    RenderCustomScrollbar(ctx.scrollbarTrack, ctx.scrollbarHandle,
                          creationWindow, creationHeight);

    ImGui::Separator();

    if (ImGui::Button("Create Class", ImVec2(150, 0))) {
      // Validate
      if (strlen(className) == 0) {
        ImGui::OpenPopup("ValidationError");
      } else {
        // Create class
        PlayerClass newClass;
        newClass.ID = classRegistry.size();
        newClass.name = std::string(className);
        newClass.description = std::string(classDesc);
        newClass.isCustom = true;

        // Add favored attributes
        for (size_t i = 0; i < 8; i++) {
          if (selectedFavoredAttrs[i]) {
            newClass.favoredAttributes.push_back(static_cast<AttributeID>(i));
          }
        }

        // Add major skills
        for (size_t i = 0; i < sheet.skills.size(); i++) {
          if (selectedMajorSkills[i]) {
            newClass.majorSkills.push_back(sheet.skills[i].ID);
          }
        }

        // Add minor skills
        for (size_t i = 0; i < sheet.skills.size(); i++) {
          if (selectedMinorSkills[i]) {
            newClass.minorSkills.push_back(sheet.skills[i].ID);
          }
        }

        // Add required skills
        for (size_t i = 0; i < sheet.skills.size(); i++) {
          if (requiredSkillLevels[i] > 0.0f) {
            newClass.requiredSkills[sheet.skills[i].ID] =
                requiredSkillLevels[i];
          }
        }

        // Add perks
        for (int i = 0; i < perks.size(); i++) {
          if (!perks[i].name.empty()) {
            Perk perk;
            perk.ID = i;
            perk.name = std::string(perks[i].name);
            perk.description = std::string(perks[i].description);
            perk.lvlToUnlock =
                std::max<int>(1, perks[i].lvlToUnlock); // Min level 1
            newClass.classPerks.push_back(perk);
          }
        }
        perks.clear();

        classRegistry.push_back(newClass);

        // Reset form
        memset(className, 0, sizeof(className));
        memset(classDesc, 0, sizeof(classDesc));
        memset(selectedFavoredAttrs, 0, sizeof(selectedFavoredAttrs));
        memset(selectedMajorSkills, 0, sizeof(selectedMajorSkills));
        memset(selectedMinorSkills, 0, sizeof(selectedMinorSkills));
        memset(requiredSkillLevels, 0, sizeof(requiredSkillLevels));

        ImGui::CloseCurrentPopup();
      }
    }

    ImGui::SameLine();
    if (ImGui::Button("Cancel", ImVec2(150, 0))) {
      ImGui::CloseCurrentPopup();
    }

    // Validation error popup
    if (ImGui::BeginPopup("ValidationError")) {
      ImGui::Text("Please fill in all required fields:");
      ImGui::BulletText("Class name");

      if (ImGui::Button("OK", ImVec2(120, 0))) {
        ImGui::CloseCurrentPopup();
      }
      ImGui::EndPopup();
    }

    ImGui::EndPopup();
  }
}

void RenderClassPage(CharSheet &sheet, GUIContext &ctx) {
  auto &state = ctx.state;

  ImGui::BeginTable("ClassLayout", 2, ImGuiTableFlags_BordersInnerV);
  ImGui::TableSetupColumn("Left", ImGuiTableColumnFlags_WidthFixed, 320.0f);
  ImGui::TableSetupColumn("Right", ImGuiTableColumnFlags_WidthStretch);

  ImGui::TableNextRow();

  ImGui::TableNextColumn();

  ImGui::BeginChild("Classes", ImVec2(300, 0), false,
                    ImGuiWindowFlags_NoScrollbar);
  ImGui::Text("Classes:");
  ImGui::Separator();

  for (const auto &pclass : classRegistry) {
    ImGui::PushID(pclass.ID);
    bool isActive = (sheet.activeClass && sheet.activeClass->ID == pclass.ID);
    bool isSelected = (state.selectedClassID == pclass.ID);

    if (isActive) {
      ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.55f, 0.75f, 0.6f, 1.0f));
    } else if (isSelected) {
      ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.75f, 0.70f, 0.58f, 1.0f));
    }

    if (ImGui::Button(pclass.name.c_str(), ImVec2(-1, 0))) {
      state.selectedClassID = pclass.ID;
    }

    if (isActive || isSelected) {
      ImGui::PopStyleColor();
    }

    ImGui::PopID();
  }
  float classListHeight = ImGui::GetCursorPosY();
  ImGuiWindow *classListWindow = ImGui::GetCurrentWindow();

  ImGui::Separator();
  if (ImGui::Button("Create Custom Class", ImVec2(-1, 0))) {
    ctx.state.showCreateClassPopup = true;
  }

  ImGui::EndChild(); // class rows

  // Right column with class details

  ImGui::TableNextColumn();
  ImGui::BeginChild("ClassDescription", ImVec2(0, 0), false,
                    ImGuiWindowFlags_NoScrollbar);

  if (state.selectedClassID >= 0) {
    auto it = std::find_if(
        classRegistry.begin(), classRegistry.end(),
        [&](const PlayerClass &c) { return c.ID == state.selectedClassID; });

    if (it != classRegistry.end()) {
      const auto &pclass = *it;

      ImGui::Text("%s", pclass.name.c_str());
      ImGui::SameLine();
      if (ImGui::Button("Edit", ImVec2(80, 0))) {
        ctx.state.showEditClassPopup = true;
        // selectedClassID is already set
      }

      if (pclass.isCustom) {
        ImGui::SameLine();
        if (ImGui::Button("Remove Class")) {
          ImGui::OpenPopup("ConfirmRemoveClass");
        }
        if (ImGui::BeginPopupModal("ConfirmRemoveClass", nullptr,
                                   ImGuiWindowFlags_AlwaysAutoResize)) {
          ImGui::Text("Remove \"%s\"?", pclass.name.c_str());
          ImGui::Text("This cannot be undone.");
          ImGui::Separator();
          if (ImGui::Button("Remove", ImVec2(120, 0))) {
            sheet.removeCustomClass(state.selectedClassID);
            state.selectedClassID = -1;
            ImGui::CloseCurrentPopup();
          }
          ImGui::SameLine();
          if (ImGui::Button("Cancel", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
          }
          ImGui::EndPopup();
        }
      }

      ImGui::SameLine();
      float buttonWidth = 120.0f;
      float availWidth = ImGui::GetContentRegionAvail().x;
      ImGui::SetCursorPosX(ImGui::GetCursorPosX() + availWidth - buttonWidth -
                           20.0f);

      bool isCurrentClass =
          (sheet.activeClass && sheet.activeClass->ID == pclass.ID);

      if (isCurrentClass) {
        ImGui::BeginDisabled();
        ImGui::Button("Current", ImVec2(buttonWidth, 0));
        ImGui::EndDisabled();
      } else if (ImGui::Button("Pick Class", ImVec2(buttonWidth, 0))) {
        if (sheet.meetsClassRequirements(pclass.ID)) {
          sheet.savedClassID = sheet.activeClass->ID;
          sheet.assignClass(pclass.ID);
          ImGui::OpenPopup("ClassChanged");
        } else {
          ImGui::OpenPopup("RequirementsNotMet");
        }
      }

      ImGui::Separator();
      // Description
      ImGui::Indent(20.0f);
      float wrapWidth =
          ImGui::GetContentRegionAvail().x - 20.0f; // Leave 20px on right
      ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + wrapWidth);
      ImGui::TextWrapped("%s", pclass.description.c_str());
      ImGui::PopTextWrapPos();
      ImGui::Unindent(20.0f);

      ImGui::Separator();
      ImGui::Text("Favored Attributes:");
      for (AttributeID attrID : pclass.favoredAttributes) {
        ImGui::Text("  %s", attrNameFromID(attrID).c_str());
      }

      ImGui::Separator();
      ImGui::Text("Major Skills:");
      for (SkillID skillID : pclass.majorSkills) {
        ImGui::Text("  %s", sheet.skills[skillID].name.c_str());
      }

      ImGui::Separator();
      ImGui::Text("Minor Skills:");
      for (SkillID skillID : pclass.minorSkills) {
        ImGui::Text("  %s", sheet.skills[skillID].name.c_str());
      }

      ImGui::Separator();
      ImGui::Text("Perks:");
      ImVec4 perkTxtColor;
      for (Perk perk : pclass.classPerks) {
        perkTxtColor = (sheet.getCurrentClassLevel() >= perk.lvlToUnlock)
                           ? ImVec4(0.25f, 0.15f, 0.10f, 1.0f)
                           : ImVec4(0.35f, 0.35f, 0.30f, 0.6f);
        ImGui::TextColored(perkTxtColor, "Lvl %d: %s", perk.lvlToUnlock,
                           perk.name.c_str());

        ImGui::Indent(20.0f);

        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + wrapWidth);
        ImGui::PushStyleColor(ImGuiCol_Text, perkTxtColor);
        ImGui::TextWrapped("%s", perk.description.c_str());
        ImGui::PopStyleColor();

        ImGui::PopTextWrapPos();
        ImGui::Unindent(20.0f);
      }

      // Popups
      if (ImGui::BeginPopup("ClassChanged")) {
        ImGui::Text("Class changed successfully!");
        if (ImGui::Button("OK", ImVec2(120, 0))) {
          ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
      }

      if (ImGui::BeginPopup("RequirementsNotMet")) {
        ImGui::Text("You don't meet the requirements ");
        ImGui::Text("for this class!");
        ImGui::Separator();

        // Show requirements
        for (const auto &[skillID, requiredLevel] : pclass.requiredSkills) {
          float currentLevel = sheet.skills[skillID].currentLvl;
          ImVec4 color = (currentLevel >= requiredLevel)
                             ? ImVec4(0.4f, 0.8f, 0.4f, 1.0f)
                             : ImVec4(0.8f, 0.4f, 0.4f, 1.0f);
          ImGui::TextColored(color, "  %s: %.0f / %.0f",
                             sheet.skills[skillID].name.c_str(), currentLevel,
                             requiredLevel);
        }

        if (ImGui::Button("OK", ImVec2(120, 0))) {
          ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
      }
    }
  } else {
    ImGui::TextWrapped("Select a class to view details");
  }

  float classDescrHeight = ImGui::GetCursorPosY();
  ImGuiWindow *classDescrWindow = ImGui::GetCurrentWindow();

  ImGui::EndChild(); // ClassDescription

  RenderCustomScrollbar(ctx.scrollbarTrack, ctx.scrollbarHandle,
                        classListWindow, classListHeight);
  RenderCustomScrollbar(ctx.scrollbarTrack, ctx.scrollbarHandle,
                        classDescrWindow, classDescrHeight);

  RenderCreateClassPopup(sheet, ctx);
  RenderEditClassPopup(sheet, ctx);
  ImGui::EndTable();
}

void RenderSystemPage(CharSheet &sheet, GUIContext &ctx) {
  auto &state = ctx.state;

  ImGui::Text("System");
  ImGui::Separator();
  // Save/Revert buttons
  if (ImGui::Button("Save Character", ImVec2(200, 40))) {
    sheet.save(ctx.cfg.charSheetPath);
    ImGui::OpenPopup("SaveConfirm");
  }

  if (ImGui::BeginPopup("SaveConfirm")) {
    ImGui::Text("Character saved successfully!");
    if (ImGui::Button("OK", ImVec2(120, 0))) {
      ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
  }

  ImGui::SameLine();

  if (ImGui::Button("Revert Changes", ImVec2(200, 40))) {
    ImGui::OpenPopup("Revert Confirm");
  }

  if (ImGui::BeginPopupModal("Revert Confirm", nullptr,
                             ImGuiWindowFlags_AlwaysAutoResize)) {
    ImGui::Text("Discard all unsaved changes?");
    ImGui::Separator();

    if (ImGui::Button("Yes, Revert", ImVec2(140, 0))) {
      sheet = CharSheet::load(ctx.cfg.charSheetPath);
      sheet.populateClassRegistry(ctx.cfg.classesPath);
      if (sheet.savedClassID != 0xFFFF) {
        sheet.assignClass(sheet.savedClassID);
      }
      ImGui::CloseCurrentPopup();
    }

    ImGui::SameLine();
    if (ImGui::Button("Cancel", ImVec2(120, 0))) {
      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }

  ImGui::Separator();
  ImGui::Text("File Paths:");

  // Editable paths
  static char charsheetBuf[512];
  static char classesBuf[512];
  static char skillsBuf[512];
  static bool initialized = false;

  if (!initialized) {
    strncpy(charsheetBuf, ctx.cfg.charSheetPath.c_str(),
            sizeof(charsheetBuf) - 1);
    strncpy(classesBuf, ctx.cfg.classesPath.c_str(), sizeof(classesBuf) - 1);
    strncpy(skillsBuf, ctx.cfg.skillsPath.c_str(), sizeof(skillsBuf) - 1);
    initialized = true;
  }

  ImGui::Text("Character File:");
  if (ImGui::InputText("##charsheet", charsheetBuf, sizeof(charsheetBuf))) {
    ctx.cfg.charSheetPath = charsheetBuf;
  }

  ImGui::Text("Classes File:");
  if (ImGui::InputText("##classes", classesBuf, sizeof(classesBuf))) {
    ctx.cfg.classesPath = classesBuf;
  }

  ImGui::Text("Skills File:");
  if (ImGui::InputText("##skills", skillsBuf, sizeof(skillsBuf))) {
    ctx.cfg.skillsPath = skillsBuf;
  }

  ImGui::Separator();

  // Load from new paths
  if (ImGui::Button("Load Character", ImVec2(210, 40))) {
    try {
      sheet = CharSheet::load(ctx.cfg.charSheetPath);
      sheet.populateClassRegistry(ctx.cfg.classesPath);
      if (sheet.savedClassID != 0xFFFF) {
        sheet.assignClass(sheet.savedClassID);
      }
      ImGui::OpenPopup("LoadSuccess");
    } catch (...) {
      ImGui::OpenPopup("LoadError");
    }
  }

  if (ImGui::BeginPopup("LoadSuccess")) {
    ImGui::Text("Loaded successfully!");
    if (ImGui::Button("OK", ImVec2(120, 0))) {
      ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
  }

  if (ImGui::BeginPopup("LoadError")) {
    ImGui::Text("Failed to load!");
    if (ImGui::Button("OK", ImVec2(120, 0))) {
      ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
  }

  ImGui::SameLine();
  if (ImGui::Button("Save paths to config", ImVec2(250, 40))) {
    try {
      ctx.cfg.charSheetPath = std::string(charsheetBuf);
      ctx.cfg.classesPath = std::string(classesBuf);
      ctx.cfg.skillsPath = std::string(skillsBuf);
    } catch (...) {
    }

    saveConfig(ctx.cfg, ctx.exeDir);
    ImGui::OpenPopup("ConfigSaved");
  }

  if (ImGui::BeginPopup("ConfigSaved")) {
    ImGui::Text("Config saved successfully to %s!", ctx.exeDir.c_str());
    if (ImGui::Button("OK", ImVec2(120, 0))) {
      ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
  }

  if (ImGui::Button("Reload Skills from File", ImVec2(250, 40))) {
    try {
      // Load fresh skill definitions from skills.json
      std::vector<Skill> newSkills = loadSkillDefinitions(ctx.cfg.skillsPath);

      // Merge: Update definitions but keep current XP/levels
      for (auto &currentSkill : sheet.skills) {
        auto it = std::find_if(
            newSkills.begin(), newSkills.end(),
            [&](const Skill &s) { return s.ID == currentSkill.ID; });
        if (it != newSkills.end()) {
          // Keep player progress
          uint32_t savedXP = currentSkill.XP;
          float savedLevel = currentSkill.currentLvl;
          bool savedMajor = currentSkill.isMajor;
          bool savedMinor = currentSkill.isMinor;
          auto savedLastActivity = currentSkill.lastActivity;
          auto savedFirstActivity = currentSkill.firstActivity;

          currentSkill = *it; // Update definition

          // Restore progress
          currentSkill.XP = savedXP;
          currentSkill.currentLvl = savedLevel;
          currentSkill.isMajor = savedMajor;
          currentSkill.isMinor = savedMinor;
          currentSkill.lastActivity = savedLastActivity;
          currentSkill.firstActivity = savedFirstActivity;
        }
      }

      sheet.recalcAttr();
      ImGui::OpenPopup("LoadSuccess");
    } catch (...) {
      ImGui::OpenPopup("LoadError");
    }
  }

  ImGui::SameLine();

  if (ImGui::Button("Reload Classes from File", ImVec2(270, 40))) {
    try {
      // Save old class ID BEFORE clearing registry
      uint16_t oldClassID = 0xFFFF; // Default to invalid
      if (sheet.activeClass) {
        oldClassID = sheet.activeClass->ID;
      }

      // Clear and reload class registry
      classRegistry.clear();
      sheet.activeClass = nullptr; // Important! Clear the dangling pointer
      sheet.populateClassRegistry(ctx.cfg.classesPath);

      // Re-assign current class if it still exists
      if (oldClassID != 0xFFFF) {
        // Check if class still exists
        auto it = std::find_if(
            classRegistry.begin(), classRegistry.end(),
            [oldClassID](const PlayerClass &c) { return c.ID == oldClassID; });

        if (it != classRegistry.end()) {
          sheet.assignClass(oldClassID);
        } else {
          sheet.assignClass(0); // Fallback to Commoner
        }
      }

      ImGui::OpenPopup("LoadSuccess");
    } catch (...) {
      ImGui::OpenPopup("LoadError");
    }
  }

  ImGui::Separator();
  ImGui::Text("Save Skill & Class Definitions:");

  if (ImGui::Button("Save Skillset to path", ImVec2(250, 0))) {
    // Use the existing save function which now saves skill definitions
    saveSkillDefinitions(sheet.skills, ctx.cfg.skillsPath);
    ImGui::OpenPopup("SkillsetSaved");
  }

  ImGui::SameLine();

  if (ImGui::Button("Save Classes to path", ImVec2(250, 0))) {
    saveClassRegistry(ctx.cfg.classesPath, sheet);
    ImGui::OpenPopup("ClassesSaved");
  }

  if (ImGui::BeginPopup("SkillsetSaved")) {
    ImGui::Text("Skillset saved successfully!");
    if (ImGui::Button("OK", ImVec2(120, 0))) {
      ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
  }

  if (ImGui::BeginPopup("ClassesSaved")) {
    ImGui::Text("Classes saved successfully!");
    if (ImGui::Button("OK", ImVec2(120, 0))) {
      ImGui::CloseCurrentPopup();
    }
    ImGui::EndPopup();
  }

  ImGui::Separator();
  ImGui::Text("Character Settings:");

  static char nameBuf[128];
  static bool nameInitialized = false;

  if (!nameInitialized) {
    strncpy(nameBuf, sheet.playerName.c_str(), sizeof(nameBuf) - 1);
    nameInitialized = true;
  }

  if (ImGui::Button("Change Character Name", ImVec2(270, 40))) {
    ImGui::OpenPopup("ChangeNamePopup");
  }

  if (ImGui::BeginPopupModal("ChangeNamePopup", nullptr,
                             ImGuiWindowFlags_AlwaysAutoResize)) {
    ImGui::Text("Enter new character name:");
    ImGui::Separator();

    ImGui::InputText("##newname", nameBuf, sizeof(nameBuf));

    ImGui::Separator();

    if (ImGui::Button("Save Name", ImVec2(130, 0))) {
      sheet.playerName = std::string(nameBuf);
      sheet.save(ctx.cfg.charSheetPath); // Auto-save
      ImGui::CloseCurrentPopup();
      ImGui::OpenPopup("NameChanged");
    }

    ImGui::SameLine();
    if (ImGui::Button("Cancel", ImVec2(120, 0))) {
      // Restore original name in buffer
      strncpy(nameBuf, sheet.playerName.c_str(), sizeof(nameBuf) - 1);
      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }

  ImGui::SameLine();

  if (ImGui::Button("Character Quizzes", ImVec2(200, 0))) {
    ctx.state.charCreation.isFirstTimeSetup = false;
    ctx.state.showCharacterCreationPopup = true;
  }
}

void RenderNameInput(CharSheet &sheet, GUIContext &ctx) {
  static char nameBuf[128] = "";

  if (strlen(nameBuf) == 0 && !ctx.state.charCreation.characterName.empty()) {
    strncpy(nameBuf, ctx.state.charCreation.characterName.c_str(),
            sizeof(nameBuf) - 1);
  }

  ImGui::BeginChild("NameInput", ImVec2(470, 80), false);

  ImGui::Text("Character Name:");
  ImGui::SetNextItemWidth(-1);
  ImGui::InputText("##charName", nameBuf, sizeof(nameBuf));
  ImGui::EndChild();

  ImGui::Separator();
  if (ImGui::Button("Continue", ImVec2(150, 0))) {
    if (strlen(nameBuf) > 0) {
      sheet.playerName = std::string(nameBuf);

      // Move to class selection
      ctx.state.charCreation.currentQuizIndex = 0;
    }
  }
}

void RenderQuizFlow(CharSheet &sheet, GUIContext &ctx) {
  // Initialize quizzes if needed
  static std::vector<Quiz> quizzes;

  static int currentQuizIdx = -1;
  static int currentQuestionIdx = -1;
  static bool justCompleted = false;

  if (quizzes.empty()) {
    quizzes = initializeQuizzes();
    for (auto &q : quizzes) {
      if (sheet.completedQuizzes.count(q.name))
        q.completed = true;
    }
    currentQuizIdx = -1;
  }

  // --- Completion check ---
  if (justCompleted) {
    bool allComplete = std::all_of(quizzes.begin(), quizzes.end(),
                                   [](const Quiz &q) { return q.completed; });
    if (allComplete) {
      applyQuizResults(sheet, quizzes);
      sheet.recalcAttr();
      sheet.save(ctx.cfg.charSheetPath);
      ctx.state.showCharacterCreationPopup = false;
      ctx.state.charCreation.inProgress = false;
      quizzes.clear(); // Reset for next time
      ImGui::CloseCurrentPopup();
      return;
    }
  }

  // Quiz list view

  if (currentQuizIdx == -1) {

    bool anyPending = std::any_of(quizzes.begin(), quizzes.end(),
                                  [](const Quiz &q) { return !q.completed; });
    if (!anyPending) {
      ImGui::OpenPopup("AllQuizzesDone");
    }

    if (ImGui::BeginPopup("AllQuizzesDone")) {
      ImGui::Text("All assessments have already been completed.");
      if (ImGui::Button("OK", ImVec2(120, 0))) {
        ctx.state.showCharacterCreationPopup = false;
        ctx.state.charCreation.inProgress = false;
        quizzes.clear();
        currentQuizIdx = -1;
        ImGui::CloseCurrentPopup(); // close AllQuizzesDone
        ImGui::CloseCurrentPopup(); // close Character Creation modal
      }
      ImGui::EndPopup();
    }

    ImGui::Text("Available assessments:");
    ImGui::Separator();
    ImGui::Spacing();
    for (int i = 0; i < (int)quizzes.size(); ++i) {
      const Quiz &q = quizzes[i];

      ImGui::PushID(i);

      if (q.completed) {
        ImGui::TextDisabled("[Done] %s", q.name.c_str());
      } else {
        ImGui::TextUnformatted(q.name.c_str());
        ImGui::TextWrapped("%s", q.description.c_str());
        ImGui::Spacing();

        if (ImGui::Button("Begin")) {
          currentQuizIdx = i;
          currentQuestionIdx = 0;
        }
      }

      ImGui::Spacing();
      ImGui::Separator();
      ImGui::Spacing();

      ImGui::PopID();
    }

    return;
  }
  // --- Active quiz: question rendering ---
  Quiz &quiz = quizzes[currentQuizIdx];

  // Build visible question list (filter following-questions by prior
  // selections)
  std::vector<int> visibleIndices;
  for (int i = 0; i < (int)quiz.questions.size(); ++i) {
    const QuizQuestion &qq = quiz.questions[i];

    if (!qq.isFollowing) {
      visibleIndices.push_back(i);
    } else if (currentQuestionIdx > 0) {
      // Check if any selected answer in the previous visible question
      // matches this question's criteriaToShow
      int prevIdx = visibleIndices.empty() ? -1 : visibleIndices.back();
      if (prevIdx >= 0) {
        const QuizQuestion &prev = quiz.questions[prevIdx];
        bool unlocked = false;
        for (uint8_t sel : prev.selectedAnswers) {
          if (sel < prev.options.size()) {
            for (const auto &criterion : qq.criteriaToShow) {
              if (prev.options[sel] == criterion) {
                unlocked = true;
                break;
              }
            }
          }
          if (unlocked)
            break;
        }
        if (unlocked)
          visibleIndices.push_back(i);
      }
    }
  }

  if (currentQuestionIdx >= (int)visibleIndices.size()) {
    // Quiz done
    quiz.completed = true;
    sheet.completedQuizzes.insert(quiz.name);
    justCompleted = true;
    currentQuizIdx = -1;
    currentQuestionIdx = 0;
    return;
  }

  int realIdx = visibleIndices[currentQuestionIdx];
  QuizQuestion &qq = quiz.questions[realIdx];

  // Progress indicator
  ImGui::Text("Question %d / %d", currentQuestionIdx + 1,
              (int)visibleIndices.size());
  ImGui::TextUnformatted(quiz.name.c_str());
  ImGui::Separator();
  ImGui::Spacing();

  ImGui::BeginChild("QuestionScroll", ImVec2(0, -60.0f), false);
  ImGui::TextWrapped("%s", qq.question.c_str());
  ImGui::Spacing();

  ImGui::BeginChild("Answers", ImVec2(0, 0), false,
                    ImGuiWindowFlags_NoScrollbar);

  for (int i = 0; i < (int)qq.options.size(); ++i) {
    bool selected =
        std::find(qq.selectedAnswers.begin(), qq.selectedAnswers.end(),
                  (uint8_t)i) != qq.selectedAnswers.end();

    std::string checkID = "##opt" + std::to_string(i);
    if (ImGui::Checkbox(checkID.c_str(), &selected)) {
      if (selected) {
        if ((int)qq.selectedAnswers.size() < qq.maxSelectableAnswers)
          qq.selectedAnswers.push_back((uint8_t)i);
      } else {
        qq.selectedAnswers.erase(std::remove(qq.selectedAnswers.begin(),
                                             qq.selectedAnswers.end(),
                                             (uint8_t)i),
                                 qq.selectedAnswers.end());
      }
    }
    ImGui::SameLine();
    float scrollbarWidth = 20.0f;
    ImGui::PushTextWrapPos(ImGui::GetCursorPosX() +
                           ImGui::GetContentRegionAvail().x - scrollbarWidth);
    ImGui::TextWrapped("%s", qq.options[i].c_str());
    ImGui::Spacing();
  }
  ImGuiWindow *answersWindow = ImGui::GetCurrentWindow();
  float answersHeight = ImGui::GetCursorPosY();
  ImGui::EndChild();

  RenderCustomScrollbar(ctx.scrollbarTrack, ctx.scrollbarHandle, answersWindow,
                        answersHeight);

  ImGui::EndChild();
  ImGui::Spacing();

  bool canProceed = !qq.selectedAnswers.empty();

  if (!canProceed)
    ImGui::BeginDisabled();

  if (ImGui::Button("Next")) {
    ++currentQuestionIdx;
  }

  if (!canProceed)
    ImGui::EndDisabled();

  // Back button — return to list if on first question
  ImGui::SameLine();
  if (ImGui::Button("Back")) {
    if (currentQuestionIdx > 0) {
      qq.selectedAnswers.clear();
      --currentQuestionIdx;
    } else {
      qq.selectedAnswers.clear();
      currentQuizIdx = -1;
      currentQuestionIdx = 0;
    }
  }
}

void RenderCharacterCreationPopup(CharSheet &sheet, GUIContext &ctx) {
  if (!ctx.state.showCharacterCreationPopup)
    return;

  bool inQuiz = (sheet.playerName != "New Character");
  ImVec2 windowSize = inQuiz ? ImVec2(700, 700) : ImVec2(500, 250);

  ImVec2 center = ImGui::GetMainViewport()->GetCenter();
  ImGui::SetNextWindowPos(center, ImGuiCond_Always, ImVec2(0.5f, 0.5f));
  ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);

  ImGui::OpenPopup("Character Creation");

  if (ImGui::BeginPopupModal("Character Creation", nullptr,
                             ImGuiWindowFlags_NoMove |
                                 ImGuiWindowFlags_NoResize)) {

    if (sheet.playerName == "New Character") {
      RenderNameInput(sheet, ctx);
    } else {
      RenderQuizFlow(sheet, ctx);
    }
    // Cancel button pinned at bottom
    ImGui::SameLine();
    if (ImGui::Button("Cancel", ImVec2(120, 0))) {
      ctx.state.showCharacterCreationPopup = false;
      ctx.state.charCreation.inProgress = false;
      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }
}

void RenderCharSheet(CharSheet &sheet, GUIContext &ctx) {
  ImGuiIO &io = ImGui::GetIO();
  RenderBackground(ctx.background, io.DisplaySize.x, io.DisplaySize.y);

  // Decay notification popup (modal, blocks interaction)
  if (ctx.state.showDecayPopup) {
    ImGui::OpenPopup("Skill Decay Notification");
    ctx.state.showDecayPopup = false; // Only open once
  }

  if (ImGui::BeginPopupModal("Skill Decay Notification", nullptr,
                             ImGuiWindowFlags_AlwaysAutoResize)) {
    ImGui::Text("Skills have decayed due to inactivity:");
    ImGui::Separator();

    ImGui::BeginChild("DecayList", ImVec2(400, 400), true);
    for (const auto &decayInfo : ctx.state.decayedSkills) {
      ImGui::BulletText("%s", decayInfo.skillName.c_str());
      ImGui::SameLine();
      ImGui::TextColored(ImVec4(0.8f, 0.3f, 0.3f, 1.0f), "  -%.2f ",
                         decayInfo.levelsLost);
    }
    ImGui::EndChild();

    ImGui::Separator();
    ImGui::TextWrapped("Practice these skills to regain lost levels!");

    float windowWidth = ImGui::GetContentRegionAvail().x;
    float buttonWidth = 120.0f;
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() +
                         (windowWidth - buttonWidth) * 0.5f);

    if (ImGui::Button("OK", ImVec2(buttonWidth, 0))) {
      ctx.state.decayedSkills.clear();
      ImGui::CloseCurrentPopup();
    }

    ImGui::EndPopup();
  }

  ImGui::SetNextWindowPos(ImVec2(0, 0));
  ImGui::SetNextWindowSize(io.DisplaySize);

  ImGui::Begin("Skillmenu", nullptr,
               ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                   ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse |
                   ImGuiWindowFlags_NoScrollbar);

  float leftPadding = 60.0f;
  float topPadding = 40.0f;
  float rightPadding = 80.0f;
  float bottomPadding = 20.0f;

  ImVec2 contentPos(leftPadding, topPadding);
  ImVec2 contentSize(io.DisplaySize.x - leftPadding - rightPadding,
                     io.DisplaySize.y - topPadding - bottomPadding);

  ImGui::SetCursorPos(contentPos);
  ImGui::BeginChild("PaddedContent", contentSize, false,
                    ImGuiWindowFlags_NoBackground |
                        ImGuiWindowFlags_NoScrollbar);

  // header
  ImGui::Text("%s", sheet.playerName.c_str());
  if (sheet.activeClass) {
    ImGui::SameLine();
    ImGui::Text("the %s | Level: %d", sheet.activeClass->name.c_str(),
                sheet.getCurrentClassLevel());
  }
  ImGui::SameLine();
  ImGui::Text(" | Total XP: ");
  ImGui::SameLine();
  ImGui::TextColored(ImVec4(0.35f, 0.39f, 0.55f, 1.0f), "%u", sheet.totalXP);

  // Main content area (leave space for tab bar at bottom)
  float tabBarHeight = 85.0f;
  ImGui::BeginChild("Content", ImVec2(0, -tabBarHeight), false,
                    ImGuiWindowFlags_NoScrollbar);

  // Render current page
  switch (ctx.state.currentTab) {
  case MenuTab::GENERAL:
    RenderGeneralPage(sheet);
    break;
  case MenuTab::ATTRIBUTES: {
    RenderAttributesPage(sheet, ctx);
    break;
  }
  case MenuTab::SKILLS:
    RenderSkillsPage(sheet, ctx);
    break;
  case MenuTab::CLASS:
    RenderClassPage(sheet, ctx);
    break;
  case MenuTab::STATS:
    // RenderStatsPage(sheet);
    break;
  case MenuTab::SYSTEM:
    RenderSystemPage(sheet, ctx);
    break;
  }
  float contentHeight = ImGui::GetCursorPosY();
  ImGui::EndChild();
  // Tab navigation
  RenderTabBar(ctx, sheet);
  RenderCharacterCreationPopup(sheet, ctx);

  ImGui::EndChild();
  ImGui::Columns(1);
  ImGui::End();
}

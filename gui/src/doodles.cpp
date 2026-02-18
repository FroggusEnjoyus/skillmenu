#include "House.h"
#include "Painting.h"
#include "imgui.h"

void RenderTabBar(GUIContext &ctx, CharSheet &sheet) {
  ImGui::Separator();

  const char *tabNames[] = {"Gen", "Attr", "Skill", "Class", "Stat"};
  float buttonWidth = 75.0f;
  float spacing = ImGui::GetStyle().ItemSpacing.x;
  float totalWidth = (buttonWidth * 5) + (spacing * 4);

  float windowWidth = ImGui::GetContentRegionAvail().x;
  float offsetX = (windowWidth - totalWidth) * 0.5f;

  if (offsetX > 0) {
    ImGui::SetCursorPosX(ImGui::GetCursorPosX() + offsetX);
  }

  for (int i = 0; i < 5; i++) {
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
  ImGui::Separator();
}

void RenderGeneralPage(CharSheet &sheet) {
  ImGui::BeginChild("General", ImVec2(0, 0), true);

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
        ImGui::Text(" %s: %.1f", skill.name.c_str(), skill.currentLvl);
      }
    }
    ImGui::Separator();

    // Minor skills
    if (!sheet.activeClass->minorSkills.empty()) {
      ImGui::Text("Minor skills: ");
      for (SkillID id : sheet.activeClass->minorSkills) {
        const auto &skill = sheet.skills[id];
        ImGui::Text(" %s: %.1f", skill.name.c_str(), skill.currentLvl);
      }
    }
  } else {
    ImGui::Text("No class assigned");
  }

  ImGui::EndTable();

  ImGui::EndChild();
}

void RenderAttributePanel(CharSheet &sheet) {
  ImGui::BeginChild("Attributes", ImVec2(300, 0), true);
  ImGui::Text("Attributes:");
  ImGui::Separator();

  for (const auto &attr : sheet.attributes) {
    if (attr.name.empty())
      continue;

    ImGui::Text("%s", attr.name.c_str());
    ImGui::SameLine(150);
    ImGui::Text("%d", attr.calculatedValue);

    float progress = attr.calculatedValue / 100.0f;
    ImGui::ProgressBar(progress, ImVec2(-1, 12.0f), "");
  }
  ImGui::EndChild();
};

static bool openPopup = false;

void RenderSkillList(CharSheet &sheet) {
  ImGui::BeginChild("Skills", ImVec2(0, 0), true);
  ImGui::Text("Skills");
  ImGui::Separator();

  static bool showAllSkills = false;
  ImGui::Checkbox("Show all skills", &showAllSkills);

  ImGui::Separator();

  static int n_units = 5;
  static uint16_t selectedSkillID = -1;

  // Sorting skills

  std::vector<const Skill *> skills;
  for (const auto &skill : sheet.skills) {
    if (showAllSkills || skill.currentLvl > 0) {
      skills.push_back(&skill);
    }
  }
  std::sort(skills.begin(), skills.end(), [](const Skill *a, const Skill *b) {
    return a->currentLvl > b->currentLvl;
  });

  float textHeight;
  float barHeight;
  float yOffset;
  float tierProgress;
  // Skill rows
  for (auto *skill : skills) {
    ImGui::PushID(skill->ID);

    if (skill->isMajor) {
      ImGui::TextColored(ImVec4(1.0f, 0.2f, 0.2f, 1.0f), "%s",
                         skill->name.c_str());
    } else {
      ImGui::Text("%s", skill->name.c_str());
    }

    // Skill level and progress bar
    ImGui::SameLine();
    ImGui::Text("%.1f", skill->currentLvl);

    // Tier progress percentage
    const auto &tier = getTier(*skill);
    tierProgress = 0.0f;
    std::string currentTierName = tierNameFromEnum(tier.tier).c_str();

    // Skill level progress bar

    float lvlProgress = skill->currentLvl - std::floor(skill->currentLvl);

    char lvlLabel[32];
    int currentLvl = static_cast<int>(std::floor(skill->currentLvl));
    sprintf(lvlLabel, "%d", currentLvl);

    textHeight = ImGui::GetTextLineHeight();
    barHeight = 10.0f;
    yOffset = (textHeight - barHeight) * 0.5f;

    ImGui::SameLine();
    ImGui::SetCursorPosY(ImGui::GetCursorPosY() + yOffset);
    ImGui::ProgressBar(lvlProgress, ImVec2(150, 10), "");

    // Add XP button
    ImGui::SameLine();
    if (skill->inputType == XPInputType::HOURLY) {
      if (ImGui::SmallButton("+ ADD HOURLY XP")) {
        // sheet.addXP(skill->ID, skill->xpPerUnit);
        sheet.logActivity(skill->ID, 1);
        sheet.recalcAttr();
      }
    } else if (skill->inputType == XPInputType::EVENT) {
      if (ImGui::SmallButton("+ ADD EVENT XP")) {
        // sheet.addXP(skill->ID, skill->xpPerUnit);
        sheet.logActivity(skill->ID, 1);
        sheet.recalcAttr();
      }
    } else {
      if (ImGui::SmallButton("+ ADD SKILL UNITS")) {
        selectedSkillID = skill->ID;
        // ImGui::OpenPopup("AddUnitsPopup");
        openPopup = true;
      }
    }

    ImGui::SameLine();
    ImGui::Text("[%s]", currentTierName.c_str());
    ImGui::SameLine();
    ImGui::Text("XP: [%d]", skill->XP);
    // ImGui::ProgressBar(tierProgress, ImVec2(400, 12), "");

    ImGui::PopID();

    if (openPopup) {
      ImGui::OpenPopup("AddUnitsPopup");
      openPopup = false;
    }
  }

  // XP Input Popup (OUTSIDE the loop, no PushID)
  if (ImGui::BeginPopup("AddUnitsPopup")) {
    if (selectedSkillID >= 0) {
      const auto &skill = sheet.skills[selectedSkillID];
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
    }
    ImGui::EndPopup();
  }

  ImGui::EndChild();
}

void RenderCharSheet(CharSheet &sheet, GUIContext &ctx) {
  ImGui::SetNextWindowPos(ImVec2(0, 0));
  ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

  ImGui::Begin("Skillmenu", nullptr,
               ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                   ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
  // header
  ImGui::Text("%s", sheet.playerName.c_str());
  if (sheet.activeClass) {
    ImGui::SameLine();
    ImGui::Text(" | Class: %s | Level: %d", sheet.activeClass->name.c_str(),
                sheet.getCurrentClassLevel());
  }

  // Main content area (leave space for tab bar at bottom)
  float tabBarHeight = 80.0f;
  ImGui::BeginChild("Content", ImVec2(0, -tabBarHeight), false);

  // Render current page
  switch (ctx.state.currentTab) {
  case MenuTab::GENERAL:
    RenderGeneralPage(sheet);
    break;
  case MenuTab::ATTRIBUTES:
    // RenderAttributesPage(sheet, ctx.state);
    break;
  case MenuTab::SKILLS:
    // RenderSkillsPage(sheet, ctx.state);
    break;
  case MenuTab::CLASS:
    // RenderClassPage(sheet);
    break;
  case MenuTab::STATS:
    // RenderStatsPage(sheet);
    break;
  }

  ImGui::EndChild();
  // Tab navigation
  RenderTabBar(ctx, sheet);

  ImGui::Separator();

  ImGui::Columns(1);
  ImGui::End();
}

#include "Painting.h"
#include "imgui.h"
#include <algorithm>
#include <iostream>

void RenderAttributePanel(CharSheet &sheet) {
  ImGui::BeginChild("Attributes", ImVec2(300, 0), true);
  ImGui::Text("Attributes");
  ImGui::Separator();

  for (const auto &attr : sheet.attributes) {
    if (attr.name.empty())
      continue;

    ImGui::Text("%s", attr.name.c_str());
    ImGui::SameLine(150);
    ImGui::Text("%d", attr.calculatedValue);

    float progress = attr.calculatedValue / 100.0f;
    ImGui::ProgressBar(progress, ImVec2(-1, 0), "");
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
  static int selectedSkillID = -1;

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

  // Skill rows
  for (auto *skill : skills) {
    ImGui::PushID(skill->ID);

    if (skill->isMajor) {
      ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.4f, 1.0f), "%s",
                         skill->name.c_str());
    } else {
      ImGui::Text("%s", skill->name.c_str());
    }

    // Skill level and progress bar
    ImGui::SameLine(250);
    ImGui::Text("%.1f", skill->currentLvl);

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

    // Progress bar to next tier
    const auto &tier = getTier(*skill);
    float tierProgress = 0.0f;

    if (tier.tier < SkillTier::MASTER) {
      // find when next tier begins
      uint32_t nextThreshold = 0;
      for (const auto &t :
           (skill->hasCustomTiers ? skill->customTiers : globalTiers)) {
        if (static_cast<int>(t.tier) > static_cast<int>(tier.tier)) {
          nextThreshold = t.xpThreshold;
          break;
        }
      }
      if (nextThreshold > tier.xpThreshold) {
        tierProgress = float(skill->XP - tier.xpThreshold) /
                       float(nextThreshold - tier.xpThreshold);
        tierProgress = std::clamp(tierProgress, 0.0f, 1.0f);
      }
    }

    ImGui::ProgressBar(tierProgress, ImVec2(-1, 0), "");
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

void RenderCharSheet(CharSheet &sheet) {
  ImGui::SetNextWindowPos(ImVec2(0, 0));
  ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);

  ImGui::Begin("Character Sheet", nullptr,
               ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize |
                   ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoCollapse);
  // header
  ImGui::Text("Name: %s", sheet.playerName.c_str());
  if (sheet.activeClass) {
    ImGui::SameLine();
    ImGui::Text(" | Class: %s | Level: %d", sheet.activeClass->name.c_str(),
                sheet.getCurrentClassLevel());
  }
  ImGui::Separator();

  ImGui::Columns(2, "main", true);
  ImGui::SetColumnWidth(0, 320);

  RenderAttributePanel(sheet);

  ImGui::NextColumn();

  RenderSkillList(sheet);

  ImGui::Columns(1);
  ImGui::End();
}

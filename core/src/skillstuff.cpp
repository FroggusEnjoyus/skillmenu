#include "House.h"

const TierDef &getTier(const Skill &skill) {
  const auto &tierList = skill.hasCustomTiers ? skill.customTiers : globalTiers;
  for (size_t i = tierList.size() - 1; i > 0; i--) {
    if (skill.XP >= tierList[i].xpThreshold)
      return tierList[i];
  }
  return tierList[0];
}

SkillTier parseSkillTier(const std::string &name) {
  if (name == "APPRENTICE")
    return SkillTier::APPRENTICE;
  if (name == "JOURNEYMAN")
    return SkillTier::JOURNEYMAN;
  if (name == "EXPERT")
    return SkillTier::EXPERT;
  if (name == "MASTER")
    return SkillTier::MASTER;
  return SkillTier::NOVICE;
}

void CharSheet::applyDecay(std::chrono::system_clock::time_point now) {
  for (auto &skill : skills) {
    auto epochTime = std::chrono::system_clock::time_point();

    if (skill.lastActivity == epochTime)
      continue;

    auto hours =
        std::chrono::duration_cast<std::chrono::hours>(now - skill.lastActivity)
            .count();
    int days = hours / 24;

    auto firstIt = skill.firstActivity;
    uint32_t totalHours =
        std::chrono::duration_cast<std::chrono::hours>(now - firstIt).count();
    uint32_t totalDays = (totalHours / 24 == 0) ? 1 : totalHours / 24;

    if (days < skill.daysUntilDecay) {
      skill.decayMultiplier = 0.0f;
      continue;
    }

    int decayDays =
        days - skill.daysUntilDecay; // - Grace period, for a specified n of
                                     // days no skill decay (default 3)

    float decayFactor = std::max(0.5f, 1.0f - (skill.decayRate * decayDays));

    // skill.currentLvl *= decayFactor;
    skill.decayMultiplier = (1.0f - decayFactor) * 0.5f;

    const auto &tier = getTier(skill);

    float avgXPPerDay = static_cast<float>(skill.XP) / totalDays;
    if (DEBUG_MODE)
      std::cout << "avgXPPerDay = " << avgXPPerDay
                << "; \n decayMultiplier = " << skill.decayMultiplier
                << "; \n decayRate = " << skill.decayRate
                << ";\n TOTAL DECAY = "
                << std::pow(avgXPPerDay, tier.exponent) / tier.divisor *
                       (skill.decayMultiplier)
                << "; \n";
    skill.currentLvl -= std::pow(avgXPPerDay, tier.exponent) / tier.divisor *
                        (skill.decayMultiplier);
  }
  recalcAttr();
}

void CharSheet::updateTier(SkillID id) {
  Skill &skill = skills[id];
  const auto &tierList = skill.hasCustomTiers ? skill.customTiers : globalTiers;

  for (size_t i = tierList.size() - 1; i > 0; i--) {
    if (skill.XP >= tierList[i].xpThreshold) {
      skill.tier = tierList[i].tier;
      return;
    }
  }
  skill.tier = SkillTier::NOVICE;
}

void CharSheet::addXP(SkillID id, uint32_t xp) {
  // Add xp to a specified Skill and recalculate skill level based on added XP,
  // the previous skill decay, and the overall skill lvl and tier
  Skill &skill = skills[id];
  const auto &tiers = skill.hasCustomTiers ? skill.customTiers : globalTiers;
  // const auto &tier = getTier(skill);
  float multiplier = skill.isMajor ? 1.3f : 1.0f;

  float oldLevel = skill.currentLvl;

  // Add xp
  // uint32_t startXP = skill.XP;
  skill.XP += xp * (multiplier + skill.decayMultiplier);
  // uint32_t endXP = skill.XP;
  // Level accumulation varies across 5 tiers:
  // novice, apprentice, journeyman, expert, master

  // Recalculate level from scratch from overall xp
  skill.currentLvl = 0.0f;
  uint32_t xpInTier;
  uint32_t tierStart;
  uint32_t tierEnd;

  for (size_t i = 0; i < tiers.size(); i++) {
    // walking through tiers
    tierStart = tiers[i].xpThreshold;
    tierEnd = (i + 1 < tiers.size()) ? tiers[i + 1].xpThreshold : UINT32_MAX;

    if (skill.XP <= tierStart)
      break;

    xpInTier = std::min(skill.XP, tierEnd) - tierStart;

    skill.currentLvl +=
        std::pow(xpInTier, tiers[i].exponent) / tiers[i].divisor;
  }

  skill.decayMultiplier *= 0.7f;
  if (skill.decayMultiplier < 0.001f)
    skill.decayMultiplier = 0.0f;

  skill.lastActivity = std::chrono::system_clock::now();
  recalcAttr();
  updateTier(id);
}

std::string tierNameFromEnum(SkillTier tier) {
  switch (tier) {
  case SkillTier::NOVICE:
    return "NOVICE";
  case SkillTier::APPRENTICE:
    return "APPRENTICE";
  case SkillTier::JOURNEYMAN:
    return "JOURNEYMAN";
  case SkillTier::EXPERT:
    return "EXPERT";
  case SkillTier::MASTER:
    return "MASTER";
  }
  return "NOVICE";
}

std::string inputTypeToString(XPInputType type) {
  switch (type) {
  case XPInputType::HOURLY:
    return "hourly";
  case XPInputType::REP:
    return "rep";
  case XPInputType::EVENT:
    return "event";
  }
  return "hourly";
}

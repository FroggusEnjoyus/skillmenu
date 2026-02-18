#include "House.h"
#include <algorithm>

AttributeID parseAttrName(const std::string &name) {
  static const std::unordered_map<std::string, AttributeID> lookup = {
      {"STRENGTH", AttributeID::STRENGTH},
      {"INTELLIGENCE", AttributeID::INTELLIGENCE},
      {"WILLPOWER", AttributeID::WILLPOWER},
      {"AGILITY", AttributeID::AGILITY},
      {"SPEED", AttributeID::SPEED},
      {"ENDURANCE", AttributeID::ENDURANCE},
      {"PERSONALITY", AttributeID::PERSONALITY},
      {"LUCK", AttributeID::LUCK}};
  auto it = lookup.find(name);
  return (it != lookup.end()) ? it->second : AttributeID::STRENGTH;
}

std::string attrNameFromID(AttributeID id) {
  switch (id) {
  case AttributeID::STRENGTH:
    return "STRENGTH";
  case AttributeID::INTELLIGENCE:
    return "INTELLIGENCE";
  case AttributeID::WILLPOWER:
    return "WILLPOWER";
  case AttributeID::AGILITY:
    return "AGILITY";
  case AttributeID::SPEED:
    return "SPEED";
  case AttributeID::ENDURANCE:
    return "ENDURANCE";
  case AttributeID::PERSONALITY:
    return "PERSONALITY";
  case AttributeID::LUCK:
    return "LUCK";
  default:
    return "STRENGTH";
  }
}

void CharSheet::recalcAttr() {
  for (auto &attr : attributes) {
    attr.calculatedValue = attr.baseValue + attr.classBonusValue;
    attr.governedBy.clear();
    attr.totalSkillLeverage = 0.0f;
  }

  std::array<float, static_cast<size_t>(AttributeID::COUNT)> raw = {};

  for (const auto &skill : skills) {
    for (size_t i = 0; i < static_cast<size_t>(AttributeID::COUNT); i++) {
      if (skill.weights[i] == 0.0f)
        continue;
      raw[i] += std::min(skill.currentLvl * skill.weights[i], 200.0f);
      attributes[i].governedBy.push_back({skill.name, skill.weights[i]});
      attributes[i].totalSkillLeverage += skill.weights[i];
    }
  }

  float squashed;

  for (size_t i = 0; i < raw.size(); i++) {
    if (raw[i] == 0.0f)
      continue;
    squashed = 100.0f * raw[i] / (raw[i] + 100.0f);
    if (DEBUG_MODE)
      std::cout << "Attribute " << i << " (" << attributes[i].name << "):\n";
    if (DEBUG_MODE)
      std::cout << "  raw contribution: " << raw[i] << "\n";
    if (DEBUG_MODE)
      std::cout << "  squashed: " << squashed << "\n";
    if (DEBUG_MODE)
      std::cout << "  baseValue: " << (int)attributes[i].baseValue << "\n";
    if (DEBUG_MODE)
      std::cout << "  classBonusValue: " << (int)attributes[i].classBonusValue
                << "\n";
    if (DEBUG_MODE)
      std::cout << "  calculatedValue BEFORE: "
                << (int)attributes[i].calculatedValue << "\n";

    attributes[i].calculatedValue += static_cast<uint8_t>(squashed);

    if (DEBUG_MODE)
      std::cout << "  calculatedValue AFTER: "
                << (int)attributes[i].calculatedValue << "\n\n";
  }
}

Attribute Strength{
    .ID = AttributeID::STRENGTH,
    .name = "Strength",
    .description = "Physical strength. Determines ability to lift heavy "
                   "objects, total carry capacity. Affects melee damage "
                   "and protection, total health and stamina pools.",
    .statMods =
        {
            {StatID::HEALTH, ModifierType::MULTIPLICATIVE, 1.3},
            {StatID::STAMINA, ModifierType::MULTIPLICATIVE, 1.3},
            {StatID::ARMOR, ModifierType::MULTIPLICATIVE, 1.2},
            {StatID::CARRY_CAPACITY, ModifierType::MULTIPLICATIVE, 1.4},
            {StatID::FALL_DAMAGE_REDUCTION, ModifierType::MULTIPLICATIVE, 1.1},
            {StatID::INITIATIVE, ModifierType::MULTIPLICATIVE, 1.1},
        },
};

Attribute Intelligence{
    .ID = AttributeID::INTELLIGENCE,
    .name = "Intelligence",
    .description = "Mental capacity and fortitude, wisdom and ability "
                   "to use it. Problem-solving and analytical finesse. "
                   "Creativity. Memory. Affects total mana pool.",
    .statMods =
        {
            {StatID::MANA, ModifierType::MULTIPLICATIVE, 1.6},
            {StatID::INITIATIVE, ModifierType::MULTIPLICATIVE, 1.3},
            {StatID::SOCIAL_INFLUENCE, ModifierType::MULTIPLICATIVE, 1.3},
            {StatID::SYNCHRONICITY, ModifierType::MULTIPLICATIVE, 1.2},
        },
};

Attribute Willpower{
    .ID = AttributeID::WILLPOWER,
    .name = "Willpower",
    .description = "Mental discipline and resolve. Resistance to temptation, "
                   "ability to maintain focus under duress, ego strength or "
                   "permeability. "
                   "Determines capacity to hold contradictions and endure "
                   "psychological strain. Affects total mana and stamina "
                   "pools, and regeneration speed.",
    .statMods =
        {
            {StatID::STAMINA, ModifierType::MULTIPLICATIVE, 1.1},
            {StatID::MANA, ModifierType::MULTIPLICATIVE, 1.2},
            {StatID::MANA_REGEN, ModifierType::MULTIPLICATIVE, 1.5},
        },
};

Attribute Agility{
    .ID = AttributeID::AGILITY,
    .name = "Agility",
    .description = "Dexterity, coordination, fine motor control. Determines "
                   "speed of complex movements, balance, and manual precision. "
                   "Affects dodge chance, fall damage reduction, initiative "
                   "and stamina recovery.",
    .statMods =
        {
            {StatID::FALL_DAMAGE_REDUCTION, ModifierType::MULTIPLICATIVE, 1.4},
            {StatID::MOVEMENT_SPEED, ModifierType::MULTIPLICATIVE, 1.2},
            {StatID::ATTACK_SPEED, ModifierType::MULTIPLICATIVE, 1.1},
            {StatID::INITIATIVE, ModifierType::MULTIPLICATIVE, 1.1},
            {StatID::RECOVERY_RATE, ModifierType::MULTIPLICATIVE, 1.2},
            {StatID::DODGE_CHANCE, ModifierType::MULTIPLICATIVE, 1.3},
        },
};

Attribute Speed{
    .ID = AttributeID::SPEED,
    .name = "Speed",
    .description = "Raw velocity and reaction time. Determines movement speed, "
                   "reflexes, and ability to act first. Affects attack speed "
                   "and initiative, quick decision-making.",
    .statMods =
        {
            {StatID::MANA_REGEN, ModifierType::MULTIPLICATIVE, 1.2},
            {StatID::MOVEMENT_SPEED, ModifierType::MULTIPLICATIVE, 1.5},
            {StatID::ATTACK_SPEED, ModifierType::MULTIPLICATIVE, 1.3},
            {StatID::INITIATIVE, ModifierType::MULTIPLICATIVE, 1.5},
        },
};

Attribute Endurance{
    .ID = AttributeID::ENDURANCE,
    .name = "Endurance",
    .description =
        "Stamina, resilience, ability to sustain effort over time. "
        "Resistance to physical exhaustion and environmental hazards. "
        "Determines pain tolerance and recovery speed. Affects total "
        "health and stamina pools, recovery time, carry capacity.",
    .statMods =
        {
            {StatID::HEALTH, ModifierType::MULTIPLICATIVE, 1.4},
            {StatID::STAMINA, ModifierType::MULTIPLICATIVE, 1.6},
            {StatID::CARRY_CAPACITY, ModifierType::MULTIPLICATIVE, 1.3},
            {StatID::RECOVERY_RATE, ModifierType::MULTIPLICATIVE, 1.3},
        },
};

Attribute Personality{
    .ID = AttributeID::PERSONALITY,
    .name = "Personality",
    .description =
        "Social magnetism, persuasive ability, force of personality. "
        "Determines effectiveness in social interactions, leadership "
        "capacity, and ability to influence others. Affects NPC reactions "
        "and negotiation outcomes.",
    .statMods =
        {
            {StatID::SOCIAL_INFLUENCE, ModifierType::MULTIPLICATIVE, 2.0},
        },
};

Attribute Luck{
    .ID = AttributeID::LUCK,
    .name = "Luck",
    .description =
        "Fortune, synchronicity, reality's bias toward favorable outcomes. "
        "Determines critical hit chance, loot quality, and probability "
        "of beneficial coincidences. The universe's willingness to bend "
        "in your direction. Affects all random outcomes.",
    .statMods =
        {
            {StatID::SYNCHRONICITY, ModifierType::MULTIPLICATIVE, 1.8},
        },
};

const Attribute *attributeDefinitions[8] = {
    &Strength, &Intelligence, &Willpower,   &Agility,
    &Speed,    &Endurance,    &Personality, &Luck};

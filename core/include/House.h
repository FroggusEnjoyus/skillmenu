#pragma once
#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <nlohmann/json.hpp>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

extern bool DEBUG_MODE;

enum class AttributeID : uint8_t {
  STRENGTH = 0,
  INTELLIGENCE,
  WILLPOWER,
  AGILITY,
  SPEED,
  ENDURANCE,
  PERSONALITY,
  LUCK,
  COUNT
};

enum class StatID : uint8_t {
  HEALTH = 0,
  STAMINA,
  MANA,
  MANA_REGEN,
  ARMOR,
  CARRY_CAPACITY,
  FALL_DAMAGE_REDUCTION,
  MOVEMENT_SPEED,
  ATTACK_SPEED,
  INITIATIVE,
  RECOVERY_RATE,
  SOCIAL_INFLUENCE,
  SYNCHRONICITY,
  MELEE_DAMAGE,
  RANGED_DAMAGE,
  DODGE_CHANCE,
  CRAFT_QUALITY,
  COUNT
};

enum class ModifierType { ADDITIVE, MULTIPLICATIVE };

struct StatModifier {
  StatID stat;
  ModifierType type;
  float value;
};

using SkillID = uint16_t;
using ClassID = uint16_t;

struct Config {
  std::string charSheetPath;
  std::string skillsPath;
  std::string classesPath;
};
void saveConfig(const Config &cfg, const std::filesystem::path &exeDir);
bool loadConfig(Config &cfg, const std::filesystem::path &exeDir);

struct Attribute {
  AttributeID ID;
  std::string name;
  std::string description;

  uint8_t baseValue;
  uint8_t calculatedValue;
  uint8_t classBonusValue;

  std::vector<StatModifier> statMods;

  std::vector<std::pair<std::string, float>> governedBy;
  float totalSkillLeverage;
};

enum class SkillTier { NOVICE, APPRENTICE, JOURNEYMAN, EXPERT, MASTER };

struct TierDef {
  SkillTier tier;
  uint32_t xpThreshold; // XP where this tier starts
  float exponent;       // pow exponent at this tier
  float divisor;        // tuning knob per tier
};

static const std::array<TierDef, 5> globalTiers = {{
    //----------tier, xpThreshold, exponent, divisor
    {SkillTier::NOVICE, 1, 0.71f, 26.0f},
    {SkillTier::APPRENTICE, 10000, 0.74f, 114.0f},
    {SkillTier::JOURNEYMAN, 50000, 0.75f, 570.0f},
    {SkillTier::EXPERT, 250000, 1.0f, 10000.0f},
    {SkillTier::MASTER, 500000, 1.0f, 20000.0f},
}};

enum class XPInputType { HOURLY, REP, EVENT };

struct Skill {
  SkillID ID;
  std::string name;
  std::string description;
  // Weights
  std::array<float, static_cast<size_t>(AttributeID::COUNT)> weights;

  uint8_t daysUntilDecay;
  float decayRate;
  float decayMultiplier;

  bool isCustom;

  XPInputType inputType;
  uint32_t xpPerUnit;
  std::string unitName;

  // Numbers
  float currentLvl;
  uint32_t XP;

  bool hasCustomTiers;
  std::array<TierDef, 5> customTiers;
  SkillTier tier;

  std::chrono::system_clock::time_point firstActivity;
  std::chrono::system_clock::time_point lastActivity;

  bool isMajor = false;
  bool isMinor = false;
};

struct Perk {
  uint8_t ID;
  uint16_t lvlToUnlock;
  std::string name;
  std::string description;
  std::unordered_map<uint8_t, float> powerupID, powerupN;
};

struct PlayerClass {

  uint16_t ID;

  std::string name;
  std::string description;

  std::vector<AttributeID> favoredAttributes;

  std::vector<SkillID> majorSkills;
  std::vector<SkillID> minorSkills;
  float xpMultiplierMajor;

  // Thresholds to gain the class
  std::unordered_map<SkillID, float> requiredSkills, skillLvl;

  std::vector<Perk> classPerks;
  bool isCustom = false;
};

class CharSheet {
public:
  std::string playerName;

  std::array<Attribute, static_cast<size_t>(AttributeID::COUNT)> attributes;
  std::vector<Skill> skills;

  uint32_t totalXP;
  // Skill stuff
  void addXP(SkillID id, uint32_t xp);
  void applyDecay(std::chrono::system_clock::time_point now);
  void updateTier(SkillID id);
  void logActivity(SkillID id, float units);
  void setLastActivity(SkillID id, std::chrono::system_clock::time_point t) {
    skills[id].lastActivity = t;
  }

  // Attribute stuff
  void recalcAttr();
  std::vector<StatModifier> activeModifiers;

  // Class stuff
  ClassID savedClassID;
  PlayerClass *activeClass = nullptr;
  std::set<std::pair<ClassID, uint8_t>> unlockedPerks;
  void populateClassRegistry(const std::string &path);
  void assignClass(ClassID id);
  void evaluatePlayerClass();
  void levelup();
  bool meetsClassRequirements(ClassID id) const;
  // Player Leveling (always dependant on class)
  std::unordered_map<ClassID, uint16_t> activeClassLVL;
  std::unordered_map<ClassID, uint16_t> classSkillIncreases;

  uint16_t getCurrentClassLevel() const {
    if (!activeClass)
      return 0;
    auto it = activeClassLVL.find(activeClass->ID);
    return (it != activeClassLVL.end()) ? it->second : 0;
  }

  // Management Stuff
  SkillID addCustomSkill(const std::string &name, const std::string &desc,
                         const std::unordered_map<AttributeID, float> &weights);
  void removeCustomSkill(SkillID id);
  PlayerClass addCustomClass();
  void removeCustomClass(ClassID id);
  void save(const std::string &path);
  static CharSheet load(const std::string &path);

  std::unordered_set<std::string> completedQuizzes;

private:
};

struct QuizQuestion {
  std::string question;
  std::vector<std::string> options;
  std::vector<std::map<std::string, int>> skillWeights;
  uint8_t maxSelectableAnswers = 1;
  bool isFollowing;
  std::vector<std::string>
      criteriaToShow; // If the question is a foolowing one, which options in
                      // the previous question unlock it.
  std::vector<uint8_t> selectedAnswers;
};

struct Quiz {
  std::string name;
  std::string description;
  std::vector<QuizQuestion> questions;
  bool completed;
};

struct CharacterCreationState {

  bool inProgress = false;
  bool isFirstTimeSetup = false;
  bool classSelected = false;
  std::string characterName;
  int currentQuizIndex = -1;
  int currentQuestionIndex = 0;
  uint16_t selectedStartingClassID;

  std::vector<Quiz> quizzes;
  std::map<std::string, int> accumulatedXP;
};

// helper functions
void saveClassRegistry(const std::string &path, const CharSheet &sheet);
std::vector<Skill> loadSkillDefinitions(const std::string &path);
void saveSkillDefinitions(const std::vector<Skill> &skills,
                          const std::string &path);
CharSheet createBlankCharacter(const std::string &skillsPath,
                               const std::string &classesPath);
void initializePlayerSkillFields(std::vector<Skill> &skills);

SkillTier parseSkillTier(const std::string &name);
AttributeID parseAttrName(const std::string &name);
XPInputType parseInputType(const std::string &name);
std::string attrNameFromID(AttributeID id);
std::string tierNameFromEnum(SkillTier tier);
std::string inputTypeToString(XPInputType type);
extern const TierDef &getTier(const Skill &skill);

// quiz stuff
// Quiz createPeronalityQuiz();
std::vector<Quiz> initializeQuizzes();
void applyQuizResults(CharSheet &sheet, const std::vector<Quiz> &quizzes);
std::vector<uint16_t> suggestClasses(const CharSheet &sheet, int topN = 3);

// external variables
extern std::vector<PlayerClass> classRegistry;
extern const Attribute *attributeDefinitions[8];

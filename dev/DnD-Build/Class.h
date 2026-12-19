#pragma once
#include "Race.h"
#include "Stats.h"
#include "Action.h"
#include <array>
#include <ostream>
#include <random>
#include <string>
#include <vector>

enum class CharacterClass {
    Barbarian = 1,
    Bard,
    Cleric,
    Druid,
    Fighter,
    Monk,
    Paladin,
    Ranger,
    Rogue,
    Sorcerer,
    Warlock,
    Wizard
};

enum class ArmorType {
    Unarmored = 1,
    Leather,
    StuddedLeather,
    Hide,
    ChainShirt,
    ScaleMail,
    Breastplate,
    HalfPlate,
    RingMail,
    ChainMail,
    Splint,
    Plate
};

enum class CharacterBackground {
    Acolyte = 1,
    Criminal,
    Guard,
    Guide,
    Sage,
    Soldier,
    Artisan,
    Charlatan,
    Entertainer,
    Farmer,
    Hermit,
    Merchant,
    Noble,
    Sailor,
    Scribe,
    Wayfarer
};

enum class OriginFeat {
    Alert = 1,
    MagicInitiate,
    SavageAttacker,
    Tough,
    Crafter,
    Healer,
    Lucky,
    Musician,
    Skilled,
    TavernBrawler
};

struct Character {
    // Core Identity & Progression
    std::string name;
    CharacterRace race = CharacterRace::Human;
    CharacterClass charClass = CharacterClass::Fighter;
    std::string subclass;
    bool isMulticlass = false;
    CharacterClass secondClass = CharacterClass::Wizard;
    std::string secondSubclass;
    int secondLevel = 0; 
    CharacterBackground background = CharacterBackground::Soldier;
    int level = 1;

    // Defense & Core Combat Stats
    ArmorType armor = ArmorType::Unarmored;
    bool hasShield = false;
    std::array<int, ABILITY_COUNT> scores{};
    int hp = 10;
    int armorClass = 10;
    int initiativeBonus = 0;
    int saveBonus = 0;

    // Inventory, Feats, Traits & Proficiencies
    std::vector<std::string> inventory;
    std::vector<OriginFeat> originFeats;
    std::vector<std::string> raceFeatures;
    std::vector<std::string> features;
    std::array<bool, ABILITY_COUNT> savingThrowProfs{};
    std::vector<std::string> skillProfs;
    std::vector<std::string> skillExpertise;

    // Combat, Weapon Mastery & Spellcasting Fields
    SpellAbility spellcastingAbility = SpellAbility::NONE;
    std::array<int, 9> spellSlots{};
    std::vector<Weapon> equippedWeapons;
    std::vector<std::string> proficientWeapons;
    std::vector<std::string> masteredWeapons;
    std::vector<Spell> preparedSpells;
    std::vector<CombatAction> actions;
};

// --- Dice & Stat Math Utilities ---
int roll4d6DropLowest(std::mt19937& rng);
int getModifier(int score);

// --- Enum-to-String Display Helpers ---
std::string getClassName(CharacterClass cClass);
std::string getArmorName(ArmorType armor);
std::string getBackgroundName(CharacterBackground bg);
std::string getOriginFeatName(OriginFeat feat);
std::array<std::string, 5> getClassAsciiArt(CharacterClass c);

// --- Interactive Console Selection Menus ---
CharacterClass chooseClass();
std::string chooseSubclass(CharacterClass cClass);
CharacterBackground chooseBackground();
OriginFeat chooseExtraOriginFeat(OriginFeat alreadyChosen);
int chooseLevel();
ArmorType chooseArmor(bool& hasShield);
std::array<int, ABILITY_COUNT> chooseAbilityScores(std::mt19937& rng);

// --- Character Calculation & Rule Application Helpers ---
int calculateAC(const Character& c);
void applySpellSlots(Character& c);
void applyRaceFeatures(Character& c);
void applyClassFeatures(Character& c);
void applyBackgroundAndFeats(Character& c);
void applyClassDetails(Character& c, std::mt19937& rng);
void applyProficiencies(Character& c, std::mt19937& rng);
void applyExpertise(Character& c);

// --- Character Lifecycle, Persistence & Output Functions ---
Character createCharacter(const std::string& name, CharacterRace chosenRace, CharacterClass chosenClass,
    const std::string& chosenSubclass, CharacterBackground chosenBg, int chosenLevel,
    ArmorType chosenArmor, bool hasShield, std::mt19937& rng);
Character createQuickRandomCharacter(CharacterClass chosenClass, std::mt19937& rng);
void levelUp(Character& c, std::mt19937& rng);
void addOrLevelMulticlass(Character& c, std::mt19937& rng);
void writeSheet(std::ostream& out, const Character& c);
void printSheet(const Character& c);
void saveSheetToFile(const Character& c);
void saveCharacterData(const Character& c);
bool loadCharacterData(const std::string& filename, Character& c, std::mt19937& rng);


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
    int secondLevel = 0; // Levels in secondary class (total level = level + secondLevel, max 20)
    CharacterBackground background = CharacterBackground::Soldier;
    int level = 1;
    ArmorType armor = ArmorType::Unarmored;
    bool hasShield = false;
    std::array<int, ABILITY_COUNT> scores{};
    int hp = 10;
    int armorClass = 10;
    int initiativeBonus = 0;
    int saveBonus = 0;
    std::vector<std::string> inventory;
    std::vector<OriginFeat> originFeats;
    std::vector<std::string> raceFeatures;
    std::vector<std::string> features;
    std::array<bool, ABILITY_COUNT> savingThrowProfs{};
    std::vector<std::string> skillProfs;
    std::vector<std::string> skillExpertise;

    // --- Combat, Weapon Mastery & Spellcasting Fields ---
    SpellAbility spellcastingAbility = SpellAbility::NONE;
    std::array<int, 9> spellSlots{};
    std::vector<Weapon> equippedWeapons;
    std::vector<std::string> proficientWeapons;
    std::vector<std::string> masteredWeapons;
    std::vector<Spell> preparedSpells;
    std::vector<CombatAction> actions;
};

int roll4d6DropLowest(std::mt19937& rng);
int getModifier(int score);
std::string getClassName(CharacterClass cClass);
std::string getArmorName(ArmorType armor);
std::string getBackgroundName(CharacterBackground bg);
std::string getOriginFeatName(OriginFeat feat);
CharacterClass chooseClass();
std::string chooseSubclass(CharacterClass cClass);
CharacterBackground chooseBackground();
OriginFeat chooseExtraOriginFeat(OriginFeat alreadyChosen);
int chooseLevel();
ArmorType chooseArmor(bool& hasShield);
std::array<int, ABILITY_COUNT> chooseAbilityScores(std::mt19937& rng);
int calculateAC(const Character& c);
void applySpellSlots(Character& c);
void applyRaceFeatures(Character& c);
void applyClassFeatures(Character& c);
void applyBackgroundAndFeats(Character& c);
void applyClassDetails(Character& c, std::mt19937& rng);
Character createCharacter(const std::string& name, CharacterRace chosenRace, CharacterClass chosenClass,
    const std::string& chosenSubclass, CharacterBackground chosenBg, int chosenLevel,
    ArmorType chosenArmor, bool hasShield, std::mt19937& rng);
void levelUp(Character& c, std::mt19937& rng);
void writeSheet(std::ostream& out, const Character& c);
void printSheet(const Character& c);
void saveSheetToFile(const Character& c);
void applyProficiencies(Character& c, std::mt19937& rng);
void applyExpertise(Character& c);
// Saves raw character data to "<Name>.sav" for lossless reloading and updating
void saveCharacterData(const Character& c);

// Loads a saved character from "<Name>.sav" into `outChar`; returns true if successful
bool loadCharacterData(const std::string& filename, Character& outChar, std::mt19937& rng);
// Prompts the user to add or advance a secondary class (enforcing total level <= 20)
void addOrLevelMulticlass(Character& c, std::mt19937& rng);

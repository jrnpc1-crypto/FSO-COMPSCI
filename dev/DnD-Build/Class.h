#pragma once
#include "Race.h"
#include "Stats.h"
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

struct Character {
    std::string name;
    CharacterRace race = CharacterRace::Human;
    CharacterClass charClass = CharacterClass::Fighter;
    std::string subclass;
    ArmorType armor = ArmorType::Unarmored;
    bool hasShield = false;
    std::array<int, ABILITY_COUNT> scores{};
    int hp = 10;
    int armorClass = 10;
    std::vector<std::string> inventory;
};

int roll4d6DropLowest(std::mt19937& rng);
int getModifier(int score);
std::string getClassName(CharacterClass cClass);
std::string getArmorName(ArmorType armor);
CharacterClass chooseClass();
std::string chooseSubclass(CharacterClass cClass);
ArmorType chooseArmor(bool& hasShield);
int calculateAC(const Character& c);
void applyClassDetails(Character& c);
Character createCharacter(const std::string& name, CharacterRace chosenRace, CharacterClass chosenClass,
    const std::string& chosenSubclass, ArmorType chosenArmor, bool hasShield, std::mt19937& rng);
void writeSheet(std::ostream& out, const Character& c);
void printSheet(const Character& c);
void saveSheetToFile(const Character& c);
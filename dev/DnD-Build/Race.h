#pragma once
#include "Stats.h"
#include <array>
#include <string>

// Represents the selectable character races/species (1-indexed to align directly with menu choices 1-9)
enum class CharacterRace {
    Dragonborn = 1,
    Dwarf,
    Elf,
    Gnome,
    HalfElf,
    Halfling,
    HalfOrc,
    Human,
    Tiefling
};

// Converts a CharacterRace enum value into its human-readable display string
std::string getRaceName(CharacterRace race);

// Displays an interactive console menu and validates user input to select a CharacterRace
CharacterRace chooseRace();

// Modifies the character's 6-element ability score array in-place with racial stat bonuses
void applyRaceBonuses(CharacterRace race, std::array<int, ABILITY_COUNT>& scores);

#pragma once
#include "Stats.h"
#include <array>
#include <string>

enum class CharacterRace {
    Dragonborn = 1,
    Dwarf,
    Elf,
    Gnome,
    HalfElf,
    Halfling,
    HalfOrc,
    Human,
    Tiefling,
    Aasimar,
    Goliath,
    Orc
};

std::string getRaceName(CharacterRace race);
CharacterRace chooseRace();
void applyRaceBonuses(CharacterRace race, std::array<int, ABILITY_COUNT>& scores);

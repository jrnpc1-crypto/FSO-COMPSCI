#include "Race.h"
#include <iostream>
#include <limits>

// Converts a CharacterRace enum value into its human-readable string name
std::string getRaceName(CharacterRace race) {
    switch (race) {
    case CharacterRace::Dragonborn: return "Dragonborn";
    case CharacterRace::Dwarf:      return "Dwarf";
    case CharacterRace::Elf:        return "Elf";
    case CharacterRace::Gnome:      return "Gnome";
    case CharacterRace::HalfElf:    return "Half-Elf";
    case CharacterRace::Halfling:   return "Halfling";
    case CharacterRace::HalfOrc:    return "Half-Orc";
    case CharacterRace::Human:      return "Human";
    case CharacterRace::Tiefling:   return "Tiefling";
    case CharacterRace::Aasimar: return "Aasimar";
    case CharacterRace::Goliath: return "Goliath";
    case CharacterRace::Orc:     return "Orc";
    default:                        return "Unknown"; // Fallback 
    }
}

// Displays an interactive menu and validates user input to select a CharacterRace
CharacterRace chooseRace() {
    int choice = 0;

    // Loop until the user enters a valid integer between 1 and 9
    while (true) {
        std::cout << "\nChoose a Race:\n";
        std::cout << "1. Dragonborn (+2 STR, +1 CHA)\n";
        std::cout << "2. Dwarf      (+2 CON, +1 WIS)\n";
        std::cout << "3. Elf        (+2 DEX, +1 INT)\n";
        std::cout << "4. Gnome      (+2 INT, +1 DEX)\n";
        std::cout << "5. Half-Elf   (+2 CHA, +1 DEX, +1 WIS)\n";
        std::cout << "6. Halfling   (+2 DEX, +1 CHA)\n";
        std::cout << "7. Half-Orc   (+2 STR, +1 CON)\n";
        std::cout << "8. Human      (+1 to all stats)\n";
        std::cout << "9. Tiefling   (+2 CHA, +1 INT)\n";
        std::cout << "10. Aasimar    (+2 CHA, +1 WIS)\n";
        std::cout << "11. Goliath    (+2 STR, +1 CON)\n";
        std::cout << "12. Orc        (+2 STR, +1 CON)\n";
        std::cout << "Enter choice (1-12): ";

        if (std::cin >> choice && choice >= 1 && choice <= 12) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return static_cast<CharacterRace>(choice);
        }

        std::cout << "Invalid selection. Please enter a number from 1 to 12.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Modifies the character's ability score array in-place based on their chosen race
void applyRaceBonuses(CharacterRace race, std::array<int, ABILITY_COUNT>& scores) {
    switch (race) {
    case CharacterRace::Dragonborn:
        scores[STR] += 2;
        scores[CHA] += 1;
        break;
    case CharacterRace::Dwarf:
        scores[CON] += 2;
        scores[WIS] += 1;
        break;
    case CharacterRace::Elf:
        scores[DEX] += 2;
        scores[INT] += 1;
        break;
    case CharacterRace::Gnome:
        scores[INT] += 2;
        scores[DEX] += 1;
        break;
    case CharacterRace::HalfElf:
        scores[CHA] += 2;
        scores[DEX] += 1;
        scores[WIS] += 1;
        break;
    case CharacterRace::Halfling:
        scores[DEX] += 2;
        scores[CHA] += 1;
        break;
    case CharacterRace::HalfOrc:
        scores[STR] += 2;
        scores[CON] += 1;
        break;
    case CharacterRace::Human:
        // Loop through all six ability scores and add +1 to each
        for (int i = 0; i < ABILITY_COUNT; ++i) {
            scores[i] += 1;
        }
        break;
    case CharacterRace::Tiefling:
        scores[CHA] += 2;
        scores[INT] += 1;
        break;
    case CharacterRace::Aasimar:
        scores[CHA] += 2;
        scores[WIS] += 1;
        break;
    case CharacterRace::Goliath:
        scores[STR] += 2;
        scores[CON] += 1;
        break;
    case CharacterRace::Orc:
        scores[STR] += 2;
        scores[CON] += 1;
        break;
    }
}
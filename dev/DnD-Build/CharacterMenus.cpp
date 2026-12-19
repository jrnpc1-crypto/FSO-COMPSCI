#include "Class.h"
#include <iostream>
#include <limits>
#include <vector>

// Defined in Class.cpp so both menus and random generation share the exact same list
std::vector<std::string> getSubclassesForClass(CharacterClass cClass);

CharacterClass chooseClass() {
    int choice = 0;
    while (true) {
        std::cout << "\nChoose a Class (1-12):\n";
        std::cout << " 1. Barbarian   5. Fighter    9. Rogue\n";
        std::cout << " 2. Bard        6. Monk      10. Sorcerer\n";
        std::cout << " 3. Cleric      7. Paladin   11. Warlock\n";
        std::cout << " 4. Druid       8. Ranger    12. Wizard\n";
        std::cout << "Enter choice: ";
        if (std::cin >> choice && choice >= 1 && choice <= 12) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return static_cast<CharacterClass>(choice);
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 12.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

std::string chooseSubclass(CharacterClass cClass) {
    std::vector<std::string> options = getSubclassesForClass(cClass);
    int choice = 0;
    while (true) {
        std::cout << "\nChoose a " << getClassName(cClass) << " Subclass (Unlocks at Level 3):\n";
        for (size_t i = 0; i < options.size(); ++i) {
            std::cout << " " << (i + 1) << ". " << options[i] << "\n";
        }
        std::cout << "Enter choice (1-" << options.size() << "): ";
        if (std::cin >> choice && choice >= 1 && choice <= static_cast<int>(options.size())) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return options[choice - 1];
        }
        std::cout << "Invalid selection. Please enter a number from 1 to " << options.size() << ".\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

CharacterBackground chooseBackground() {
    int choice = 0;
    while (true) {
        std::cout << "\nChoose a Background (1-6):\n";
        std::cout << " 1. Acolyte   (+2 WIS, +1 INT | Magic Initiate)\n";
        std::cout << " 2. Criminal  (+2 DEX, +1 CON | Alert)\n";
        std::cout << " 3. Guard     (+2 STR, +1 WIS | Alert)\n";
        std::cout << " 4. Guide     (+2 DEX, +1 WIS | Magic Initiate)\n";
        std::cout << " 5. Sage      (+2 INT, +1 CON | Magic Initiate)\n";
        std::cout << " 6. Soldier   (+2 STR, +1 CON | Savage Attacker)\n";
        std::cout << "Enter choice: ";
        if (std::cin >> choice && choice >= 1 && choice <= 6) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return static_cast<CharacterBackground>(choice);
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 6.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

OriginFeat chooseExtraOriginFeat(OriginFeat alreadyChosen) {
    int choice = 0;
    while (true) {
        std::cout << "\nHuman Versatile Trait: Choose an extra Origin Feat (1-4):\n";
        std::cout << " 1. Alert\n 2. Magic Initiate\n 3. Savage Attacker\n 4. Tough\n";
        std::cout << "Enter choice: ";
        if (std::cin >> choice && choice >= 1 && choice <= 4) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            OriginFeat picked = static_cast<OriginFeat>(choice);
            if (picked == alreadyChosen) {
                std::cout << "You already have " << getOriginFeatName(alreadyChosen) << " from your Background! Pick another.\n";
                continue;
            }
            return picked;
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 4.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

int chooseLevel() {
    int lvl = 1;
    while (true) {
        std::cout << "\nEnter starting Character Level (1-20): ";
        if (std::cin >> lvl && lvl >= 1 && lvl <= 20) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return lvl;
        }
        std::cout << "Invalid level. Please enter a number from 1 to 20.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

ArmorType chooseArmor(bool& hasShield) {
    int choice = 1;
    while (true) {
        std::cout << "\nChoose Armor (1-12):\n";
        std::cout << "  1. Unarmored (10 + DEX)\n";
        std::cout << "  2. Leather (11 + DEX)          3. Studded Leather (12 + DEX)\n";
        std::cout << "  4. Hide (12 + DEX max 2)       5. Chain Shirt (13 + DEX max 2)\n";
        std::cout << "  6. Scale Mail (14 + DEX max 2) 7. Breastplate (14 + DEX max 2)\n";
        std::cout << "  8. Half Plate (15 + DEX max 2) 9. Ring Mail (14)\n";
        std::cout << " 10. Chain Mail (16)            11. Splint (17)\n";
        std::cout << " 12. Plate (18)\n";
        std::cout << "Enter choice: ";
        if (std::cin >> choice && choice >= 1 && choice <= 12) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 12.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    char shieldChoice = 'n';
    std::cout << "Equip a Shield (+2 AC)? (y/n): ";
    std::cin >> shieldChoice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    hasShield = (shieldChoice == 'y' || shieldChoice == 'Y');

    return static_cast<ArmorType>(choice);
}

std::array<int, ABILITY_COUNT> chooseAbilityScores(std::mt19937& rng) {
    std::array<int, ABILITY_COUNT> scores{};
    const std::array<std::string, ABILITY_COUNT> statNames = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };
    int method = 0;
    while (true) {
        std::cout << "\nChoose Ability Score Generation Method:\n";
        std::cout << " 1. Roll 4d6 (Drop Lowest)\n";
        std::cout << " 2. Standard Array (15, 14, 13, 12, 10, 8)\n";
        std::cout << " 3. Manual Input (Enter base scores 3-18)\n";
        std::cout << "Enter choice (1-3): ";
        if (std::cin >> method && method >= 1 && method <= 3) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            break;
        }
        std::cout << "Invalid selection. Please enter 1, 2, or 3.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    if (method == 1) {
        for (int i = 0; i < ABILITY_COUNT; ++i) {
            scores[i] = roll4d6DropLowest(rng);
        }
    }
    else if (method == 2) {
        scores = { 15, 14, 13, 12, 10, 8 };
    }
    else {
        std::cout << "\nEnter base ability scores (3-18) before Background/Race bonuses:\n";
        for (int i = 0; i < ABILITY_COUNT; ++i) {
            int val = 0;
            while (true) {
                std::cout << "  " << statNames[i] << ": ";
                if (std::cin >> val && val >= 3 && val <= 18) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    scores[i] = val;
                    break;
                }
                std::cout << "  Invalid score. Please enter a number from 3 to 18.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }
    }
    return scores;
}

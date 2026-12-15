#include "Class.h"
#include "FeatDatabase.h"
#include "ItemDatabase.h"
#include "Race.h"
#include <iostream>
#include <limits>
#include <random>
#include <string>

int main() {
    // Initialize the random number generator first so both Load and Create branches can use it
    std::random_device rd;
    std::mt19937 rng(rd());

    int startChoice = 1;
    std::cout << "1. Create New Character\n2. Load Saved Character (.sav)\nEnter choice (1-2): ";
    std::cin >> startChoice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    Character hero;

    if (startChoice == 2) {
        std::string loadName;
        std::cout << "Enter saved character name (without .sav): ";
        std::getline(std::cin, loadName);

        if (!loadCharacterData(loadName + ".sav", hero, rng)) {
            std::cout << "Could not find " << loadName << ".sav!\n";
            return 1;
        }
        printSheet(hero);

        // Update options: Level Up, Add Items, or Add Feats / Epic Boons
        int updateChoice = 0;
        std::cout << "\nUpdate Options:\n"
            << "1. Level Up (+1 Level)\n"
            << "2. Add Items / Weapons\n"
            << "3. Add Feats / Epic Boons\n"
            << "4. Re-print / Export Only\n"
            << "Choice: ";
        std::cin >> updateChoice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (updateChoice == 1) {
            levelUp(hero, rng);
        }
        else if (updateChoice == 2) {
            ItemDatabase::openEquipmentMenu(hero);
        }
        else if (updateChoice == 3) {
            FeatDatabase::openFeatMenu(hero);
        }
        printSheet(hero);
    }
    else {
        // Create a brand-new character
        std::string name;
        std::cout << "Enter character name: ";
        std::getline(std::cin, name);

        CharacterRace selectedRace = chooseRace();
        CharacterClass selectedClass = chooseClass();
        std::string selectedSubclass = chooseSubclass(selectedClass);
        CharacterBackground selectedBg = chooseBackground();
        int selectedLevel = chooseLevel();

        bool equipShield = false;
        ArmorType selectedArmor = chooseArmor(equipShield);

        hero = createCharacter(
            name, selectedRace, selectedClass, selectedSubclass, selectedBg, selectedLevel, selectedArmor, equipShield, rng
        );

        printSheet(hero);
    }

    // Export both the printable .txt sheet and the reloadable .sav file
    char saveChoice = 'y';
    std::cout << "\nSave character sheet to a printable .txt file (and .sav)? (y/n): ";
    std::cin >> saveChoice;
    if (saveChoice == 'y' || saveChoice == 'Y') {
        saveSheetToFile(hero);
    }

    return 0;
}

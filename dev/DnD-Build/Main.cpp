// DnD-Build.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "Class.h"
#include "Race.h"
#include <iostream>
#include <random>
#include <string>

int main() {
    // Obtain a hardware-based random seed and initialize the Mersenne Twister RNG engine
    std::random_device rd;
    std::mt19937 rng(rd());

    // Prompt the user for the character's name (using getline to allow spaces in the name)
    std::string name;
    std::cout << "Enter character name: ";
    std::getline(std::cin, name);

    // Run interactive selection menus to gather the character's core build choices
    CharacterRace selectedRace = chooseRace();
    CharacterClass selectedClass = chooseClass();
    std::string selectedSubclass = chooseSubclass(selectedClass); // Subclass options depend on chosen class
    CharacterBackground selectedBg = chooseBackground();
    int selectedLevel = chooseLevel();

    // Initialize shield flag (passed by reference into chooseArmor to be updated) and select armor
    bool equipShield = false;
    ArmorType selectedArmor = chooseArmor(equipShield);

    // Assemble the complete Character object using all user selections and the RNG engine
    Character hero = createCharacter(
        name, selectedRace, selectedClass, selectedSubclass, selectedBg, selectedLevel, selectedArmor, equipShield, rng
    );

    // Output the formatted character sheet to the console
    printSheet(hero);

    // Ask the user if they want to export the character sheet to a text file
    char saveChoice = 'y';
    std::cout << "\nSave character sheet to a printable .txt file? (y/n): ";
    std::cin >> saveChoice;

    // Save the sheet if the user enters 'y' or 'Y'
    if (saveChoice == 'y' || saveChoice == 'Y') {
        saveSheetToFile(hero);
    }

    // End the program and return 0 to indicate successful execution
    return 0;
}

// Template helper function to randomly select `count` unique items from a vector of any type `T`
template <typename T>
std::vector<T> pickRandomItems(std::vector<T> pool, size_t count, std::mt19937& rng) {
    // Return an empty vector immediately if there are no items to pick from or 0 items requested
    if (pool.empty() || count == 0) return {};

    // Randomly reorder the copy of the pool using the provided RNG engine
    std::shuffle(pool.begin(), pool.end(), rng);

    // Trim the shuffled vector down to the requested number of items (if fewer than the total pool size)
    if (count < pool.size()) {
        pool.resize(count);
    }

    // Return the randomized subset of items
    return pool;
}
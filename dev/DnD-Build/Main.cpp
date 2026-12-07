// DnD-Build.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "Class.h"
#include "Race.h"
#include <iostream>
#include <random>
#include <string>

int main() {
    std::random_device rd;
    std::mt19937 rng(rd());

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

    Character hero = createCharacter(
        name, selectedRace, selectedClass, selectedSubclass, selectedBg, selectedLevel, selectedArmor, equipShield, rng
    );

    printSheet(hero);

    char saveChoice = 'y';
    std::cout << "\nSave character sheet to a printable .txt file? (y/n): ";
    std::cin >> saveChoice;
    if (saveChoice == 'y' || saveChoice == 'Y') {
        saveSheetToFile(hero);
    }

    return 0;
}

// Helper to randomly pick `count` unique items from a pool
template <typename T>
std::vector<T> pickRandomItems(std::vector<T> pool, size_t count, std::mt19937& rng) {
    if (pool.empty() || count == 0) return {};
    std::shuffle(pool.begin(), pool.end(), rng);
    if (count < pool.size()) {
        pool.resize(count);
    }
    return pool;
}
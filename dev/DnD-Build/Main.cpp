// DnD-Build.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include "Class.h"
#include "Race.h"
#include <algorithm>
#include <iostream>
#include <limits>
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
        name,
        selectedRace,
        selectedClass,
        selectedSubclass,
        selectedBg,
        selectedLevel,
        selectedArmor,
        equipShield,
        rng
    );

    printSheet(hero);

    // Interactive Level-Up & 2024 ASI Milestone Loop
    while (hero.level < 20) {
        char lvlChoice = 'n';
        std::cout << "\nLevel up " << hero.name << " to Level " << (hero.level + 1) << "? (y/n): ";
        std::cin >> lvlChoice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (lvlChoice != 'y' && lvlChoice != 'Y') {
            break;
        }

        levelUp(hero, rng);

        // Check for 2024 ASI / Feat milestones (Standard + Fighter L6/L14 + Rogue L10)
        bool isStandardASI = (hero.level == 4 || hero.level == 8 || hero.level == 12 || hero.level == 16);
        bool isFighterASI = (hero.charClass == CharacterClass::Fighter && (hero.level == 6 || hero.level == 14));
        bool isRogueASI = (hero.charClass == CharacterClass::Rogue && hero.level == 10);
        bool isEpicBoon = (hero.level == 19);

        if (isStandardASI || isFighterASI || isRogueASI || isEpicBoon) {
            int maxCap = isEpicBoon ? 30 : 20;
            std::cout << "\n*** " << (isEpicBoon ? "EPIC BOON (+1 Stat, max 30)" : "ABILITY SCORE IMPROVEMENT (+2 Stat, max 20)") << " ***\n";
            std::cout << "Choose an Ability Score to increase:\n";
            std::cout << " 1. STR (" << hero.scores[STR] << ")\n";
            std::cout << " 2. DEX (" << hero.scores[DEX] << ")\n";
            std::cout << " 3. CON (" << hero.scores[CON] << ")\n";
            std::cout << " 4. INT (" << hero.scores[INT] << ")\n";
            std::cout << " 5. WIS (" << hero.scores[WIS] << ")\n";
            std::cout << " 6. CHA (" << hero.scores[CHA] << ")\n";

            int statChoice = 0;
            while (true) {
                std::cout << "Enter choice (1-6): ";
                if (std::cin >> statChoice && statChoice >= 1 && statChoice <= 6) {
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    int idx = statChoice - 1;
                    int boost = isEpicBoon ? 1 : 2;
                    int oldConMod = getModifier(hero.scores[CON]);

                    hero.scores[idx] = std::min(maxCap, hero.scores[idx] + boost);

                    // Retroactively add HP if CON modifier increased
                    int newConMod = getModifier(hero.scores[CON]);
                    if (newConMod > oldConMod) {
                        hero.hp += (newConMod - oldConMod) * hero.level;
                    }

                    // Recalculate AC, Initiative, and Combat Actions with new modifier
                    hero.armorClass = calculateAC(hero);
                    hero.initiativeBonus = getModifier(hero.scores[DEX]);
                    if (std::find(hero.originFeats.begin(), hero.originFeats.end(), OriginFeat::Alert) != hero.originFeats.end()) {
                        hero.initiativeBonus += CombatSystem::getProficiencyBonus(hero.level);
                    }

                    hero.actions = CombatSystem::buildActionList(
                        hero.level,
                        hero.scores,
                        hero.spellcastingAbility,
                        hero.equippedWeapons,
                        hero.proficientWeapons,
                        hero.masteredWeapons,
                        hero.preparedSpells
                    );
                    break;
                }
                std::cout << "Invalid selection. Please enter a number from 1 to 6.\n";
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
        }

        printSheet(hero);
    }

    char saveChoice = 'y';
    std::cout << "\nSave character sheet to a printable .txt file? (y/n): ";
    std::cin >> saveChoice;
    if (saveChoice == 'y' || saveChoice == 'Y') {
        saveSheetToFile(hero);
    }

    return 0;
}
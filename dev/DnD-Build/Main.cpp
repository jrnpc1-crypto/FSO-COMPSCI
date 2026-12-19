#include "Class.h"
#include "FeatDatabase.h"
#include "InputHelper.h"
#include "ItemDatabase.h"
#include "Race.h"
#include "SpellDatabase.h"
#include <filesystem>
#include <iostream>
#include <random>
#include <string>
#include <vector>

namespace fs = std::filesystem;

// Interactive multi-step editor loop for loaded or newly created characters
void runCharacterEditorLoop(Character& hero, std::mt19937& rng) {
    while (true) {
        std::cout << "\n========================================================\n";
        std::cout << "     CHARACTER EDITOR: " << hero.name << " (Level " << hero.level << " " << getClassName(hero.charClass);
        if (hero.isMulticlass) {
            std::cout << " / Level " << hero.secondLevel << " " << getClassName(hero.secondClass);
        }
        std::cout << ")\n";
        std::cout << "========================================================\n";
        std::cout << "  1. Level Up Primary Class (+1 " << getClassName(hero.charClass) << ")\n";
        std::cout << "  2. Add / Level Up Multiclass (+1 Secondary Class)\n";
        std::cout << "  3. Edit Hit Points (HP)\n";
        std::cout << "  4. Change Armor / Shield\n";
        std::cout << "  5. Add Items / Weapons (2024 Catalog & Custom)\n";
        std::cout << "  6. Remove an Item from Inventory\n";
        std::cout << "  7. Add Feats / Epic Boons\n";
        std::cout << "  8. Edit Spellbook / Add Custom Spells\n";
        std::cout << "  9. Remove a Prepared Spell\n";

        bool isWarlock = (hero.charClass == CharacterClass::Warlock || (hero.isMulticlass && hero.secondClass == CharacterClass::Warlock));
        if (isWarlock) {
            std::cout << " 10. Manage Warlock Eldritch Invocations\n";
            std::cout << " 11. Preview Updated Character Sheet\n";
            std::cout << " 12. Finish Editing & Proceed to Save\n";
        }
        else {
            std::cout << " 10. Preview Updated Character Sheet\n";
            std::cout << " 11. Finish Editing & Proceed to Save\n";
        }

        int maxOption = isWarlock ? 12 : 11;
        int updateChoice = InputHelper::getValidatedInt("Enter choice (1-" + std::to_string(maxOption) + "): ", 1, maxOption);

        if (updateChoice == maxOption) break;

        if (updateChoice == 1) {
            levelUp(hero, rng);
            ItemDatabase::applyMagicItemEffects(hero);
        }
        else if (updateChoice == 2) {
            addOrLevelMulticlass(hero, rng);
            ItemDatabase::applyMagicItemEffects(hero);
        }
        else if (updateChoice == 3) {
            std::cout << "Current HP: " << hero.hp << "\n";
            hero.hp = InputHelper::getValidatedInt("Enter new HP (0-9999): ", 0, 9999);
            std::cout << "Updated HP to " << hero.hp << ".\n";
        }
        else if (updateChoice == 4) {
            bool shield = false;
            hero.armor = chooseArmor(shield);
            hero.hasShield = shield;
            ItemDatabase::applyMagicItemEffects(hero);
            std::cout << "Updated Armor Class to " << hero.armorClass << ".\n";
        }
        else if (updateChoice == 5) {
            ItemDatabase::openEquipmentMenu(hero);
        }
        else if (updateChoice == 6) {
            if (hero.inventory.empty()) {
                std::cout << "Inventory is currently empty.\n";
                continue;
            }
            std::cout << "\n--- Select Item to Remove ---\n";
            for (size_t i = 0; i < hero.inventory.size(); ++i) {
                std::cout << " " << (i + 1) << ". " << hero.inventory[i] << "\n";
            }
            int idx = InputHelper::getValidatedInt(
                "Enter item number (1-" + std::to_string(hero.inventory.size()) + ", or 0 to cancel): ",
                0, static_cast<int>(hero.inventory.size())
            );
            if (idx == 0) continue;

            std::string removed = hero.inventory[idx - 1];
            hero.inventory.erase(hero.inventory.begin() + (idx - 1));

            for (size_t w = 0; w < hero.equippedWeapons.size(); ++w) {
                if (removed.find(hero.equippedWeapons[w].name) == 0) {
                    hero.equippedWeapons.erase(hero.equippedWeapons.begin() + w);
                    break;
                }
            }

            ItemDatabase::applyMagicItemEffects(hero);
            hero.actions = CombatSystem::buildActionList(
                hero.level + (hero.isMulticlass ? hero.secondLevel : 0),
                hero.scores, hero.spellcastingAbility,
                hero.equippedWeapons, hero.proficientWeapons, hero.masteredWeapons, hero.preparedSpells
            );
            std::cout << "Removed: " << removed << "\n";
        }
        else if (updateChoice == 7) {
            FeatDatabase::openFeatMenu(hero);
            ItemDatabase::applyMagicItemEffects(hero);
        }
        else if (updateChoice == 8) {
            SpellDatabase::openSpellbookMenu(hero);
        }
        else if (updateChoice == 9) {
            if (hero.preparedSpells.empty()) {
                std::cout << "Spellbook is currently empty.\n";
                continue;
            }
            std::cout << "\n--- Select Spell to Remove ---\n";
            for (size_t i = 0; i < hero.preparedSpells.size(); ++i) {
                std::cout << " " << (i + 1) << ". " << hero.preparedSpells[i].name
                    << " (Level " << hero.preparedSpells[i].level << ")\n";
            }
            int idx = InputHelper::getValidatedInt(
                "Enter spell number (1-" + std::to_string(hero.preparedSpells.size()) + ", or 0 to cancel): ",
                0, static_cast<int>(hero.preparedSpells.size())
            );
            if (idx == 0) continue;

            std::string removedSpell = hero.preparedSpells[idx - 1].name;
            hero.preparedSpells.erase(hero.preparedSpells.begin() + (idx - 1));
            hero.actions = CombatSystem::buildActionList(
                hero.level + (hero.isMulticlass ? hero.secondLevel : 0),
                hero.scores, hero.spellcastingAbility,
                hero.equippedWeapons, hero.proficientWeapons, hero.masteredWeapons, hero.preparedSpells
            );
            std::cout << "Removed spell: " << removedSpell << "\n";
        }
        else if (isWarlock && updateChoice == 10) {
            SpellDatabase::openInvocationMenu(hero);
        }
        else {
            printSheet(hero);
        }
    }
}

// Scans the current folder for ".sav" files and lets the user pick one (or type a filename)
bool promptAndLoadSaveFile(Character& hero, std::mt19937& rng) {
    std::vector<std::string> savFiles;
    for (const auto& entry : fs::directory_iterator(fs::current_path())) {
        if (entry.is_regular_file() && entry.path().extension() == ".sav") {
            savFiles.push_back(entry.path().filename().string());
        }
    }

    std::string chosenFile;
    if (!savFiles.empty()) {
        std::cout << "\n--- Available Saved Characters (.sav) ---\n";
        for (size_t i = 0; i < savFiles.size(); ++i) {
            std::cout << " " << (i + 1) << ". " << savFiles[i] << "\n";
        }
        std::cout << " " << (savFiles.size() + 1) << ". Enter custom filename\n";
        std::cout << " 0. Cancel\n";

        int pick = InputHelper::getValidatedInt(
            "Select a save file (0-" + std::to_string(savFiles.size() + 1) + "): ",
            0, static_cast<int>(savFiles.size() + 1)
        );
        if (pick == 0) return false;
        if (pick <= static_cast<int>(savFiles.size())) {
            chosenFile = savFiles[pick - 1];
        }
    }

    if (chosenFile.empty()) {
        std::cout << "\nEnter .sav filename (e.g., Aelar.sav): ";
        std::getline(std::cin, chosenFile);
        if (chosenFile.empty()) return false;
        if (chosenFile.find(".sav") == std::string::npos) {
            chosenFile += ".sav";
        }
    }

    if (loadCharacterData(chosenFile, hero, rng)) {
        std::cout << "Successfully loaded " << hero.name << " from " << chosenFile << "!\n";
        return true;
    }

    std::cout << "Error: Could not open or load '" << chosenFile << "'.\n";
    return false;
}

int main() {
    std::random_device rd;
    std::mt19937 rng(rd());

    while (true) {
        std::cout << "\n========================================================\n";
        std::cout << "         D&D 5e (2024) CHARACTER BUILDER\n";
        std::cout << "========================================================\n";
        std::cout << "  1. Create Custom Character\n";
        std::cout << "  2. Quick Random Character (Choose Class Only)\n";
        std::cout << "  3. Load & Edit Saved Character (.sav)\n";
        std::cout << "  4. Exit\n";

        int startChoice = InputHelper::getValidatedInt("Enter choice (1-4): ", 1, 4);
        if (startChoice == 4) {
            std::cout << "Goodbye!\n";
            break;
        }

        Character hero;
        if (startChoice == 1) {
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
        }
        else if (startChoice == 2) {
            CharacterClass selectedClass = chooseClass();
            hero = createQuickRandomCharacter(selectedClass, rng);
        }
        else if (startChoice == 3) {
            if (!promptAndLoadSaveFile(hero, rng)) {
                continue;
            }
            printSheet(hero);
            runCharacterEditorLoop(hero, rng);
        }
        printSheet(hero);
        char saveChoice = 'y';
        std::cout << "\nSave character sheet (.txt) and save data (.sav)? (y/n): ";
        std::cin >> saveChoice;
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        if (saveChoice == 'y' || saveChoice == 'Y') {
            saveSheetToFile(hero);
            // Verify that the .sav file was created on disk
            std::string expectedSav = hero.name.empty() ? "CharacterSheet.sav" : (hero.name + ".sav");
            if (fs::exists(expectedSav)) {
                std::cout << "[Verified] Save file created: " << fs::absolute(expectedSav).string() << "\n";
            }
            else {
                std::cout << "[Warning] Could not verify save file: " << expectedSav << "\n";
            }
        }
    }
    return 0;
}
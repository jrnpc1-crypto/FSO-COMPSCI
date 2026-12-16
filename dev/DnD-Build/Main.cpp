#include "Class.h"
#include "FeatDatabase.h"
#include "ItemDatabase.h"
#include "Race.h"
#include "SpellDatabase.h"
#include <iostream>
#include <limits>
#include <random>
#include <string>

// Interactive multi-step editor loop for loaded ".sav" characters
void runCharacterEditorLoop(Character& hero, std::mt19937& rng) {
    int updateChoice = 0;
    SpellDatabase::openInvocationMenu(hero);

    while (true) {
        std::cout << "\n========================================================\n";
        std::cout << "     CHARACTER EDITOR: " << hero.name << " (Level " << hero.level << " " << getClassName(hero.charClass) << ")\n";
        std::cout << "========================================================\n";
        std::cout << " 1. Level Up (+1 Level)\n";
        std::cout << " 2. Edit Hit Points (HP)\n";
        std::cout << " 3. Change Armor / Shield\n";
        std::cout << " 4. Add Items / Weapons (2024 Catalog & Custom)\n";
        std::cout << " 5. Remove an Item from Inventory\n";
        std::cout << " 6. Add Feats / Epic Boons\n";
        std::cout << " 7. Edit Spellbook / Add Custom Spells\n";
        std::cout << " 8. Remove a Prepared Spell\n";
        std::cout << " 9. Preview Updated Character Sheet\n";
        std::cout << "10. Finish Editing & Proceed to Save\n";
        std::cout << "Enter choice (1-10): ";

        if (!(std::cin >> updateChoice) || updateChoice < 1 || updateChoice > 10) {
            std::cout << "Invalid selection. Please enter a number from 1 to 10.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (updateChoice == 10) break;

        if (updateChoice == 1) {
            // Level up by 1 and re-apply any magic item AC/stat effects
            levelUp(hero, rng);
            ItemDatabase::applyMagicItemEffects(hero);
        }
        else if (updateChoice == 2) {
            // Manually set new HP (for healing, damage, or manual adjustments)
            int newHp = hero.hp;
            std::cout << "Current HP: " << hero.hp << " | Enter new HP: ";
            if (std::cin >> newHp && newHp >= 0) {
                hero.hp = newHp;
                std::cout << "Updated HP to " << hero.hp << ".\n";
            }
            else {
                std::cout << "Invalid HP value.\n";
                std::cin.clear();
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else if (updateChoice == 3) {
            // Re-select armor & shield and recalculate AC with magic items
            bool shield = false;
            hero.armor = chooseArmor(shield);
            hero.hasShield = shield;
            ItemDatabase::applyMagicItemEffects(hero);
            std::cout << "Updated Armor Class to " << hero.armorClass << ".\n";
        }
        else if (updateChoice == 4) {
            // Open full 2024 weapon/gear/magic item catalog & custom creator
            ItemDatabase::openEquipmentMenu(hero);
        }
        else if (updateChoice == 5) {
            // Remove an item by number from hero.inventory (and unequip if it was a weapon)
            if (hero.inventory.empty()) {
                std::cout << "Inventory is currently empty.\n";
                continue;
            }
            std::cout << "\n--- Select Item to Remove ---\n";
            for (size_t i = 0; i < hero.inventory.size(); ++i) {
                std::cout << " " << (i + 1) << ". " << hero.inventory[i] << "\n";
            }
            std::cout << "Enter item number (1-" << hero.inventory.size() << ", or 0 to cancel): ";

            size_t idx = 0;
            if (std::cin >> idx && idx >= 1 && idx <= hero.inventory.size()) {
                std::string removed = hero.inventory[idx - 1];
                hero.inventory.erase(hero.inventory.begin() + (idx - 1));

                // Also remove from equippedWeapons if a matching weapon was removed
                for (size_t w = 0; w < hero.equippedWeapons.size(); ++w) {
                    if (removed.find(hero.equippedWeapons[w].name) == 0) {
                        hero.equippedWeapons.erase(hero.equippedWeapons.begin() + w);
                        break;
                    }
                }

                ItemDatabase::applyMagicItemEffects(hero);
                hero.actions = CombatSystem::buildActionList(
                    hero.level, hero.scores, hero.spellcastingAbility,
                    hero.equippedWeapons, hero.proficientWeapons, hero.masteredWeapons, hero.preparedSpells
                );
                std::cout << "Removed: " << removed << "\n";
            }
            else {
                std::cin.clear();
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else if (updateChoice == 6) {
            // Open 2024 Feats & Epic Boons menu
            FeatDatabase::openFeatMenu(hero);
            ItemDatabase::applyMagicItemEffects(hero);
        }
        else if (updateChoice == 7) {
            // Open 2024 Spellbook & custom spell menu
            SpellDatabase::openSpellbookMenu(hero);
        }
        else if (updateChoice == 8) {
            // Remove a prepared spell by number from hero.preparedSpells
            if (hero.preparedSpells.empty()) {
                std::cout << "Spellbook is currently empty.\n";
                continue;
            }
            std::cout << "\n--- Select Spell to Remove ---\n";
            for (size_t i = 0; i < hero.preparedSpells.size(); ++i) {
                std::cout << " " << (i + 1) << ". " << hero.preparedSpells[i].name
                    << " (Level " << hero.preparedSpells[i].level << ")\n";
            }
            std::cout << "Enter spell number (1-" << hero.preparedSpells.size() << ", or 0 to cancel): ";

            size_t idx = 0;
            if (std::cin >> idx && idx >= 1 && idx <= hero.preparedSpells.size()) {
                std::string removedSpell = hero.preparedSpells[idx - 1].name;
                hero.preparedSpells.erase(hero.preparedSpells.begin() + (idx - 1));
                hero.actions = CombatSystem::buildActionList(
                    hero.level, hero.scores, hero.spellcastingAbility,
                    hero.equippedWeapons, hero.proficientWeapons, hero.masteredWeapons, hero.preparedSpells
                );
                std::cout << "Removed spell: " << removedSpell << "\n";
            }
            else {
                std::cin.clear();
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        else if (updateChoice == 9) {
            // Preview the sheet mid-session without exiting the editor
            printSheet(hero);
        }
    }
}

int main() {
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

        // Show loaded sheet, then enter the multi-step interactive editor loop
        printSheet(hero);
        runCharacterEditorLoop(hero, rng);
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

    // Export both the printable .txt sheet and the updated .sav file
    char saveChoice = 'y';
    std::cout << "\nSave character sheet to a printable .txt file (and .sav)? (y/n): ";
    std::cin >> saveChoice;
    if (saveChoice == 'y' || saveChoice == 'Y') {
        saveSheetToFile(hero);
    }

    return 0;
}


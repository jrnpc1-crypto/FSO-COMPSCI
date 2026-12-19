#include "Class.h"
#include "FeatDatabase.h"
#include "InputHelper.h"
#include "ItemDatabase.h"
#include "Race.h"
#include "SpellDatabase.h"
#include <iostream>
#include <random>
#include <string>
#include <vector>

// Interactive multi-step editor loop for loaded ".sav" characters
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
            // Level up primary class by 1 and re-apply magic item effects
            levelUp(hero, rng);
            ItemDatabase::applyMagicItemEffects(hero);
        }
        else if (updateChoice == 2) {
            // Add or advance secondary class by 1 and re-apply magic item effects
            addOrLevelMulticlass(hero, rng);
            ItemDatabase::applyMagicItemEffects(hero);
        }
        else if (updateChoice == 3) {
            // Manually set new HP (validated 0 to 9999)
            std::cout << "Current HP: " << hero.hp << "\n";
            hero.hp = InputHelper::getValidatedInt("Enter new HP (0-9999): ", 0, 9999);
            std::cout << "Updated HP to " << hero.hp << ".\n";
        }
        else if (updateChoice == 4) {
            // Re-select armor & shield and recalculate AC with magic items
            bool shield = false;
            hero.armor = chooseArmor(shield);
            hero.hasShield = shield;
            ItemDatabase::applyMagicItemEffects(hero);
            std::cout << "Updated Armor Class to " << hero.armorClass << ".\n";
        }
        else if (updateChoice == 5) {
            // Open full 2024 weapon/gear/magic item catalog & custom creator
            ItemDatabase::openEquipmentMenu(hero);
        }
        else if (updateChoice == 6) {
            // Remove an item by number from hero.inventory (and unequip if it was a weapon)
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
            // Open 2024 Feats & Epic Boons menu
            FeatDatabase::openFeatMenu(hero);
            ItemDatabase::applyMagicItemEffects(hero);
        }
        else if (updateChoice == 8) {
            // Open 2024 Spellbook & custom spell menu
            SpellDatabase::openSpellbookMenu(hero);
        }
        else if (updateChoice == 9) {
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
            // Open Warlock Eldritch Invocations selector
            SpellDatabase::openInvocationMenu(hero);
        }
        else {
            // Preview the sheet mid-session without exiting the editor
            printSheet(hero);
        }
    }
}

// Interactive multi-step editor loop for loaded ".sav" characters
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

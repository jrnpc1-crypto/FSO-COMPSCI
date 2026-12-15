#include "SpellDatabase.h"
#include <algorithm>
#include <iostream>
#include <limits>

// Returns a comprehensive D&D 2024 PHB Spellbook catalog (Cantrips through Level 9)
const std::vector<Spell>& SpellDatabase::getAllSpells() {
    static const std::vector<Spell> spells = {
        // --- Cantrips (Level 0) ---
        { "Acid Splash",0, ActionEconomy::Action,      false, SpellAbility::DEX,  "1d6",  "Acid",      false },
        { "Chill Touch",0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d10", "Necrotic",  false },
        { "Eldritch Blast",     0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d10", "Force",     false },
        { "Fire Bolt",  0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d10", "Fire",      false },
        { "Guidance",   0, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   true },
        { "Light",      0, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   false },
        { "Mage Hand",  0, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   false },
        { "Mind Sliver",0, ActionEconomy::Action,      false, SpellAbility::INT,  "1d6",  "Psychic",   false },
        { "Minor Illusion",     0, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   false },
        { "Poison Spray",       0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d12", "Poison",    false },
        { "Prestidigitation",   0, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   false },
        { "Produce Flame",      0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d8",  "Fire",      false },
        { "Ray of Frost",       0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d8",  "Cold",      false },
        { "Sacred Flame",       0, ActionEconomy::Action,      false, SpellAbility::DEX,  "1d8",  "Radiant",   false },
        { "Shillelagh", 0, ActionEconomy::BonusAction, false, SpellAbility::NONE, "1d8",  "Force",     false },
        { "Sorcerous Burst",    0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d8",  "Elemental", false },
        { "Starry Wisp",0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d8",  "Radiant",   false },
        { "Thaumaturgy",0, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   false },
        { "Toll the Dead",      0, ActionEconomy::Action,      false, SpellAbility::WIS,  "1d8",  "Necrotic",  false },
        { "Vicious Mockery",    0, ActionEconomy::Action,      false, SpellAbility::WIS,  "1d6",  "Psychic",   false },

        // --- Level 1 Spells ---
        { "Bless",      1, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      true },
        { "Burning Hands",      1, ActionEconomy::Action,      false, SpellAbility::DEX,  "3d6",  "Fire",      false },
        { "Charm Person",       1, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control",   false },
        { "Chromatic Orb",      1, ActionEconomy::Action,      true,  SpellAbility::NONE, "3d8",  "Elemental", false },
        { "Cure Wounds",1, ActionEconomy::Action,      false, SpellAbility::NONE, "2d8",  "Healing",   false },
        { "Detect Magic",       1, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   true },
        { "Dissonant Whispers", 1, ActionEconomy::Action,      false, SpellAbility::WIS,  "3d6",  "Psychic",   false },
        { "Divine Smite",       1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "2d8",  "Radiant",   false },
        { "Faerie Fire",1, ActionEconomy::Action,      false, SpellAbility::DEX,  "",     "Control",   true },
        { "Feather Fall",       1, ActionEconomy::Reaction,    false, SpellAbility::NONE, "",     "Utility",   false },
        { "Guiding Bolt",       1, ActionEconomy::Action,      true,  SpellAbility::NONE, "4d6",  "Radiant",   false },
        { "Healing Word",       1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "2d4",  "Healing",   false },
        { "Hellish Rebuke",     1, ActionEconomy::Reaction,    false, SpellAbility::DEX,  "2d10", "Fire",      false },
        { "Hex",1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "1d6",  "Necrotic",  true },
        { "Hunter's Mark",      1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "1d6",  "Force",     true },
        { "Ice Knife",  1, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d10", "Piercing",  false },
        { "Mage Armor", 1, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      false },
        { "Magic Missile",      1, ActionEconomy::Action,      false, SpellAbility::NONE, "3d4+3","Force",     false },
        { "Shield",     1, ActionEconomy::Reaction,    false, SpellAbility::NONE, "",     "+5 AC",     false },
        { "Thunderwave",1, ActionEconomy::Action,      false, SpellAbility::CON,  "2d8",  "Thunder",   false },

        // --- Level 2 Spells ---
        { "Aid",2, ActionEconomy::Action,      false, SpellAbility::NONE, "+5 HP","Buff",      false },
        { "Darkness",   2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Control",   true },
        { "Enhance Ability",    2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      true },
        { "Hold Person",2, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control",   true },
        { "Invisibility",       2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      true },
        { "Lesser Restoration", 2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",     "Healing",   false },
        { "Misty Step", 2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",     "Utility",   false },
        { "Moonbeam",   2, ActionEconomy::Action,      false, SpellAbility::CON,  "2d10", "Radiant",   true },
        { "Pass without Trace", 2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      true },
        { "Scorching Ray",      2, ActionEconomy::Action,      true,  SpellAbility::NONE, "6d6",  "Fire",      false },
        { "Shatter",    2, ActionEconomy::Action,      false, SpellAbility::CON,  "3d8",  "Thunder",   false },
        { "Spiritual Weapon",   2, ActionEconomy::BonusAction, true,  SpellAbility::NONE, "1d8",  "Force",     true },
        { "Suggestion", 2, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control",   true },
        { "Web",2, ActionEconomy::Action,      false, SpellAbility::DEX,  "",     "Control",   true },

        // --- Level 3 Spells ---
        { "Animate Dead",       3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Summon",    false },
        { "Call Lightning",     3, ActionEconomy::Action,      false, SpellAbility::DEX,  "3d10", "Lightning", true },
        { "Counterspell",       3, ActionEconomy::Reaction,    false, SpellAbility::CON,  "",     "Control",   false },
        { "Dispel Magic",       3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   false },
        { "Fear",       3, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control",   true },
        { "Fireball",   3, ActionEconomy::Action,      false, SpellAbility::DEX,  "8d6",  "Fire",      false },
        { "Fly",3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      true },
        { "Haste",      3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      true },
        { "Hunger of Hadar",    3, ActionEconomy::Action,      false, SpellAbility::DEX,  "2d6",  "Cold",      true },
        { "Hypnotic Pattern",   3, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control",   true },
        { "Lightning Bolt",     3, ActionEconomy::Action,      false, SpellAbility::DEX,  "8d6",  "Lightning", false },
        { "Mass Healing Word",  3, ActionEconomy::BonusAction, false, SpellAbility::NONE, "2d4",  "Healing",   false },
        { "Revivify",   3, ActionEconomy::Action,      false, SpellAbility::NONE, "1 HP", "Healing",   false },
        { "Spirit Guardians",   3, ActionEconomy::Action,      false, SpellAbility::WIS,  "3d8",  "Radiant",   true },

        // --- Level 4 Spells ---
        { "Banishment", 4, ActionEconomy::Action,      false, SpellAbility::CHA,  "",     "Control",   true },
        { "Dimension Door",     4, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   false },
        { "Greater Invisibility",4,ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      true },
        { "Ice Storm",  4, ActionEconomy::Action,      false, SpellAbility::DEX,  "2d8+4d6","Bludgeoning",false },
        { "Polymorph",  4, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control",   true },
        { "Shadow of Moil",     4, ActionEconomy::Action,      false, SpellAbility::NONE, "2d8",  "Necrotic",  true },
        { "Wall of Fire",       4, ActionEconomy::Action,      false, SpellAbility::DEX,  "5d8",  "Fire",      true },

        // --- Level 5 Spells ---
        { "Animate Objects",    5, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Summon",    true },
        { "Cone of Cold",       5, ActionEconomy::Action,      false, SpellAbility::CON,  "8d8",  "Cold",      false },
        { "Flame Strike",       5, ActionEconomy::Action,      false, SpellAbility::DEX,  "10d6", "Fire",      false },
        { "Greater Restoration",5, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Healing",   false },
        { "Hold Monster",       5, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control",   true },
        { "Mass Cure Wounds",   5, ActionEconomy::Action,      false, SpellAbility::NONE, "5d8",  "Healing",   false },
        { "Synaptic Static",    5, ActionEconomy::Action,      false, SpellAbility::INT,  "8d6",  "Psychic",   false },
        { "Wall of Force",      5, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Control",   true },
        // --- Level 6 Spells ---
        { "Chain Lightning",    6, ActionEconomy::Action,      false, SpellAbility::DEX,  "10d8", "Lightning", false },
        { "Disintegrate",       6, ActionEconomy::Action,      false, SpellAbility::DEX,  "10d6+40","Force",   false },
        { "Globe of Invulnerability",6,ActionEconomy::Action,  false, SpellAbility::NONE, "",     "Buff",      true },
        { "Heal",       6, ActionEconomy::Action,      false, SpellAbility::NONE, "70",   "Healing",   false },
        { "Heroes' Feast",      6, ActionEconomy::Action,      false, SpellAbility::NONE, "2d10", "Buff",      false },
        { "Sunbeam",    6, ActionEconomy::Action,      false, SpellAbility::CON,  "6d8",  "Radiant",   true },
        // --- Level 7 Spells ---
        { "Crown of Stars",     7, ActionEconomy::Action,      true,  SpellAbility::NONE, "4d12", "Radiant",   false },
        { "Finger of Death",    7, ActionEconomy::Action,      false, SpellAbility::CON,  "7d8+30","Necrotic", false },
        { "Fire Storm", 7, ActionEconomy::Action,      false, SpellAbility::DEX,  "7d10", "Fire",      false },
        { "Forcecage",  7, ActionEconomy::Action,      false, SpellAbility::CHA,  "",     "Control",   true },
        { "Plane Shift",7, ActionEconomy::Action,      true,  SpellAbility::CHA,  "",     "Utility",   false },
        { "Reverse Gravity",    7, ActionEconomy::Action,      false, SpellAbility::DEX,  "",     "Control",   true },
        { "Teleport",   7, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   false },
        // --- Level 8 Spells ---
        { "Antimagic Field",    8, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Control",   true },
        { "Dominate Monster",   8, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control",   true },
        { "Incendiary Cloud",   8, ActionEconomy::Action,      false, SpellAbility::DEX,  "10d8", "Fire",      true },
        { "Maze",       8, ActionEconomy::Action,      false, SpellAbility::INT,  "",     "Control",   true },
        { "Mind Blank", 8, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      false },
        { "Power Word Stun",    8, ActionEconomy::Action,      false, SpellAbility::CON,  "",     "Control",   false },
        { "Sunburst",   8, ActionEconomy::Action,      false, SpellAbility::CON,  "12d6", "Radiant",   false },
        // --- Level 9 Spells ---
        { "Foresight",  9, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      false },
        { "Gate",       9, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Summon",    true },
        { "Mass Heal",  9, ActionEconomy::Action,      false, SpellAbility::NONE, "700",  "Healing",   false },
        { "Meteor Swarm",       9, ActionEconomy::Action,      false, SpellAbility::DEX,  "40d6", "Fire",      false },
        { "Power Word Kill",    9, ActionEconomy::Action,      false, SpellAbility::NONE, "100",  "Instant",   false },
        { "Shapechange",9, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",      true },
        { "Time Stop",  9, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility",   false },
        { "True Polymorph",     9, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control",   true },
        { "Wish",       9, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Reality",   false }
    };
    return spells;
}
// Main interactive Spellbook menu allowing players to hand-pick spells, clear auto-spells, or add custom spells
void SpellDatabase::openSpellbookMenu(Character& c) {
    // Ensure non-casters who pick spells get a default spellcasting ability (INT/WIS/CHA)
    if (c.spellcastingAbility == SpellAbility::NONE) {
        int statChoice = 0;
        std::cout << "\nYour class does not have a default Spellcasting Ability.\n";
        std::cout << "Choose a Spellcasting Ability for your Spellbook (1=INT, 2=WIS, 3=CHA, 0=Skip Spellbook): ";
        if (std::cin >> statChoice && statChoice >= 1 && statChoice <= 3) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            c.spellcastingAbility = (statChoice == 1) ? SpellAbility::INT
                : (statChoice == 2) ? SpellAbility::WIS
                : SpellAbility::CHA;
        }
        else {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return;
        }
    }
    int choice = 0;
    while (true) {
        std::cout << "\n========================================================\n";
        std::cout << "  D&D 2024 SPELLBOOK & CUSTOM SPELLS    \n";
        std::cout << "========================================================\n";
        std::cout << " Currently Prepared (" << c.preparedSpells.size() << " spells)\n";
        std::cout << " 0. Browse Cantrips (Level 0)\n";
        std::cout << " 1-9. Browse Spells by Spell Level (Enter 1 through 9)\n";
        std::cout << " 10. Manually Create a Custom / Homebrew Spell\n";
        std::cout << " 11. Clear Current Prepared Spells (Start Fresh)\n";
        std::cout << " 12. Finish Spellbook Selection\n";
        std::cout << "Enter choice (0-12): ";
        if (!(std::cin >> choice) || choice < 0 || choice > 12) {
            std::cout << "Invalid selection. Please enter a number from 0 to 12.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        if (choice == 12) break;
        if (choice >= 0 && choice <= 9) {
            browseSpellsByLevel(c, choice);
        }
        else if (choice == 10) {
            addCustomSpell(c);
        }
        else if (choice == 11) {
            c.preparedSpells.clear();
            std::cout << "Cleared all prepared spells.\n";
        }
    }
    refreshSpellActions(c);
}
// Filters getAllSpells() by level (0..9) and appends the chosen spell to c.preparedSpells
void SpellDatabase::browseSpellsByLevel(Character& c, int spellLevel) {
    const auto& allSpells = getAllSpells();
    std::vector<Spell> filtered;
    for (const auto& sp : allSpells) {
        if (sp.level == spellLevel) {
            filtered.push_back(sp);
        }
    }
    std::cout << "\n--- " << (spellLevel == 0 ? "Cantrips (Level 0)" : "Level " + std::to_string(spellLevel) + " Spells") << " ---\n";
    for (size_t i = 0; i < filtered.size(); ++i) {
        std::cout << " " << (i + 1) << ". " << filtered[i].name;
        if (!filtered[i].damageDice.empty()) {
            std::cout << " (" << filtered[i].damageDice << " " << filtered[i].damageType << ")";
        }
        if (filtered[i].concentration) {
            std::cout << " [Concentration]";
        }
        std::cout << "\n";
    }
    std::cout << "Enter spell number (1-" << filtered.size() << ", or 0 to cancel): ";
    size_t idx = 0;
    if (std::cin >> idx && idx >= 1 && idx <= filtered.size()) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        const Spell& chosen = filtered[idx - 1];
        // Prevent duplicate spells in preparedSpells
        bool alreadyPrepared = std::any_of(c.preparedSpells.begin(), c.preparedSpells.end(),
            [&](const Spell& s) { return s.name == chosen.name; });
        if (alreadyPrepared) {
            std::cout << chosen.name << " is already in your Spellbook!\n";
        }
        else {
            c.preparedSpells.push_back(chosen);
            std::cout << "Prepared spell: " << chosen.name << "\n";
        }
    }
    else {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
// Allows the player to manually create any custom or homebrew spell
void SpellDatabase::addCustomSpell(Character& c) {
    Spell customSp;
    int lvlChoice = 0;
    int econChoice = 1;
    int rollType = 1;
    int saveStat = 0;
    char conc = 'n';
    std::cout << "\n--- Manual Custom Spell Entry ---\n";
    std::cout << "Spell Name: ";
    std::getline(std::cin, customSp.name);
    if (customSp.name.empty()) return;
    std::cout << "Spell Level (0 = Cantrip, 1-9 = Leveled): ";
    if (std::cin >> lvlChoice && lvlChoice >= 0 && lvlChoice <= 9) {
        customSp.level = lvlChoice;
    }
    std::cout << "Casting Time (1=Action, 2=Bonus Action, 3=Reaction): ";
    if (std::cin >> econChoice && econChoice >= 1 && econChoice <= 3) {
        customSp.economy = (econChoice == 2) ? ActionEconomy::BonusAction
            : (econChoice == 3) ? ActionEconomy::Reaction
            : ActionEconomy::Action;
    }
    std::cout << "Resolution Type (1=Spell Attack Roll, 2=Saving Throw, 3=Auto/Utility): ";
    if (std::cin >> rollType && rollType == 1) {
        customSp.isAttackRoll = true;
    }
    else if (rollType == 2) {
        std::cout << "Target Save Ability (0=STR, 1=DEX, 2=CON, 3=INT, 4=WIS, 5=CHA): ";
        if (std::cin >> saveStat && saveStat >= 0 && saveStat <= 5) {
            customSp.saveAbility = static_cast<SpellAbility>(saveStat);
        }
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cout << "Damage or Healing Dice (e.g., 3d8, 8d6, or leave blank for utility): ";
    std::getline(std::cin, customSp.damageDice);
    std::cout << "Damage or Effect Type (e.g., Radiant, Force, Healing, Control): ";
    std::getline(std::cin, customSp.damageType);
    if (customSp.damageType.empty()) customSp.damageType = "Effect";
    std::cout << "Requires Concentration? (y/n): ";
    std::cin >> conc;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    customSp.concentration = (conc == 'y' || conc == 'Y');
    c.preparedSpells.push_back(customSp);
    std::cout << "Added custom spell: " << customSp.name << "\n";
}
// Sorts prepared spells by level and rebuilds CombatActions so Spell Attack/Save DC update immediately
void SpellDatabase::refreshSpellActions(Character& c) {
    std::sort(c.preparedSpells.begin(), c.preparedSpells.end(), [](const Spell& a, const Spell& b) {
        if (a.level != b.level) return a.level < b.level;
        return a.name < b.name;
        });
    c.actions = CombatSystem::buildActionList(
        c.level,
        c.scores,
        c.spellcastingAbility,
        c.equippedWeapons,
        c.proficientWeapons,
        c.masteredWeapons,
        c.preparedSpells
    );
}
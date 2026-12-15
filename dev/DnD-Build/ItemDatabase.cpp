#include "ItemDatabase.h"
#include <iostream>
#include <limits>
#include <algorithm>

// Returns all 38 official D&D 2024 PHB Simple and Martial weapons with their Weapon Masteries
const std::vector<Weapon>& ItemDatabase::getAllWeapons() {
    static const std::vector<Weapon> weapons = {
        // --- Simple Melee Weapons (10) ---
        { "Club",           false, false, false, true,  "1d4",  "Bludgeoning", WeaponMastery::Slow },
        { "Dagger",         false, false, true,  true,  "1d4",  "Piercing",    WeaponMastery::Nick },
        { "Greatclub",      false, false, false, false, "1d8",  "Bludgeoning", WeaponMastery::Push },
        { "Handaxe",        false, false, false, true,  "1d6",  "Slashing",    WeaponMastery::Vex },
        { "Javelin",        false, false, false, false, "1d6",  "Piercing",    WeaponMastery::Slow },
        { "Light Hammer",   false, false, false, true,  "1d4",  "Bludgeoning", WeaponMastery::Nick },
        { "Mace",           false, false, false, false, "1d6",  "Bludgeoning", WeaponMastery::Sap },
        { "Quarterstaff",   false, false, false, false, "1d6",  "Bludgeoning", WeaponMastery::Topple },
        { "Sickle",         false, false, false, true,  "1d4",  "Slashing",    WeaponMastery::Nick },
        { "Spear",          false, false, false, false, "1d6",  "Piercing",    WeaponMastery::Sap },

        // --- Simple Ranged Weapons (4) ---
        { "Dart",           false, true,  true,  false, "1d4",  "Piercing",    WeaponMastery::Vex },
        { "Light Crossbow", false, true,  false, false, "1d8",  "Piercing",    WeaponMastery::Slow },
        { "Shortbow",       false, true,  false, false, "1d6",  "Piercing",    WeaponMastery::Vex },
        { "Sling",          false, true,  false, false, "1d4",  "Bludgeoning", WeaponMastery::Slow },

        // --- Martial Melee Weapons (18) ---
        { "Battleaxe",      true,  false, false, false, "1d8",  "Slashing",    WeaponMastery::Topple },
        { "Flail",          true,  false, false, false, "1d8",  "Bludgeoning", WeaponMastery::Sap },
        { "Glaive",         true,  false, false, false, "1d10", "Slashing",    WeaponMastery::Graze },
        { "Greataxe",       true,  false, false, false, "1d12", "Slashing",    WeaponMastery::Cleave },
        { "Greatsword",     true,  false, false, false, "2d6",  "Slashing",    WeaponMastery::Graze },
        { "Halberd",        true,  false, false, false, "1d10", "Slashing",    WeaponMastery::Cleave },
        { "Lance",          true,  false, false, false, "1d10", "Piercing",    WeaponMastery::Topple },
        { "Longsword",      true,  false, false, false, "1d8",  "Slashing",    WeaponMastery::Sap },
        { "Maul",           true,  false, false, false, "2d6",  "Bludgeoning", WeaponMastery::Topple },
        { "Morningstar",    true,  false, false, false, "1d8",  "Piercing",    WeaponMastery::Sap },
        { "Pike",           true,  false, false, false, "1d10", "Piercing",    WeaponMastery::Push },
        { "Rapier",         true,  false, true,  false, "1d8",  "Piercing",    WeaponMastery::Vex },
        { "Scimitar",       true,  false, true,  true,  "1d6",  "Slashing",    WeaponMastery::Nick },
        { "Shortsword",     true,  false, true,  true,  "1d6",  "Piercing",    WeaponMastery::Vex },
        { "Trident",        true,  false, false, false, "1d8",  "Piercing",    WeaponMastery::Topple },
        { "War Pick",       true,  false, false, false, "1d8",  "Piercing",    WeaponMastery::Sap },
        { "Warhammer",      true,  false, false, false, "1d8",  "Bludgeoning", WeaponMastery::Push },
        { "Whip",           true,  false, true,  false, "1d4",  "Slashing",    WeaponMastery::Slow },

        // --- Martial Ranged Weapons (6) ---
        { "Blowgun",        true,  true,  false, false, "1",    "Piercing",    WeaponMastery::Vex },
        { "Hand Crossbow",  true,  true,  false, true,  "1d6",  "Piercing",    WeaponMastery::Vex },
        { "Heavy Crossbow", true,  true,  false, false, "1d10", "Piercing",    WeaponMastery::Push },
        { "Longbow",        true,  true,  false, false, "1d8",  "Piercing",    WeaponMastery::Slow },
        { "Musket",         true,  true,  false, false, "1d12", "Piercing",    WeaponMastery::Slow },
        { "Pistol",         true,  true,  false, false, "1d10", "Piercing",    WeaponMastery::Vex }
    };
    return weapons;
}

// Returns Rare, Very Rare, Legendary, and Artifact D&D 2024 DMG magic weapons
const std::vector<Weapon>& ItemDatabase::getMagicWeapons() {
    static const std::vector<Weapon> magicWeapons = {
        { "Weapon +1 (Longsword)",       true, false, false, false, "1d8+1",      "Slashing",         WeaponMastery::Sap },
        { "Weapon +2 (Greatsword)",      true, false, false, false, "2d6+2",      "Slashing",         WeaponMastery::Graze },
        { "Weapon +3 (Longbow)",         true, true,  false, false, "1d8+3",      "Piercing",         WeaponMastery::Slow },
        { "Flame Tongue (Rare)",         true, false, false, false, "1d8+2d6",    "Slashing/Fire",    WeaponMastery::Sap },
        { "Frost Brand (Very Rare)",     true, false, false, false, "2d6+1d6",    "Slashing/Cold",    WeaponMastery::Graze },
        { "Sun Blade (Rare)",            true, false, true,  false, "1d8+2",      "Radiant",          WeaponMastery::Sap },
        { "Dwarven Thrower (Very Rare)", true, false, false, false, "1d8+3",      "Bludgeoning",      WeaponMastery::Push },
        { "Oathbow (Very Rare)",         true, true,  false, false, "1d8+3d6",    "Piercing",         WeaponMastery::Slow },
        { "Defender (Legendary)",        true, false, false, false, "1d8+3",      "Slashing",         WeaponMastery::Sap },
        { "Holy Avenger (Legendary)",    true, false, false, false, "2d6+3+2d10", "Slashing/Radiant", WeaponMastery::Graze },
        { "Vorpal Sword (Legendary)",    true, false, false, false, "1d8+3",      "Slashing",         WeaponMastery::Sap },
        { "Blackrazor (Artifact)",       true, false, false, false, "2d6+3",      "Slashing",         WeaponMastery::Graze }
    };
    return magicWeapons;
}

// Returns the complete D&D 2024 Adventuring Gear, Packs, Tools, Consumables, and Magic Items catalog
const std::vector<GearItem>& ItemDatabase::getAllGear() {
    static const std::vector<GearItem> gear = {
        // --- Equipment Packs (All 7 2024 PHB Packs) ---
        { "Burglar's Pack",    "Pack", "16 GP", "Backpack, Ball Bearings, Bell, Candles (5), Crowbar, Hooded Lantern, Oil (7), Rations (5), Rope, Tinderbox, Waterskin" },
        { "Diplomat's Pack",   "Pack", "39 GP", "Chest, Fine Clothes, Ink, Ink Pen, Lamp, Map/Scroll Cases (2), Oil (4), Paper (5), Parchment (5), Perfume, Tinderbox" },
        { "Dungeoneer's Pack", "Pack", "12 GP", "Backpack, Caltrops, Crowbar, Oil (2), Rations (10), Rope, Tinderbox, Torches (10), Waterskin" },
        { "Entertainer's Pack","Pack", "40 GP", "Backpack, Bedroll, Bell, Bullseye Lantern, Costumes (3), Mirror, Oil (8), Rations (9), Tinderbox, Waterskin" },
        { "Explorer's Pack",   "Pack", "10 GP", "Backpack, Bedroll, Oil (2), Rations (10), Rope, Tinderbox, Torches (10), Waterskin" },
        { "Priest's Pack",     "Pack", "33 GP", "Backpack, Blanket, Holy Water, Lamp, Rations (7), Robe, Tinderbox" },
        { "Scholar's Pack",    "Pack", "40 GP", "Backpack, Book, Ink, Ink Pen, Lamp, Oil (10), Parchment (10), Tinderbox" },

        // --- Tools, Kits & Instruments ---
        { "Thieves' Tools",          "Tool", "25 GP", "Pick locks & disarm traps (DEX check)" },
        { "Herbalism Kit",           "Tool", "5 GP",  "Identify plants & craft Potions of Healing / Antitoxin" },
        { "Poisoner's Kit",          "Tool", "50 GP", "Craft & handle poisons safely" },
        { "Disguise Kit",            "Tool", "25 GP", "Create visual disguises & prosthetics" },
        { "Forgery Kit",             "Tool", "15 GP", "Duplicate handwriting, seals & official documents" },
        { "Navigator's Tools",       "Tool", "25 GP", "Chart sea courses & avoid becoming lost" },
        { "Smith's Tools",           "Tool", "20 GP", "Forge & repair metal weapons and armor" },
        { "Alchemist's Supplies",    "Tool", "50 GP", "Craft Acid, Alchemist's Fire, Oil & potions" },
        { "Tinker's Tools",          "Tool", "50 GP", "Repair mundane items & clockwork devices" },
        { "Musical Instrument",      "Tool", "15 GP", "Lute, Flute, Lyre, Drum, or Horn (Bardic spellcasting focus)" },

        // --- Adventuring Gear, Foci & Ammunition ---
        { "Arcane Focus",            "Gear", "10 GP",  "Crystal, Orb, Rod, Staff, or Wand for Wizard/Sorcerer/Warlock spells" },
        { "Druidic Focus",           "Gear", "5 GP",   "Sprig of Mistletoe, Totem, Wooden Staff, or Yew Wand" },
        { "Holy Symbol",             "Gear", "5 GP",   "Amulet, Emblem, or Reliquary for Cleric/Paladin spells" },
        { "Component Pouch",         "Gear", "25 GP",  "Belt pouch holding all costless material spell components" },
        { "Spellbook",               "Gear", "50 GP",  "Leather-bound tome with 100 vellum pages for Wizard spells" },
        { "Arrows (20)",             "Gear", "1 GP",   "Standard bow ammunition in a quiver" },
        { "Crossbow Bolts (20)",     "Gear", "1 GP",   "Standard crossbow ammunition in a case" },
        { "Firearm Bullets (10)",    "Gear", "3 GP",   "Lead bullets & powder horns for Pistol or Musket" },
        { "Backpack",                "Gear", "2 GP",   "Holds up to 30 lbs / 1 cubic foot of gear" },
        { "Bedroll & Blanket",       "Gear", "15 SP",  "Standard camping gear for Long Rests" },
        { "Climber's Kit",           "Gear", "25 GP",  "Pitons, boot tips, gloves & harness for anchoring climbs" },
        { "Crowbar",                 "Gear", "2 GP",   "Grants Advantage on Strength checks where leverage applies" },
        { "Grappling Hook & Rope",   "Gear", "3 GP",   "Iron hook + 50 ft Hempen Rope" },
{ "Lantern, Hooded",         "Gear", "5 GP",   "30 ft Bright Light + 30 ft Dim Light for 6 hours per oil flask" },
{ "Manacles",                "Gear", "2 GP",   "Restrains Small or Medium creatures (DC 20 Escape / DC 15 Lock)" },
{ "Rations (1 day)",         "Gear", "5 SP",   "Dried travel food for one day" },
{ "Spyglass",                "Gear", "1000 GP","Magnifies objects viewed through it to twice their size" },
// --- Potions, Poisons & Consumables ---
{ "Potion of Healing",          "Consumable", "50 GP",  "Bonus Action: Regain 2d4 + 2 HP" },
{ "Potion of Greater Healing",  "Consumable", "150 GP", "Bonus Action: Regain 4d4 + 4 HP" },
{ "Potion of Superior Healing", "Consumable", "500 GP", "Bonus Action: Regain 8d4 + 8 HP" },
{ "Potion of Speed",            "Consumable", "400 GP", "Bonus Action: Gain Haste effect for 1 minute (no concentration)" },
{ "Potion of Invisibility",     "Consumable", "180 GP", "Bonus Action: Become Invisible for 1 hour or until you attack/cast" },
{ "Antitoxin",                  "Consumable", "50 GP",  "Bonus Action: Advantage on Poison saves for 1 hour" },
{ "Alchemist's Fire",           "Consumable", "50 GP",  "Action (Ranged 20 ft): Target takes 1d4 Fire at start of turns" },
{ "Acid Vial",                  "Consumable", "25 GP",  "Action (Ranged 20 ft): Target takes 2d6 Acid damage on DEX save fail" },
{ "Holy Water",                 "Consumable", "25 GP",  "Action (Ranged 20 ft): 2d8 Radiant damage to Fiends & Undead" },
{ "Basic Poison",               "Consumable", "100 GP", "Bonus Action: Coat weapon/3 ammo for +1d4 Poison damage (1 min)" },
{ "Spell Scroll (Cantrip/L1)",  "Consumable", "50 GP",  "Single-use scroll casting a Level 0 or Level 1 spell" },
{ "Spell Scroll (Level 2-3)",   "Consumable", "250 GP", "Single-use scroll casting a Level 2 or Level 3 spell" },
// --- Uncommon Magic Items (Levels 1–4+) ---
{ "Bag of Holding",              "Magic Item", "Uncommon",  "Interior holds up to 500 lbs (64 cu ft) while weighing 15 lbs" },
{ "Boots of Elvenkind",          "Magic Item", "Uncommon",  "Advantage on Stealth checks to move silently" },
{ "Cloak of Protection",         "Magic Item", "Uncommon",  "Attunement: +1 bonus to AC and all Saving Throws" },
{ "Gauntlets of Ogre Power",     "Magic Item", "Uncommon",  "Attunement: Sets Strength score to 19" },
{ "Headband of Intellect",       "Magic Item", "Uncommon",  "Attunement: Sets Intelligence score to 19" },
{ "Goggles of Night",            "Magic Item", "Uncommon",  "Grants 60 ft Darkvision (or +60 ft to existing Darkvision)" },
{ "Immovable Rod",               "Magic Item", "Uncommon",  "Button locks iron rod in midair (holds up to 8,000 lbs)" },
{ "Pearl of Power",              "Magic Item", "Uncommon",  "Attunement (Spellcaster): Regain 1 expended slot up to 3rd level (1/day)" },
{ "Sending Stones",              "Magic Item", "Uncommon",  "Pair of stones allowing 1/day Casting of Sending between holders" },
{ "Wand of Magic Missiles",      "Magic Item", "Uncommon",  "7 charges; expend charges to cast Magic Missile without slots" },
{ "Winged Boots",                "Magic Item", "Uncommon",  "Attunement: Gain Fly speed equal to walking speed (4 hrs/day)" },
{ "Shield +1",                   "Magic Item", "Uncommon",  "Grants +3 total AC (+2 Shield +1 magic bonus)" },
// --- Rare Magic Items (Levels 5–10+) ---
{ "Amulet of Health",            "Magic Item", "Rare",      "Attunement: Sets Constitution score to 19" },
{ "Belt of Hill Giant Strength", "Magic Item", "Rare",      "Attunement: Sets Strength score to 21" },
{ "Bracers of Defense",          "Magic Item", "Rare",      "Attunement: +2 AC when wearing no armor and using no shield" },
{ "Cape of the Mountebank",      "Magic Item", "Rare",      "Action: Cast Dimension Door once per day" },
{ "Cloak of Displacement",       "Magic Item", "Rare",      "Attunement: Attack rolls against you have Disadvantage until hit" },
{ "Elven Chain",                 "Magic Item", "Rare",      "Chain Shirt +1; proficient even without Medium Armor training" },
{ "Mantle of Spell Resistance",  "Magic Item", "Rare",      "Attunement: Advantage on saving throws against spells" },
{ "Ring of Protection",          "Magic Item", "Rare",      "Attunement: +1 bonus to AC and all Saving Throws" },
{ "Ring of Spell Storing",       "Magic Item", "Rare",      "Attunement: Stores up to 5 levels of cast spells for later use" },
{ "Wand of Fireballs",           "Magic Item", "Rare",      "Attunement (Spellcaster): 7 charges; expend charges to cast Fireball" },
// --- Very Rare Magic Items (Levels 11–16+) ---
{ "Belt of Fire Giant Strength", "Magic Item", "Very Rare", "Attunement: Sets Strength score to 25" },
{ "Cloak of Arachnida",          "Magic Item", "Very Rare", "Attunement: Poison resistance, Climb speed, Spider Climb, cast Web 1/day" },
{ "Manual of Bodily Health",     "Magic Item", "Very Rare", "Read 48 hrs: Permanently increases CON score & max cap by +2" },
{ "Tome of Clear Thought",       "Magic Item", "Very Rare", "Read 48 hrs: Permanently increases INT score & max cap by +2" },
{ "Tome of Understanding",       "Magic Item", "Very Rare", "Read 48 hrs: Permanently increases WIS score & max cap by +2" },
{ "Tome of Leadership",          "Magic Item", "Very Rare", "Read 48 hrs: Permanently increases CHA score & max cap by +2" },
{ "Robe of Scintillating Colors","Magic Item", "Very Rare", "Attunement: 3 charges; emit blinding/stunning light & impose Disadvantage" },
{ "Staff of Power",              "Magic Item", "Very Rare", "Attunement (Sorcerer/Warlock/Wizard): +2 AC/Saves/Spell Attacks, 20 charges" },

// --- Legendary & Artifact Items (Levels 17–20) ---
{ "Belt of Storm Giant Strength","Magic Item", "Legendary", "Attunement: Sets Strength score to 29" },
{ "Cloak of Invisibility",       "Magic Item", "Legendary", "Attunement: Pull hood up for Invisible condition (2 hrs total)" },
{ "Ring of Three Wishes",        "Magic Item", "Legendary", "3 charges; expend 1 charge as an Action to cast Wish" },
{ "Robe of the Archmagi",        "Magic Item", "Legendary", "Attunement (Sorcerer/Warlock/Wizard): AC 15+DEX, +2 Spell DC/Attack, Magic Resistance" },
{ "Scarab of Protection",        "Magic Item", "Legendary", "Attunement: Advantage vs spells; 12 charges to turn failed Necromancy/Undead save into success" },
{ "Staff of the Magi",           "Magic Item", "Legendary", "Attunement (Sorcerer/Warlock/Wizard): +2 Spell Attacks, Spell Absorption, 50 charges" },
{ "Eye and Hand of Vecna",       "Artifact",   "Artifact",  "Attunement: Sets STR 20, Truesight, +2d8 Cold on melee hits, Dominate Monster/Teleport" }
    };
    return gear;
}

// Main interactive menu loop allowing the player to browse 2024 items or enter custom items manually
void ItemDatabase::openEquipmentMenu(Character& c) {
    int choice = 0;

    while (true) {
        std::cout << "\n========================================================\n";
        std::cout << "         D&D 2024 EQUIPMENT & MANUAL ITEM CREATOR       \n";
        std::cout << "========================================================\n";
        std::cout << " 1. Browse & Equip D&D 2024 Weapons (All 38 Simple & Martial)\n";
        std::cout << " 2. Browse & Equip High-Tier Magic Weapons (Rare to Artifact)\n";
        std::cout << " 3. Browse Equipment Packs (Burglar, Explorer, Priest, etc.)\n";
        std::cout << " 4. Browse Tools, Kits & Musical Instruments\n";
        std::cout << " 5. Browse Adventuring Gear, Foci & Ammunition\n";
        std::cout << " 6. Browse Potions, Poisons & Spell Scrolls\n";
        std::cout << " 7. Browse Magic Items (Uncommon, Rare, Very Rare, Legendary)\n";
        std::cout << " 8. Manually Create a Custom Weapon (Auto-calculates Attack/Damage)\n";
        std::cout << " 9. Manually Create a Custom Gear / Magic Item\n";
        std::cout << "10. Finish Equipment Selection\n";
        std::cout << "Enter choice (1-10): ";

        if (!(std::cin >> choice) || choice < 1 || choice > 10) {
            std::cout << "Invalid selection. Please enter a number from 1 to 10.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 10) break;

        switch (choice) {
        case 1: addCatalogWeapon(c); break;
        case 2: addMagicWeapon(c); break;
        case 3: addCatalogGearByCategory(c, "Pack"); break;
        case 4: addCatalogGearByCategory(c, "Tool"); break;
        case 5: addCatalogGearByCategory(c, "Gear"); break;
        case 6: addCatalogGearByCategory(c, "Consumable"); break;
        case 7: addCatalogGearByCategory(c, "Magic Item"); break;
        case 8: addManualWeapon(c); break;
        case 9: addManualGear(c); break;
        }
    }

    // Apply automatic magic item stat overrides, HP, and AC modifiers
    applyMagicItemEffects(c);

    // Refresh combat actions so newly equipped weapons and magic stat boosts reflect in attack/damage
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

// Scans c.inventory for magic items and automatically applies stat overrides, AC, save, and HP bonuses
void ItemDatabase::applyMagicItemEffects(Character& c) {
    auto hasItem = [&](const std::string& itemName) -> bool {
        for (const auto& entry : c.inventory) {
            if (entry.find(itemName) != std::string::npos) {
                return true;
            }
        }
        return false;
        }; // <-- Make sure hasItem closes here!

    int oldConMod = getModifier(c.scores[CON]);

    // 1. Ability Score Setting Magic Items
    if (hasItem("Belt of Storm Giant Strength"))      c.scores[STR] = std::max(c.scores[STR], 29);
    else if (hasItem("Belt of Fire Giant Strength"))  c.scores[STR] = std::max(c.scores[STR], 25);
    else if (hasItem("Belt of Hill Giant Strength"))  c.scores[STR] = std::max(c.scores[STR], 21);
    else if (hasItem("Gauntlets of Ogre Power"))      c.scores[STR] = std::max(c.scores[STR], 19);

    if (hasItem("Amulet of Health"))       c.scores[CON] = std::max(c.scores[CON], 19);
    if (hasItem("Headband of Intellect"))  c.scores[INT] = std::max(c.scores[INT], 19);
    if (hasItem("Eye and Hand of Vecna"))  c.scores[STR] = std::max(c.scores[STR], 20);

    // 2. Permanent Stat-Boosting Tomes & Manuals
    if (hasItem("Manual of Bodily Health")) c.scores[CON] = std::min(30, c.scores[CON] + 2);
    if (hasItem("Tome of Clear Thought"))   c.scores[INT] = std::min(30, c.scores[INT] + 2);
    if (hasItem("Tome of Understanding"))   c.scores[WIS] = std::min(30, c.scores[WIS] + 2);
    if (hasItem("Tome of Leadership"))      c.scores[CHA] = std::min(30, c.scores[CHA] + 2);

    // Recalculate Max HP retroactively if Constitution modifier increased
    int newConMod = getModifier(c.scores[CON]);
    if (newConMod > oldConMod) {
        c.hp += (newConMod - oldConMod) * c.level;
    }

    // 3. Recalculate Base Armor Class, then apply Magic Item AC & Saving Throw modifiers
    c.armorClass = calculateAC(c);

    if (hasItem("Robe of the Archmagi") && c.armor == ArmorType::Unarmored) {
        int dexMod = getModifier(c.scores[DEX]);
        int shieldBonus = c.hasShield ? 2 : 0;
        c.armorClass = std::max(c.armorClass, 15 + dexMod + shieldBonus);
    }
    if (hasItem("Elven Chain")) {
        int dexMod = getModifier(c.scores[DEX]);
        int shieldBonus = c.hasShield ? 2 : 0;
        c.armorClass = std::max(c.armorClass, 14 + std::min(dexMod, 2) + shieldBonus);
    }
    if (hasItem("Bracers of Defense") && c.armor == ArmorType::Unarmored && !c.hasShield) {
        c.armorClass += 2;
    }
    if (hasItem("Shield +1")) {
        c.armorClass += (c.hasShield ? 1 : 3);
    }

    // Stacking Attunement AC & Saving Throw Bonuses
    c.saveBonus = 0;
    if (hasItem("Cloak of Protection")) { c.armorClass += 1; c.saveBonus += 1; }
    if (hasItem("Ring of Protection")) { c.armorClass += 1; c.saveBonus += 1; }
    if (hasItem("Staff of Power")) { c.armorClass += 2; c.saveBonus += 2; }
}

// Displays all 38 2024 PHB weapons and equips the selected weapon onto the character
void ItemDatabase::addCatalogWeapon(Character& c) {
    const auto& weapons = getAllWeapons();
    std::cout << "\n--- D&D 2024 Weapons ---\n";
    for (size_t i = 0; i < weapons.size(); ++i) {
        std::cout << " " << (i + 1) << ". " << weapons[i].name
            << " [" << (weapons[i].isMartial ? "Martial" : "Simple")
            << ", " << weapons[i].damageDice << " " << weapons[i].damageType
            << ", Mastery: " << CombatSystem::masteryToString(weapons[i].mastery) << "]\n";
    }
    std::cout << "Enter weapon number (1-" << weapons.size() << ", or 0 to cancel): ";

    size_t idx = 0;
    if (std::cin >> idx && idx >= 1 && idx <= weapons.size()) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        const Weapon& w = weapons[idx - 1];
        c.equippedWeapons.push_back(w);
        c.proficientWeapons.push_back(w.name);
        c.inventory.push_back(w.name + " (" + w.damageDice + " " + w.damageType + ")");
        std::cout << "Equipped & added to inventory: " << w.name << "\n";
    }
    else {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Displays high-tier magic weapons (Rare through Artifact) and equips the selected weapon
void ItemDatabase::addMagicWeapon(Character& c) {
    const auto& magicWeapons = getMagicWeapons();
    std::cout << "\n--- D&D 2024 High-Tier Magic Weapons ---\n";
    for (size_t i = 0; i < magicWeapons.size(); ++i) {
        std::cout << " " << (i + 1) << ". " << magicWeapons[i].name
            << " (" << magicWeapons[i].damageDice << " " << magicWeapons[i].damageType << ")\n";
    }
    std::cout << "Enter magic weapon number (1-" << magicWeapons.size() << ", or 0 to cancel): ";
    size_t idx = 0;
    if (std::cin >> idx && idx >= 1 && idx <= magicWeapons.size()) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        const Weapon& w = magicWeapons[idx - 1];
        c.equippedWeapons.push_back(w);
        c.proficientWeapons.push_back(w.name);
        c.inventory.push_back(w.name + " (" + w.damageDice + " " + w.damageType + ")");
        std::cout << "Equipped magic weapon: " << w.name << "\n";
    }
    else {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
// Filters getAllGear() by category and lets the user pick an item + quantity
void ItemDatabase::addCatalogGearByCategory(Character& c, const std::string& categoryFilter) {
    const auto& allGear = getAllGear();
    std::vector<GearItem> filtered;
    for (const auto& item : allGear) {
        if (item.category == categoryFilter) {
            filtered.push_back(item);
        }
    }
    std::cout << "\n--- D&D 2024 " << categoryFilter << "s ---\n";
    for (size_t i = 0; i < filtered.size(); ++i) {
        std::cout << " " << (i + 1) << ". " << filtered[i].name
            << " (" << filtered[i].cost << ") - " << filtered[i].notes << "\n";
    }
    std::cout << "Enter item number (1-" << filtered.size() << ", or 0 to cancel): ";
    size_t idx = 0;
    if (std::cin >> idx && idx >= 1 && idx <= filtered.size()) {
        int qty = 1;
        std::cout << "Enter quantity (default 1): ";
        if (!(std::cin >> qty) || qty < 1) qty = 1;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        const GearItem& chosen = filtered[idx - 1];
        std::string entry = (qty > 1 ? std::to_string(qty) + "x " : "") + chosen.name + " [" + chosen.notes + "]";
        c.inventory.push_back(entry);
        std::cout << "Added to inventory: " << entry << "\n";
    }
    else {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
// Allows the player to manually type any custom or homebrew weapon with full combat properties
void ItemDatabase::addManualWeapon(Character& c) {
    Weapon customW;
    char yn = 'n';
    int masteryChoice = 0;
    std::cout << "\n--- Manual Custom Weapon Entry ---\n";
    std::cout << "Weapon Name (e.g., Moonblade): ";
    std::getline(std::cin, customW.name);
    if (customW.name.empty()) return;
    std::cout << "Damage Dice (e.g., 1d8, 2d6+2): ";
    std::getline(std::cin, customW.damageDice);
    std::cout << "Damage Type (e.g., Slashing, Radiant): ";
    std::getline(std::cin, customW.damageType);
    std::cout << "Is it Ranged? (y/n): ";
    std::cin >> yn; customW.isRanged = (yn == 'y' || yn == 'Y');
    std::cout << "Is it Finesse? (y/n): ";
    std::cin >> yn; customW.isFinesse = (yn == 'y' || yn == 'Y');
    std::cout << "Is it Light? (y/n): ";
    std::cin >> yn; customW.isLight = (yn == 'y' || yn == 'Y');
    std::cout << "Weapon Mastery (0=None, 1=Cleave, 2=Graze, 3=Nick, 4=Push, 5=Sap, 6=Slow, 7=Topple, 8=Vex): ";
    if (std::cin >> masteryChoice && masteryChoice >= 0 && masteryChoice <= 8) {
        customW.mastery = static_cast<WeaponMastery>(masteryChoice);
    }
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    c.equippedWeapons.push_back(customW);
    c.proficientWeapons.push_back(customW.name);
    if (customW.mastery != WeaponMastery::None) {
        c.masteredWeapons.push_back(customW.name);
    }
    c.inventory.push_back(customW.name + " (" + customW.damageDice + " " + customW.damageType + ")");
    std::cout << "Equipped custom weapon: " << customW.name << "\n";
}
// Allows the player to manually type any custom gear, potion, treasure, or magic item
void ItemDatabase::addManualGear(Character& c) {
    std::string itemName;
    std::string itemNotes;
    int qty = 1;
    std::cout << "\n--- Manual Custom Item Entry ---\n";
    std::cout << "Item Name: ";
    std::getline(std::cin, itemName);
    if (itemName.empty()) return;
    std::cout << "Description / Effect Notes (optional): ";
    std::getline(std::cin, itemNotes);
    std::cout << "Quantity (default 1): ";
    if (!(std::cin >> qty) || qty < 1) qty = 1;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string entry = (qty > 1 ? std::to_string(qty) + "x " : "") + itemName;
    if (!itemNotes.empty()) {
        entry += " [" + itemNotes + "]";
    }
    c.inventory.push_back(entry);
    std::cout << "Added to inventory: " << entry << "\n";
}
// Pre-populates c.inventory with starting equipped weapons, 2024 PHB Class gear, and Background gear
void ItemDatabase::applyStartingEquipment(Character& c) {
    // 1. Add the character's randomly rolled starting weapons to inventory first
    for (const auto& w : c.equippedWeapons) {
        c.inventory.push_back(w.name + " (" + w.damageDice + " " + w.damageType + ")");
    }

    // 2. 2024 PHB Class Starting Gear & Starting Gold
    switch (c.charClass) {
    case CharacterClass::Barbarian:
        c.inventory.push_back("Explorer's Pack (Class Gear)");
        c.inventory.push_back("15 GP (Class Starting Gold)");
        break;
    case CharacterClass::Bard:
        c.inventory.push_back("Entertainer's Pack & Musical Instrument (Class Gear)");
        c.inventory.push_back("19 GP (Class Starting Gold)");
        break;
    case CharacterClass::Cleric:
        c.inventory.push_back("Priest's Pack & Holy Symbol (Class Gear)");
        c.inventory.push_back("7 GP (Class Starting Gold)");
        break;
    case CharacterClass::Druid:
        c.inventory.push_back("Explorer's Pack, Herbalism Kit & Druidic Focus (Class Gear)");
        c.inventory.push_back("9 GP (Class Starting Gold)");
        break;
    case CharacterClass::Fighter:
        c.inventory.push_back("Dungeoneer's Pack (Class Gear)");
        c.inventory.push_back("4 GP (Class Starting Gold)");
        break;
    case CharacterClass::Monk:
        c.inventory.push_back("Explorer's Pack (Class Gear)");
        c.inventory.push_back("11 GP (Class Starting Gold)");
        break;
    case CharacterClass::Paladin:
        c.inventory.push_back("Priest's Pack & Holy Symbol (Class Gear)");
        c.inventory.push_back("9 GP (Class Starting Gold)");
        break;
    case CharacterClass::Ranger:
        c.inventory.push_back("Explorer's Pack & Quiver with 20 Arrows (Class Gear)");
        c.inventory.push_back("7 GP (Class Starting Gold)");
        break;
    case CharacterClass::Rogue:
        c.inventory.push_back("Burglar's Pack, Thieves' Tools & Quiver with 20 Arrows (Class Gear)");
        c.inventory.push_back("8 GP (Class Starting Gold)");
        break;
    case CharacterClass::Sorcerer:
        c.inventory.push_back("Dungeoneer's Pack & Arcane Focus (Class Gear)");
        c.inventory.push_back("28 GP (Class Starting Gold)");
        break;
    case CharacterClass::Warlock:
        c.inventory.push_back("Scholar's Pack & Arcane Focus (Class Gear)");
        c.inventory.push_back("15 GP (Class Starting Gold)");
        break;
    case CharacterClass::Wizard:
        c.inventory.push_back("Scholar's Pack, Spellbook & Arcane Focus (Class Gear)");
        c.inventory.push_back("5 GP (Class Starting Gold)");
        break;
    }

    // 3. 2024 PHB Background Starting Gear & Gold
    switch (c.background) {
    case CharacterBackground::Acolyte:
        c.inventory.push_back("Calligrapher's Supplies, Book (Prayers), Holy Symbol, Parchment (10), Robe & 8 GP (Acolyte)");
        break;
    case CharacterBackground::Criminal:
        c.inventory.push_back("Thieves' Tools, Crowbar, 2 Pouches, Traveler's Clothes & 16 GP (Criminal)");
        break;
    case CharacterBackground::Guard:
        c.inventory.push_back("Gaming Set, Hooded Lantern, Manacles, Quiver, Traveler's Clothes & 12 GP (Guard)");
        break;
    case CharacterBackground::Guide:
        c.inventory.push_back("Cartographer's Tools, Bedroll, Quiver, Tent, Traveler's Clothes & 3 GP (Guide)");
        break;
    case CharacterBackground::Sage:
        c.inventory.push_back("Calligrapher's Supplies, Book (History), Parchment (8), Robe & 8 GP (Sage)");
        break;
    case CharacterBackground::Soldier:
        c.inventory.push_back("Gaming Set, Healer's Kit, Quiver, Traveler's Clothes & 14 GP (Soldier)");
        break;
    }
}

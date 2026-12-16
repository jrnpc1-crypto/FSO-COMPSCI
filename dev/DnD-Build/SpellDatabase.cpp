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
// Opens an interactive menu for Warlocks to select specific 2024 PHB Eldritch Invocations
void SpellDatabase::openInvocationMenu(Character& c) {
    // Check if primary or secondary class is Warlock and determine max invocations allowed
    int warlockLvl = (c.charClass == CharacterClass::Warlock) ? c.level
: (c.isMulticlass && c.secondClass == CharacterClass::Warlock) ? c.secondLevel
: 0;
    if (warlockLvl <= 0) return;

    int maxInvocations = (warlockLvl == 1) ? 1
: (warlockLvl <= 4) ? 3
: (warlockLvl <= 6) ? 5
: (warlockLvl <= 8) ? 6
: (warlockLvl <= 10) ? 7
: (warlockLvl <= 14) ? 8
: (warlockLvl <= 17) ? 9
: 10;

    static const std::vector<std::pair<std::string, std::string>> invocations = {
{ "Agonizing Blast",       "Prereq: L2+, Damage Cantrip - Add CHA modifier to chosen Warlock cantrip damage" },
{ "Armor of Shadows",      "Cast Mage Armor on yourself at will without expending a spell slot" },
{ "Ascendant Step","Prereq: L5+ - Cast Levitate on yourself at will without expending a spell slot" },
{ "Devil's Sight", "Prereq: L2+ - See normally in magical and nonmagical Darkness out to 120 ft" },
{ "Eldritch Mind", "Advantage on Constitution saving throws to maintain Concentration on spells" },
{ "Eldritch Smite","Prereq: L5+, Pact of the Blade - Spend Pact slot on hit for +1d8 Force/slot level + Prone" },
{ "Eldritch Spear","Prereq: L2+, Damage Cantrip - Increase chosen cantrip range by 30 x Warlock level ft" },
{ "Fiendish Vigor","Prereq: L2+ - Cast False Life on yourself at will (automatically rolls max Temp HP)" },
{ "Gaze of Two Minds",     "Prereq: L5+ - Bonus Action: Perceive through a willing humanoid's senses & cast through them" },
{ "Gift of the Depths",    "Prereq: L5+ - Breathe underwater, Swim speed equal to speed, cast Water Breathing 1/Long Rest" },
{ "Gift of the Protectors","Prereq: L9+, Pact of the Tome - Allies whose names are in your Book drop to 1 HP instead of 0" },
{ "Investment of the Chain Master", "Prereq: L5+, Pact of the Chain - Familiar gains Fly/Swim speed, Bonus Action attack, your Save DC" },
{ "Lessons of the First Ones", "Prereq: L2+ - Gain 1 Origin Feat of your choice (repeatable)" },
{ "Lifedrinker",   "Prereq: L9+, Pact of the Blade - Once per turn on hit, deal +1d6 Necrotic/Psychic/Radiant & spend Hit Die to heal" },
{ "Mask of Many Faces",    "Prereq: L2+ - Cast Disguise Self at will without expending a spell slot" },
{ "Master of Myriad Forms","Prereq: L5+ - Cast Alter Self at will without expending a spell slot" },
{ "Misty Visions", "Prereq: L2+ - Cast Silent Image at will without expending a spell slot" },
{ "One with Shadows",      "Prereq: L5+ - Cast Invisibility on yourself at will while in Dim Light or Darkness" },
{ "Otherworldly Leap",     "Prereq: L2+ - Cast Jump on yourself at will without expending a spell slot" },
{ "Pact of the Blade",     "Bonus Action: Conjure a melee weapon (or bond magic weapon); use CHA for attack & damage" },
{ "Pact of the Chain",     "Learn Find Familiar (Action); summon Imp, Pseudodragon, Quasit, Skeleton, Slaad Tadpole, Sphinx, or Sprite" },
{ "Pact of the Tome",      "Conjure Book of Shadows granting 3 cantrips & 2 Level-1 Rituals from any class spell list" },
{ "Repelling Blast",       "Prereq: L2+, Attack Cantrip - Push Large or smaller creature 10 ft away on hit" },
{ "Thirsting Blade",       "Prereq: L5+, Pact of the Blade - Gain Extra Attack (2 attacks) with your pact weapon" },
{ "Devouring Blade",       "Prereq: L12+, Thirsting Blade - Gain 3 attacks per Attack action with your pact weapon" },
{ "Visions of Distant Realms", "Prereq: L9+ - Cast Arcane Eye at will without expending a spell slot" },
{ "Whispers of the Grave", "Prereq: L7+ - Cast Speak with Dead at will without expending a spell slot" },
{ "Witch Sight",   "Prereq: L15+ - Gain Truesight out to 30 feet" }
    };

    int choice = 0;
    while (true) {
std::cout << "\n========================================================\n";
std::cout << "    WARLOCK ELDRITCH INVOCATIONS (Max " << maxInvocations << " at Warlock L" << warlockLvl << ")\n";
std::cout << "========================================================\n";
for (size_t i = 0; i < invocations.size(); ++i) {
    std::cout << " " << (i + 1) << ". " << invocations[i].first << " - " << invocations[i].second << "\n";
}
std::cout << " 0. Finish Selecting Invocations\n";
std::cout << "Enter invocation number (0-" << invocations.size() << "): ";

if (!(std::cin >> choice) || choice < 0 || choice > static_cast<int>(invocations.size())) {
    std::cout << "Invalid selection.\n";
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    continue;
}
std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

if (choice == 0) break;

const auto& picked = invocations[choice - 1];
std::string entry = "Invocation: " + picked.first + " - " + picked.second;
if (std::find(c.features.begin(), c.features.end(), entry) == c.features.end()) {
    c.features.push_back(entry);
    std::cout << "Added " << picked.first << "!\n";
}
else {
    std::cout << "You already have " << picked.first << "!\n";
}
    }

    std::sort(c.features.begin(), c.features.end());
}

// Automatically grants always-prepared 2024 Subclass Spells for Warlock Patrons (and other subclasses)
void SpellDatabase::applySubclassSpells(Character& c) {
    auto addUniqueSpell = [&](const Spell& sp) {
bool exists = std::any_of(c.preparedSpells.begin(), c.preparedSpells.end(),
    [&](const Spell& s) { return s.name == sp.name; });
if (!exists) {
    c.preparedSpells.push_back(sp);
}
};

    // Check both primary subclass and secondary multiclass subclass
    auto grantForSubclass = [&](const std::string& sub, int clsLvl) {
if (clsLvl < 3) return;

// --- 2024 Warlock Patrons ---
if (sub == "Archfey Patron") {
    addUniqueSpell({ "Faerie Fire (Archfey)",       1, ActionEconomy::Action,      false, SpellAbility::DEX,  "",     "Control", true });
    addUniqueSpell({ "Sleep (Archfey)",     1, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
    addUniqueSpell({ "Calm Emotions (Archfey)",     2, ActionEconomy::Action,      false, SpellAbility::CHA,  "",     "Control", true });
    addUniqueSpell({ "Misty Step (Archfey)",2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",     "Utility", false });
    addUniqueSpell({ "Phantasmal Force (Archfey)",  2, ActionEconomy::Action,      false, SpellAbility::INT,  "2d8",  "Psychic", true });
    if (clsLvl >= 5) {
addUniqueSpell({ "Blink (Archfey)", 3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    false });
addUniqueSpell({ "Plant Growth (Archfey)",  3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Control", false });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Dominate Beast (Archfey)",4, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Greater Invisibility (Archfey)",4,ActionEconomy::Action, false, SpellAbility::NONE, "",     "Buff",    true });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Dominate Person (Archfey)",5,ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Seeming (Archfey)",       5, ActionEconomy::Action,      false, SpellAbility::CHA,  "",     "Utility", false });
    }
}
else if (sub == "Celestial Patron") {
    addUniqueSpell({ "Light (Celestial)",   0, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
    addUniqueSpell({ "Sacred Flame (Celestial)",    0, ActionEconomy::Action,      false, SpellAbility::DEX,  "1d8",  "Radiant", false });
    addUniqueSpell({ "Aid (Celestial)",     2, ActionEconomy::Action,      false, SpellAbility::NONE, "+5 HP","Buff",    false });
    addUniqueSpell({ "Cure Wounds (Celestial)",     1, ActionEconomy::Action,      false, SpellAbility::NONE, "2d8",  "Healing", false });
    addUniqueSpell({ "Guiding Bolt (Celestial)",    1, ActionEconomy::Action,      true,  SpellAbility::NONE, "4d6",  "Radiant", false });
    addUniqueSpell({ "Lesser Restoration (Celestial)",2,ActionEconomy::BonusAction,false, SpellAbility::NONE, "",     "Healing", false });
    if (clsLvl >= 5) {
addUniqueSpell({ "Daylight (Celestial)",    3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
addUniqueSpell({ "Revivify (Celestial)",    3, ActionEconomy::Action,      false, SpellAbility::NONE, "1 HP", "Healing", false });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Guardian of Faith (Celestial)",4,ActionEconomy::Action,  false, SpellAbility::DEX,  "20",   "Radiant", false });
addUniqueSpell({ "Wall of Fire (Celestial)",4, ActionEconomy::Action,      false, SpellAbility::DEX,  "5d8",  "Fire",    true });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Greater Restoration (Celestial)",5,ActionEconomy::Action,false, SpellAbility::NONE, "",     "Healing", false });
addUniqueSpell({ "Summon Celestial (Celestial)",5,ActionEconomy::Action,   false, SpellAbility::NONE, "",     "Summon",  true });
    }
}
else if (sub == "Fiend Patron") {
    addUniqueSpell({ "Burning Hands (Fiend)",       1, ActionEconomy::Action,      false, SpellAbility::DEX,  "3d6",  "Fire",    false });
    addUniqueSpell({ "Command (Fiend)",     1, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", false });
    addUniqueSpell({ "Scorching Ray (Fiend)",       2, ActionEconomy::Action,      true,  SpellAbility::NONE, "6d6",  "Fire",    false });
    addUniqueSpell({ "Suggestion (Fiend)",  2, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
    if (clsLvl >= 5) {
addUniqueSpell({ "Fireball (Fiend)",3, ActionEconomy::Action,      false, SpellAbility::DEX,  "8d6",  "Fire",    false });
addUniqueSpell({ "Stinking Cloud (Fiend)",  3, ActionEconomy::Action,      false, SpellAbility::CON,  "",     "Control", true });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Fire Shield (Fiend)",     4, ActionEconomy::Action,      false, SpellAbility::NONE, "2d8",  "Fire",    false });
addUniqueSpell({ "Wall of Fire (Fiend)",    4, ActionEconomy::Action,      false, SpellAbility::DEX,  "5d8",  "Fire",    true });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Geas (Fiend)",    5, ActionEconomy::Action,      false, SpellAbility::WIS,  "5d10", "Psychic", false });
addUniqueSpell({ "Insect Plague (Fiend)",   5, ActionEconomy::Action,      false, SpellAbility::CON,  "4d10", "Piercing",true });
    }
}
else if (sub == "Great Old One Patron") {
    addUniqueSpell({ "Dissonant Whispers (GOO)",    1, ActionEconomy::Action,      false, SpellAbility::WIS,  "3d6",  "Psychic", false });
    addUniqueSpell({ "Tasha's Hideous Laughter (GOO)",1,ActionEconomy::Action,     false, SpellAbility::WIS,  "",     "Control", true });
    addUniqueSpell({ "Detect Thoughts (GOO)",       2, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Utility", true });
    addUniqueSpell({ "Phantasmal Force (GOO)",      2, ActionEconomy::Action,      false, SpellAbility::INT,  "2d8",  "Psychic", true });
    if (clsLvl >= 5) {
addUniqueSpell({ "Clairvoyance (GOO)",      3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", true });
addUniqueSpell({ "Hunger of Hadar (GOO)",   3, ActionEconomy::Action,      false, SpellAbility::DEX,  "2d6",  "Cold",    true });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Confusion (GOO)", 4, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Summon Aberration (GOO)", 4, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Summon",  true });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Modify Memory (GOO)",     5, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Telekinesis (GOO)",       5, ActionEconomy::Action,      false, SpellAbility::STR,  "",     "Control", true });
    }
}
// --- 2024 Cleric Domains ---
else if (sub == "Life Domain") {
    addUniqueSpell({ "Bless (Life)",1, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
    addUniqueSpell({ "Cure Wounds (Life)",  1, ActionEconomy::Action,      false, SpellAbility::NONE, "2d8",  "Healing", false });
    addUniqueSpell({ "Aid (Life)",  2, ActionEconomy::Action,      false, SpellAbility::NONE, "+5 HP","Buff",    false });
    addUniqueSpell({ "Lesser Restoration (Life)",   2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",     "Healing", false });
    if (clsLvl >= 5) {
addUniqueSpell({ "Mass Healing Word (Life)",3, ActionEconomy::BonusAction, false, SpellAbility::NONE, "2d4",  "Healing", false });
addUniqueSpell({ "Revivify (Life)", 3, ActionEconomy::Action,      false, SpellAbility::NONE, "1 HP", "Healing", false });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Aura of Life (Life)",     4, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
addUniqueSpell({ "Death Ward (Life)",       4, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    false });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Greater Restoration (Life)",5,ActionEconomy::Action,     false, SpellAbility::NONE, "",     "Healing", false });
addUniqueSpell({ "Mass Cure Wounds (Life)", 5, ActionEconomy::Action,      false, SpellAbility::NONE, "5d8",  "Healing", false });
    }
}
else if (sub == "Light Domain") {
    addUniqueSpell({ "Burning Hands (Light)",       1, ActionEconomy::Action,      false, SpellAbility::DEX,  "3d6",  "Fire",    false });
    addUniqueSpell({ "Faerie Fire (Light)", 1, ActionEconomy::Action,      false, SpellAbility::DEX,  "",     "Control", true });
    addUniqueSpell({ "Scorching Ray (Light)",       2, ActionEconomy::Action,      true,  SpellAbility::NONE, "6d6",  "Fire",    false });
    addUniqueSpell({ "See Invisibility (Light)",    2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
    if (clsLvl >= 5) {
addUniqueSpell({ "Daylight (Light)",3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
addUniqueSpell({ "Fireball (Light)",3, ActionEconomy::Action,      false, SpellAbility::DEX,  "8d6",  "Fire",    false });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Arcane Eye (Light)",      4, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", true });
addUniqueSpell({ "Wall of Fire (Light)",    4, ActionEconomy::Action,      false, SpellAbility::DEX,  "5d8",  "Fire",    true });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Flame Strike (Light)",    5, ActionEconomy::Action,      false, SpellAbility::DEX,  "10d6", "Fire",    false });
addUniqueSpell({ "Scrying (Light)", 5, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Utility", true });
    }
}
else if (sub == "Trickery Domain") {
    addUniqueSpell({ "Charm Person (Trickery)",     1, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", false });
    addUniqueSpell({ "Disguise Self (Trickery)",    1, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
    addUniqueSpell({ "Invisibility (Trickery)",     2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
    addUniqueSpell({ "Pass without Trace (Trickery)",2,ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
    if (clsLvl >= 5) {
addUniqueSpell({ "Hypnotic Pattern (Trickery)",3,ActionEconomy::Action,    false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Nondetection (Trickery)", 3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Confusion (Trickery)",    4, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Dimension Door (Trickery)",4,ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Dominate Person (Trickery)",5,ActionEconomy::Action,     false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Modify Memory (Trickery)",5, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
    }
}
else if (sub == "War Domain") {
    addUniqueSpell({ "Guiding Bolt (War)",  1, ActionEconomy::Action,      true,  SpellAbility::NONE, "4d6",  "Radiant", false });
    addUniqueSpell({ "Shield of Faith (War)",       1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",     "+2 AC",   true });
    addUniqueSpell({ "Magic Weapon (War)",  2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",     "Buff",    false });
    addUniqueSpell({ "Spiritual Weapon (War)",      2, ActionEconomy::BonusAction, true,  SpellAbility::NONE, "1d8",  "Force",   true });
    if (clsLvl >= 5) {
addUniqueSpell({ "Crusader's Mantle (War)", 3, ActionEconomy::Action,      false, SpellAbility::NONE, "1d4",  "Radiant", true });
addUniqueSpell({ "Spirit Guardians (War)",  3, ActionEconomy::Action,      false, SpellAbility::WIS,  "3d8",  "Radiant", true });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Fire Shield (War)",       4, ActionEconomy::Action,      false, SpellAbility::NONE, "2d8",  "Fire",    false });
addUniqueSpell({ "Freedom of Movement (War)",4,ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    false });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Hold Monster (War)",      5, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Steel Wind Strike (War)", 5, ActionEconomy::Action,      true,  SpellAbility::NONE, "6d10", "Force",   false });
    }
}

// --- 2024 Paladin Oaths ---
else if (sub == "Oath of Devotion") {
    addUniqueSpell({ "Protection from Evil and Good (Devotion)", 1, ActionEconomy::Action, false, SpellAbility::NONE, "", "Buff", true });
    addUniqueSpell({ "Shield of Faith (Devotion)",  1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",     "+2 AC",   true });
    if (clsLvl >= 5) {
addUniqueSpell({ "Aid (Devotion)",  2, ActionEconomy::Action,      false, SpellAbility::NONE, "+5 HP","Buff",    false });
addUniqueSpell({ "Zone of Truth (Devotion)",2, ActionEconomy::Action,      false, SpellAbility::CHA,  "",     "Control", false });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Beacon of Hope (Devotion)",3,ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
addUniqueSpell({ "Dispel Magic (Devotion)", 3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
    }
    if (clsLvl >= 13) {
addUniqueSpell({ "Freedom of Movement (Devotion)",4,ActionEconomy::Action, false, SpellAbility::NONE, "",     "Buff",    false });
addUniqueSpell({ "Guardian of Faith (Devotion)",4,ActionEconomy::Action,   false, SpellAbility::DEX,  "20",   "Radiant", false });
    }
    if (clsLvl >= 17) {
addUniqueSpell({ "Commune (Devotion)",      5, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
addUniqueSpell({ "Flame Strike (Devotion)", 5, ActionEconomy::Action,      false, SpellAbility::DEX,  "10d6", "Fire",    false });
    }
}
else if (sub == "Oath of Glory") {
    addUniqueSpell({ "Guiding Bolt (Glory)",1, ActionEconomy::Action,      true,  SpellAbility::NONE, "4d6",  "Radiant", false });
    addUniqueSpell({ "Heroism (Glory)",     1, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
    if (clsLvl >= 5) {
addUniqueSpell({ "Enhance Ability (Glory)", 2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
addUniqueSpell({ "Magic Weapon (Glory)",    2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",     "Buff",    false });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Haste (Glory)",   3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
addUniqueSpell({ "Protection from Energy (Glory)",3,ActionEconomy::Action, false, SpellAbility::NONE, "",     "Buff",    true });
    }
    if (clsLvl >= 13) {
addUniqueSpell({ "Compulsion (Glory)",      4, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Freedom of Movement (Glory)",4,ActionEconomy::Action,    false, SpellAbility::NONE, "",     "Buff",    false });
    }
    if (clsLvl >= 17) {
addUniqueSpell({ "Legend Lore (Glory)",     5, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
addUniqueSpell({ "Yolande's Regal Presence (Glory)",5,ActionEconomy::Action,false,SpellAbility::WIS,  "4d6",  "Psychic", true });
    }
}
else if (sub == "Oath of the Ancients") {
    addUniqueSpell({ "Ensnaring Strike (Ancients)", 1, ActionEconomy::BonusAction, false, SpellAbility::STR,  "1d6",  "Piercing",true });
    addUniqueSpell({ "Speak with Animals (Ancients)",1,ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
    if (clsLvl >= 5) {
addUniqueSpell({ "Misty Step (Ancients)",   2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",     "Utility", false });
addUniqueSpell({ "Moonbeam (Ancients)",     2, ActionEconomy::Action,      false, SpellAbility::CON,  "2d10", "Radiant", true });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Plant Growth (Ancients)", 3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Control", false });
addUniqueSpell({ "Protection from Energy (Ancients)",3,ActionEconomy::Action,false,SpellAbility::NONE,"",     "Buff",    true });
    }
    if (clsLvl >= 13) {
addUniqueSpell({ "Ice Storm (Ancients)",    4, ActionEconomy::Action,      false, SpellAbility::DEX,  "2d8+4d6","Bludgeoning",false });
addUniqueSpell({ "Stoneskin (Ancients)",    4, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
    }
    if (clsLvl >= 17) {
addUniqueSpell({ "Commune with Nature (Ancients)",5,ActionEconomy::Action, false, SpellAbility::NONE, "",     "Utility", false });
addUniqueSpell({ "Tree Stride (Ancients)",  5, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", true });
    }
}
else if (sub == "Oath of Vengeance") {
    addUniqueSpell({ "Bane (Vengeance)",    1, ActionEconomy::Action,      false, SpellAbility::CHA,  "",     "Control", true });
    addUniqueSpell({ "Hunter's Mark (Vengeance)",   1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "1d6",  "Force",   true });
    if (clsLvl >= 5) {
addUniqueSpell({ "Hold Person (Vengeance)", 2, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Misty Step (Vengeance)",  2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",     "Utility", false });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Haste (Vengeance)",       3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
addUniqueSpell({ "Protection from Energy (Vengeance)",3,ActionEconomy::Action,false,SpellAbility::NONE,"",    "Buff",    true });
    }
    if (clsLvl >= 13) {
addUniqueSpell({ "Banishment (Vengeance)",  4, ActionEconomy::Action,      false, SpellAbility::CHA,  "",     "Control", true });
addUniqueSpell({ "Dimension Door (Vengeance)",4,ActionEconomy::Action,     false, SpellAbility::NONE, "",     "Utility", false });
    }
    if (clsLvl >= 17) {
addUniqueSpell({ "Hold Monster (Vengeance)",5, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Scrying (Vengeance)",     5, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Utility", true });
    }
}
// --- 2024 Sorcerer Bloodlines ---
else if (sub == "Aberrant Sorcery") {
    addUniqueSpell({ "Mind Sliver (Aberrant)",      0, ActionEconomy::Action,      false, SpellAbility::INT,  "1d6",  "Psychic", false });
    addUniqueSpell({ "Arms of Hadar (Aberrant)",    1, ActionEconomy::Action,      false, SpellAbility::STR,  "2d6",  "Necrotic",false });
    addUniqueSpell({ "Dissonant Whispers (Aberrant)",1,ActionEconomy::Action,      false, SpellAbility::WIS,  "3d6",  "Psychic", false });
    addUniqueSpell({ "Calm Emotions (Aberrant)",    2, ActionEconomy::Action,      false, SpellAbility::CHA,  "",     "Control", true });
    addUniqueSpell({ "Detect Thoughts (Aberrant)",  2, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Utility", true });
    if (clsLvl >= 5) {
addUniqueSpell({ "Hunger of Hadar (Aberrant)",3,ActionEconomy::Action,     false, SpellAbility::DEX,  "2d6",  "Cold",    true });
addUniqueSpell({ "Sending (Aberrant)",      3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Evard's Black Tentacles (Aberrant)",4,ActionEconomy::Action,false,SpellAbility::DEX,"3d6", "Bludgeoning",true });
addUniqueSpell({ "Summon Aberration (Aberrant)",4,ActionEconomy::Action,   false, SpellAbility::NONE, "",     "Summon",  true });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Rary's Telepathic Bond (Aberrant)",5,ActionEconomy::Action,false,SpellAbility::NONE,"",     "Utility", false });
addUniqueSpell({ "Telekinesis (Aberrant)",  5, ActionEconomy::Action,      false, SpellAbility::STR,  "",     "Control", true });
    }
}
else if (sub == "Clockwork Sorcery") {
    addUniqueSpell({ "Alarm (Clockwork)",   1, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
    addUniqueSpell({ "Protection from Evil and Good (Clockwork)",1,ActionEconomy::Action,false,SpellAbility::NONE,"", "Buff",    true });
    addUniqueSpell({ "Aid (Clockwork)",     2, ActionEconomy::Action,      false, SpellAbility::NONE, "+5 HP","Buff",    false });
    addUniqueSpell({ "Lesser Restoration (Clockwork)",2,ActionEconomy::BonusAction,false, SpellAbility::NONE, "",     "Healing", false });
    if (clsLvl >= 5) {
addUniqueSpell({ "Dispel Magic (Clockwork)",3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
addUniqueSpell({ "Protection from Energy (Clockwork)",3,ActionEconomy::Action,false,SpellAbility::NONE,"",    "Buff",    true });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Freedom of Movement (Clockwork)",4,ActionEconomy::Action,false, SpellAbility::NONE, "",     "Buff",    false });
addUniqueSpell({ "Summon Construct (Clockwork)",4,ActionEconomy::Action,   false, SpellAbility::NONE, "",     "Summon",  true });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Greater Restoration (Clockwork)",5,ActionEconomy::Action,false, SpellAbility::NONE, "",     "Healing", false });
addUniqueSpell({ "Wall of Force (Clockwork)",5,ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Control", true });
    }
}
else if (sub == "Draconic Sorcery") {
    addUniqueSpell({ "Chromatic Orb (Draconic)",    1, ActionEconomy::Action,      true,  SpellAbility::NONE, "3d8",  "Elemental",false });
    addUniqueSpell({ "Command (Draconic)",  1, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", false });
    addUniqueSpell({ "Alter Self (Draconic)",       2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
    addUniqueSpell({ "Dragon's Breath (Draconic)",  2, ActionEconomy::BonusAction, false, SpellAbility::DEX,  "3d6",  "Elemental",true });
    if (clsLvl >= 5) {
addUniqueSpell({ "Fear (Draconic)", 3, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Fly (Draconic)",  3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Arcane Eye (Draconic)",   4, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", true });
addUniqueSpell({ "Charm Monster (Draconic)",4, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", false });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Legend Lore (Draconic)",  5, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
addUniqueSpell({ "Summon Dragon (Draconic)",5, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Summon",  true });
    }
}
else if (sub == "Wild Magic Sorcery") {
    addUniqueSpell({ "Sorcerous Burst (Wild)",      0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d8",  "Elemental",false });
    addUniqueSpell({ "Chaos Bolt (Wild)",   1, ActionEconomy::Action,      true,  SpellAbility::NONE, "2d8+1d6","Elemental",false });
    addUniqueSpell({ "Faerie Fire (Wild)",  1, ActionEconomy::Action,      false, SpellAbility::DEX,  "",     "Control", true });
    addUniqueSpell({ "Enlarge/Reduce (Wild)",       2, ActionEconomy::Action,      false, SpellAbility::CON,  "",     "Buff",    true });
    addUniqueSpell({ "Mirror Image (Wild)", 2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    false });
    if (clsLvl >= 5) {
addUniqueSpell({ "Blink (Wild)",    3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    false });
addUniqueSpell({ "Fireball (Wild)", 3, ActionEconomy::Action,      false, SpellAbility::DEX,  "8d6",  "Fire",    false });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Confusion (Wild)",4, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
addUniqueSpell({ "Polymorph (Wild)",4, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Animate Objects (Wild)",  5, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Summon",  true });
addUniqueSpell({ "Telekinesis (Wild)",      5, ActionEconomy::Action,      false, SpellAbility::STR,  "",     "Control", true });
    }
}
// --- 2024 Druid Circles & Ranger Subclasses ---
else if (sub == "Circle of the Sea") {
    addUniqueSpell({ "Fog Cloud (Sea)",     1, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Control", true });
    addUniqueSpell({ "Thunderwave (Sea)",   1, ActionEconomy::Action,      false, SpellAbility::CON,  "2d8",  "Thunder", false });
    addUniqueSpell({ "Gust of Wind (Sea)",  2, ActionEconomy::Action,      false, SpellAbility::STR,  "",     "Control", true });
    addUniqueSpell({ "Shatter (Sea)",       2, ActionEconomy::Action,      false, SpellAbility::CON,  "3d8",  "Thunder", false });
    if (clsLvl >= 5) {
addUniqueSpell({ "Call Lightning (Sea)",    3, ActionEconomy::Action,      false, SpellAbility::DEX,  "3d10", "Lightning",true });
addUniqueSpell({ "Water Breathing (Sea)",   3, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", false });
    }
    if (clsLvl >= 7) {
addUniqueSpell({ "Control Water (Sea)",     4, ActionEconomy::Action,      false, SpellAbility::STR,  "",     "Control", true });
addUniqueSpell({ "Ice Storm (Sea)", 4, ActionEconomy::Action,      false, SpellAbility::DEX,  "2d8+4d6","Bludgeoning",false });
    }
    if (clsLvl >= 9) {
addUniqueSpell({ "Conjure Elemental (Sea)", 5, ActionEconomy::Action,      false, SpellAbility::DEX,  "8d8",  "Elemental",true });
addUniqueSpell({ "Hold Monster (Sea)",      5, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", true });
    }
}
else if (sub == "Circle of the Stars") {
    addUniqueSpell({ "Guidance (Stars)",    0, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Utility", true });
    addUniqueSpell({ "Guiding Bolt (Stars)",1, ActionEconomy::Action,      true,  SpellAbility::NONE, "4d6",  "Radiant", false });
}
else if (sub == "Fey Wanderer") {
    addUniqueSpell({ "Charm Person (Fey Wanderer)", 1, ActionEconomy::Action,      false, SpellAbility::WIS,  "",     "Control", false });
    if (clsLvl >= 5)  addUniqueSpell({ "Misty Step (Fey Wanderer)",      2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "", "Utility", false });
    if (clsLvl >= 9)  addUniqueSpell({ "Summon Fey (Fey Wanderer)",      3, ActionEconomy::Action,      false, SpellAbility::NONE, "", "Summon",  true });
    if (clsLvl >= 13) addUniqueSpell({ "Dimension Door (Fey Wanderer)",  4, ActionEconomy::Action,      false, SpellAbility::NONE, "", "Utility", false });
    if (clsLvl >= 17) addUniqueSpell({ "Mislead (Fey Wanderer)", 5, ActionEconomy::Action,      false, SpellAbility::NONE, "", "Control", true });
}
else if (sub == "Gloom Stalker") {
    addUniqueSpell({ "Disguise Self (Gloom Stalker)",1, ActionEconomy::Action,     false, SpellAbility::NONE, "",     "Utility", false });
    if (clsLvl >= 5)  addUniqueSpell({ "Rope Trick (Gloom Stalker)",     2, ActionEconomy::Action,      false, SpellAbility::NONE, "", "Utility", false });
    if (clsLvl >= 9)  addUniqueSpell({ "Fear (Gloom Stalker)",   3, ActionEconomy::Action,      false, SpellAbility::WIS,  "", "Control", true });
    if (clsLvl >= 13) addUniqueSpell({ "Greater Invisibility (Gloom Stalker)",4,ActionEconomy::Action,  false, SpellAbility::NONE, "", "Buff",    true });
    if (clsLvl >= 17) addUniqueSpell({ "Seeming (Gloom Stalker)",5, ActionEconomy::Action,      false, SpellAbility::CHA,  "", "Utility", false });
}
};
    grantForSubclass(c.subclass, c.level);
    if (c.isMulticlass) {
grantForSubclass(c.secondSubclass, c.secondLevel);
    }
    refreshSpellActions(c);
}

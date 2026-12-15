#include "FeatDatabase.h"
#include <algorithm>
#include <iostream>
#include <limits>

// All 10 official 2024 PHB Origin Feats (Level 1 / Background / Human Versatile)
const std::vector<FeatEntry>& FeatDatabase::getOriginFeats() {
    static const std::vector<FeatEntry> originFeats = {
        { "Alert",          "Origin", "None", "+PB to Initiative; swap Initiative with a willing ally right after rolling", 20, false },
        { "Crafter",        "Origin", "None", "Proficiency with 3 Artisan's Tools; 20% discount on nonmagical items; Fast Crafting", 20, false },
        { "Healer",         "Origin", "None", "Reroll 1s on healing dice; spend 1 Healer's Kit use as Action to heal target's Hit Die + PB", 20, false },
        { "Lucky",          "Origin", "None", "Gain Luck Points equal to PB; spend 1 to gain Advantage on a d20 Test or impose Disadvantage", 20, false },
        { "Magic Initiate", "Origin", "None", "Learn 2 Cantrips + 1 Level-1 Spell (Cleric, Druid, or Wizard); 1 free cast per Long Rest", 20, false },
        { "Musician",       "Origin", "None", "Proficiency with 3 Musical Instruments; grant Heroic Inspiration to allies after Short/Long Rest", 20, false },
        { "Savage Attacker","Origin", "None", "Once per turn when hitting with a weapon, roll damage dice twice and use either result", 20, false },
        { "Skilled",        "Origin", "None", "Gain proficiency in any combination of 3 Skills or Tools", 20, false },
        { "Tavern Brawler", "Origin", "None", "Unarmed Strikes deal 1d4+STR, reroll 1s on damage, push target 5 ft 1/turn, improvised weapon prof", 20, false },
        { "Tough",          "Origin", "None", "Increase Maximum Hit Points by +2 per character level", 20, false }
    };
    return originFeats;
}

// All 2024 PHB Fighting Style Feats
const std::vector<FeatEntry>& FeatDatabase::getFightingStyleFeats() {
    static const std::vector<FeatEntry> styles = {
        { "Archery",                  "Fighting Style", "Fighting Style Feature", "+2 bonus to attack rolls with Ranged weapons", 20, false },
        { "Blind Fighting",           "Fighting Style", "Fighting Style Feature", "Gain Blindsight out to 10 feet", 20, false },
        { "Defense",                  "Fighting Style", "Fighting Style Feature", "+1 bonus to AC while wearing Light, Medium, or Heavy armor", 20, false },
        { "Dueling",                  "Fighting Style", "Fighting Style Feature", "+2 damage when wielding a melee weapon in one hand and no other weapons", 20, false },
        { "Great Weapon Fighting",    "Fighting Style", "Fighting Style Feature", "Treat 1s and 2s on two-handed/versatile melee weapon damage dice as 3s", 20, false },
        { "Interception",             "Fighting Style", "Fighting Style Feature", "Reaction: Reduce damage dealt to an adjacent ally by 1d10 + PB", 20, false },
        { "Protection",               "Fighting Style", "Fighting Style Feature", "Reaction (with Shield): Impose Disadvantage on attacks against an adjacent ally", 20, false },
        { "Thrown Weapon Fighting",   "Fighting Style", "Fighting Style Feature", "+2 bonus to damage rolls with Thrown weapons", 20, false },
        { "Two-Weapon Fighting",      "Fighting Style", "Fighting Style Feature", "Add your ability modifier to the damage of your off-hand Light weapon attack", 20, false },
        { "Unarmed Fighting",         "Fighting Style", "Fighting Style Feature", "Unarmed Strikes deal 1d6+STR (1d8 if hands free); deal 1d4 to grappled foe at start of turn", 20, false }
    };
    return styles;
}

// All 42 official 2024 PHB General Feats (Level 4+, each grants +1 ASI up to 20)
const std::vector<FeatEntry>& FeatDatabase::getGeneralFeats() {
    static const std::vector<FeatEntry> generalFeats = {
        { "Ability Score Improvement", "General", "Level 4+", "Increase one ability score by +2, or two ability scores by +1 (max 20)", 20, true },
        { "Actor",                     "General", "Level 4+, CHA 13+", "+1 CHA; Advantage on Deception/Performance impersonating; mimic voices/sounds", 20, true },
        { "Athlete",                   "General", "Level 4+, STR/DEX 13+", "+1 STR or DEX; Climb speed equal to speed; stand from Prone using 5 ft; 5-ft running jump", 20, true },
        { "Charger",                   "General", "Level 4+, STR/DEX 13+", "+1 STR or DEX; +10 ft speed on Dash; +1d8 damage or 10-ft push after moving 10+ ft", 20, true },
        { "Chef",                      "General", "Level 4+", "+1 CON or WIS; Cook's Utensils prof; Short Rest extra 1d8 healing; PB treats for Temp HP", 20, true },
        { "Crossbow Expert",           "General", "Level 4+, DEX 13+", "+1 DEX; Ignore Loading; no melee Disadvantage with crossbows; add mod to off-hand crossbow", 20, true },
        { "Crusher",                   "General", "Level 4+", "+1 STR or CON; Move target 5 ft on Bludgeoning hit 1/turn; Bludgeoning crits grant Advantage", 20, true },
        { "Defensive Duelist",         "General", "Level 4+, DEX 13+", "+1 DEX; Reaction with Finesse weapon: Add PB to AC against melee attacks until next turn", 20, true },
        { "Dual Wielder",              "General", "Level 4+, STR/DEX 13+", "+1 STR or DEX; Bonus Action attack with any non-Two-Handed melee weapon; draw/stow 2 weapons", 20, true },
        { "Durable",                   "General", "Level 4+", "+1 CON; Advantage on Death Saves; Bonus Action: Expend 1 Hit Die to regain HP", 20, true },
        { "Elemental Adept",           "General", "Level 4+, Spellcasting", "+1 INT/WIS/CHA; Chosen element ignores Resistance; treat 1s on damage dice as 2s", 20, true },
        { "Fey-Touched",               "General", "Level 4+", "+1 INT/WIS/CHA; Learn Misty Step + 1 Level-1 Divination/Enchantment spell (1 free cast/Long Rest)", 20, true },
        { "Grappler",                  "General", "Level 4+, STR/DEX 13+", "+1 STR or DEX; Punch & Grab 1/turn; Advantage vs grappled target; full speed while dragging", 20, true },
        { "Great Weapon Master",       "General", "Level 4+, STR 13+", "+1 STR; Add +PB damage on Heavy weapon hits; Bonus Action attack on crit or drop to 0 HP", 20, true },
        { "Heavily Armored",           "General", "Level 4+, Medium Armor", "+1 STR or CON; Gain Heavy Armor training", 20, true },
        { "Heavy Armor Master",        "General", "Level 4+, Heavy Armor", "+1 STR or CON; Reduce nonmagical Bludgeoning/Piercing/Slashing damage by PB in Heavy Armor", 20, true },
        { "Inspiring Leader",          "General", "Level 4+, WIS/CHA 13+", "+1 WIS or CHA; Grant Temp HP equal to Character Level + mod to up to 6 allies after rest", 20, true },
        { "Keen Mind",                 "General", "Level 4+, INT 13+", "+1 INT; Proficiency/Expertise in Arcana/History/Investigation/Nature/Religion; Study as Bonus Action", 20, true },
        { "Lightly Armored",           "General", "Level 4+", "+1 STR or DEX; Gain Light Armor and Shield training", 20, true },
        { "Mage Slayer",               "General", "Level 4+", "+1 STR or DEX; Break concentration easily; 1/rest automatically succeed on a failed INT/WIS/CHA save", 20, true },
        { "Martial Weapon Training",   "General", "Level 4+", "+1 STR or DEX; Gain proficiency with all Martial weapons", 20, true },
        { "Medium Armor Master",       "General", "Level 4+, Medium Armor", "+1 STR or DEX; Add up to +3 DEX (instead of +2) to AC in Medium Armor", 20, true },
        { "Mobile (Speedy)",           "General", "Level 4+, DEX/CON 13+", "+1 DEX or CON; +10 ft Speed; Dash ignores Difficult Terrain; Opportunity Attacks have Disadvantage", 20, true },
        { "Moderately Armored",        "General", "Level 4+, Light Armor", "+1 STR or DEX; Gain Medium Armor training", 20, true },
        { "Mounted Combatant",         "General", "Level 4+", "+1 STR/DEX/WIS; Advantage vs unmounted smaller foes; redirect mount hits; Evasion for mount", 20, true },
        { "Observant",                 "General", "Level 4+, INT/WIS 13+", "+1 INT or WIS; Proficiency/Expertise in Insight/Investigation/Perception; Search as Bonus Action", 20, true },
        { "Piercer",                   "General", "Level 4+", "+1 STR or DEX; Reroll 1 Piercing damage die 1/turn; +1 extra weapon damage die on Piercing crits", 20, true },
        { "Poisoner",                  "General", "Level 4+", "+1 DEX or INT; Ignore Poison Resistance; apply poison as Bonus Action; Poisoner's Kit prof", 20, true },
        { "Polearm Master",            "General", "Level 4+, STR/DEX 13+", "+1 STR or DEX; Bonus Action 1d4 butt-end strike; Reaction attack when enemy enters reach", 20, true },
        { "Resilient",                 "General", "Level 4+", "+1 to chosen ability score and gain Saving Throw proficiency in that ability", 20, true },
        { "Ritual Caster",             "General", "Level 4+, INT/WIS/CHA 13+", "+1 INT/WIS/CHA; Learn PB Level-1 Ritual spells; cast any Ritual in normal casting time 1/Long Rest", 20, true },
        { "Sentinel",                  "General", "Level 4+, STR/DEX 13+", "+1 STR or DEX; Reaction attack when adjacent ally is attacked; Opportunity Attack drops speed to 0", 20, true },
        { "Shadow-Touched",            "General", "Level 4+", "+1 INT/WIS/CHA; Learn Invisibility + 1 Level-1 Illusion/Necromancy spell (1 free cast/Long Rest)", 20, true },
        { "Sharpshooter",              "General", "Level 4+, DEX 13+", "+1 DEX; Ignore Half/Three-Quarters Cover; no melee Disadvantage; shoot at Long Range without Disadvantage", 20, true },
        { "Shield Master",             "General", "Level 4+, Shield Training", "+1 STR; Bash target 5 ft/Prone after Attack; Reaction to take 0 damage on successful DEX save", 20, true },
        { "Skill Expert",              "General", "Level 4+", "+1 to any ability score; +1 Skill proficiency; +1 Skill Expertise", 20, true },
        { "Skulker",                   "General", "Level 4+, DEX 13+", "+1 DEX; 10 ft Blindsight; missing from Hidden doesn't reveal you; Advantage on Stealth in combat", 20, true },
{ "Slasher",                   "General", "Level 4+", "+1 STR or DEX; Reduce target speed by 10 ft on Slashing hit 1/turn; Slashing crits impose Disadvantage", 20, true },
{ "Spell Sniper",              "General", "Level 4+, Spellcasting", "+1 INT/WIS/CHA; Ignore Half/Three-Quarters Cover; no melee Disadvantage on spell attacks; +60 ft range", 20, true },
{ "Telekinetic",               "General", "Level 4+", "+1 INT/WIS/CHA; Invisible Mage Hand (+30 ft range); Bonus Action 5-ft telekinetic shove (STR save)", 20, true },
{ "Telepathic",                "General", "Level 4+", "+1 INT/WIS/CHA; 60-ft two-way telepathy; cast Detect Thoughts 1/Long Rest without slot", 20, true },
{ "War Caster",                "General", "Level 4+, Spellcasting", "+1 INT/WIS/CHA; Advantage on Concentration saves; cast spell as Opportunity Attack; somatic with hands full", 20, true },
{ "Weapon Master",             "General", "Level 4+", "+1 STR or DEX; Gain Weapon Mastery property of 1 Simple or Martial weapon (swappable on Long Rest)", 20, true }
    };
    return generalFeats;
}
// All 12 official 2024 PHB Epic Boon Feats (Level 19+, each grants +1 ASI up to 30)
const std::vector<FeatEntry>& FeatDatabase::getEpicBoons() {
    static const std::vector<FeatEntry> epicBoons = {
        { "Boon of Combat Prowess",     "Epic Boon", "Level 19+", "+1 any stat (max 30); Once per turn when you miss an attack roll, you can hit instead", 30, true },
        { "Boon of Dimensional Travel", "Epic Boon", "Level 19+", "+1 any stat (max 30); Teleport up to 30 ft immediately after taking Attack or Magic action", 30, true },
        { "Boon of Energy Resistance",  "Epic Boon", "Level 19+", "+1 any stat (max 30); Resistance to 2 damage types (swappable on Long Rest); Reaction to redirect damage", 30, true },
        { "Boon of Fate",               "Epic Boon", "Level 19+", "+1 any stat (max 30); Roll 2d4 to boost or penalize a d20 Test within 60 ft (recharges on Initiative/rest)", 30, true },
        { "Boon of Fortitude",          "Epic Boon", "Level 19+", "+1 any stat (max 30); +40 Max HP; once per turn heal +CON mod when regaining HP", 30, true },
        { "Boon of Irresistible Offense","Epic Boon","Level 19+", "+1 STR or DEX (max 30); Ignore Bludgeoning/Piercing/Slashing Resistance; deal extra damage equal to stat on 20", 30, true },
        { "Boon of Recovery",           "Epic Boon", "Level 19+", "+1 any stat (max 30); Pool of 10d10 healing dice (Bonus Action); drop to 1 HP instead of 0 once/Long Rest", 30, true },
        { "Boon of Skill",              "Epic Boon", "Level 19+", "+1 any stat (max 30); Gain proficiency in ALL 18 skills and Expertise in 1 skill", 30, true },
        { "Boon of Speed",              "Epic Boon", "Level 19+", "+1 any stat (max 30); +30 ft Speed; Disengage as a Bonus Action", 30, true },
        { "Boon of Spell Recall",       "Epic Boon", "Level 19+, Spellcasting", "+1 INT/WIS/CHA (max 30); Whenever you cast a L1-4 spell, roll 1d4—if it matches slot level, slot isn't expended", 30, true },
        { "Boon of the Night Spirit",   "Epic Boon", "Level 19+", "+1 any stat (max 30); Bonus Action: Become Invisible in Dim Light/Darkness; Resistance to all damage except Psychic/Radiant", 30, true },
        { "Boon of Truesight",          "Epic Boon", "Level 19+", "+1 any stat (max 30); Gain Truesight out to 60 feet", 30, true }
    };
    return epicBoons;
}

// Interactive Feat & Epic Boon browser
void FeatDatabase::openFeatMenu(Character& c) {
    int choice = 0;
    while (true) {
        std::cout << "\n========================================================\n";
        std::cout << "          D&D 2024 FEATS & EPIC BOONS SELECTOR          \n";
        std::cout << "========================================================\n";
        std::cout << " 1. Browse Origin Feats (10 Feats - Level 1+)\n";
        std::cout << " 2. Browse Fighting Style Feats (10 Feats)\n";
        std::cout << " 3. Browse General Feats (43 Feats - Level 4+, +1 ASI)\n";
        std::cout << " 4. Browse Epic Boon Feats (12 Boons - Level 19+, +1 ASI up to 30)\n";
        std::cout << " 5. Manually Type a Custom / Homebrew Feat\n";
        std::cout << " 6. Finish Feat Selection\n";
        std::cout << "Enter choice (1-6): ";

        if (!(std::cin >> choice) || choice < 1 || choice > 6) {
            std::cout << "Invalid selection. Please enter a number from 1 to 6.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 6) break;

        switch (choice) {
        case 1: browseAndPickFeat(c, getOriginFeats(), "Origin Feats"); break;
        case 2: browseAndPickFeat(c, getFightingStyleFeats(), "Fighting Style Feats"); break;
        case 3: browseAndPickFeat(c, getGeneralFeats(), "General Feats (Level 4+)"); break;
        case 4: browseAndPickFeat(c, getEpicBoons(), "Epic Boon Feats (Level 19+)"); break;
        case 5: addCustomFeat(c); break;
        }
    }

    // Recalculate AC in case ability scores changed
    c.armorClass = calculateAC(c);
}

// Displays a feat list, adds the chosen feat to c.features, and applies +1 ASI / special effects
void FeatDatabase::browseAndPickFeat(Character& c, const std::vector<FeatEntry>& pool, const std::string& title) {
    std::cout << "\n--- " << title << " ---\n";
    for (size_t i = 0; i < pool.size(); ++i) {
        std::cout << " " << (i + 1) << ". " << pool[i].name
            << " [" << pool[i].prerequisite << "] - " << pool[i].summary << "\n";
    }
    std::cout << "Enter feat number (1-" << pool.size() << ", or 0 to cancel): ";

    size_t idx = 0;
    if (std::cin >> idx && idx >= 1 && idx <= pool.size()) {
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        const FeatEntry& chosen = pool[idx - 1];

        c.features.push_back("Feat (" + chosen.category + "): " + chosen.name + " - " + chosen.summary);
        std::cout << "Added Feat: " << chosen.name << "\n";

        // Apply automatic mechanical effects for key feats
        if (chosen.name == "Tough") {
            c.hp += (2 * c.level);
        }
        else if (chosen.name == "Boon of Fortitude") {
            c.hp += 40;
        }
        else if (chosen.name == "Boon of Skill") {
            c.skillProfs = {
                "Acrobatics", "Animal Handling", "Arcana", "Athletics", "Deception", "History",
                "Insight", "Intimidation", "Investigation", "Medicine", "Nature", "Perception",
                "Performance", "Persuasion", "Religion", "Sleight of Hand", "Stealth", "Survival"
            };
        }

        // Prompt for +1 Ability Score Increase if the General Feat or Epic Boon grants one
        if (chosen.grantsAsi) {
            applyFeatAsi(c, chosen.maxScoreCap);
            if (chosen.name == "Ability Score Improvement") {
                std::cout << "(Ability Score Improvement grants a second +1 ASI!)\n";
                applyFeatAsi(c, chosen.maxScoreCap);
            }
        }
    }
    else {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Prompts the user to apply a +1 Ability Score Increase up to maxCap (20 for General, 30 for Epic Boons)
void FeatDatabase::applyFeatAsi(Character& c, int maxCap) {
    const std::array<std::string, ABILITY_COUNT> statNames = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };
    int statChoice = 0;

    while (true) {
        std::cout << "Choose Ability Score for +1 Bonus (cap " << maxCap << "):\n";
        for (int i = 0; i < ABILITY_COUNT; ++i) {
            std::cout << " " << (i + 1) << ". " << statNames[i] << " (Current: " << c.scores[i] << ")\n";
        }
        std::cout << "Enter choice (1-6): ";
        if (std::cin >> statChoice && statChoice >= 1 && statChoice <= 6) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            int idx = statChoice - 1;
            c.scores[idx] = std::min(maxCap, c.scores[idx] + 1);
            std::cout << statNames[idx] << " is now " << c.scores[idx] << "!\n";
            break;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Allows the user to manually enter any custom or homebrew feat
void FeatDatabase::addCustomFeat(Character& c) {
    std::string featName;
    std::string featDesc;
    char addAsi = 'n';

    std::cout << "\n--- Manual Custom Feat Entry ---\n";
    std::cout << "Feat Name: ";
    std::getline(std::cin, featName);
    if (featName.empty()) return;

    std::cout << "Feat Description / Mechanical Effect: ";
    std::getline(std::cin, featDesc);

    c.features.push_back("Custom Feat: " + featName + (featDesc.empty() ? "" : " - " + featDesc));
    std::cout << "Added Custom Feat: " << featName << "\n";

    std::cout << "Does this feat grant a +1 Ability Score Increase? (y/n): ";
    std::cin >> addAsi;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    if (addAsi == 'y' || addAsi == 'Y') {
        applyFeatAsi(c, 20);
    }
}

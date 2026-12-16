#include "Class.h"
#include "ItemDatabase.h"
#include "FeatDatabase.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>
#include <iomanip>
#include <functional>
#include <sstream>

// Rolls 4D6s, drops the lowest, and returns the sum of the highest three
int roll4d6DropLowest(std::mt19937& rng) {
    std::uniform_int_distribution<int> d6(1, 6);
    std::array<int, 4> rolls = { d6(rng), d6(rng), d6(rng), d6(rng) };
    std::sort(rolls.begin(), rolls.end()); // Sort ascending so index 0 is the lowest roll
    return std::accumulate(rolls.begin() + 1, rolls.end(), 0); // Sum indices 1, 2, and 3
}

// Calculates the standard DnD ability modifier from an ability score 
int getModifier(int score) {
    return (int)std::floor((score - 10) / 2.0);
}

// Converts a CharacterClass enum into a human-readable class name
std::string getClassName(CharacterClass cClass) {
    switch (cClass) {
    case CharacterClass::Barbarian: return "Barbarian";
    case CharacterClass::Bard:      return "Bard";
    case CharacterClass::Cleric:    return "Cleric";
    case CharacterClass::Druid:     return "Druid";
    case CharacterClass::Fighter:   return "Fighter";
    case CharacterClass::Monk:      return "Monk";
    case CharacterClass::Paladin:   return "Paladin";
    case CharacterClass::Ranger:    return "Ranger";
    case CharacterClass::Rogue:     return "Rogue";
    case CharacterClass::Sorcerer:  return "Sorcerer";
    case CharacterClass::Warlock:   return "Warlock";
    case CharacterClass::Wizard:    return "Wizard";
    default:                        return "Adventurer";
    }
}

// Returns 5 fixed-width (13-char) ASCII art rows identifying the character's class
std::array<std::string, 5> getClassAsciiArt(CharacterClass cClass) {
    switch (cClass) {
    case CharacterClass::Barbarian:
        return {
            R"(   /\_/\     )",
            R"(  ( > < ) _  )",
            R"(   /|_|\=(_)=)",
            R"(  / | | \ |  )",
            R"( [BARBARIAN] )"
        };
    case CharacterClass::Bard:
        return {
            R"(     _       )",
            R"(    / \      )",
            R"(   |o o| /)  )",
            R"(    \_/==((  )",
            R"(   [ BARD ]  )"
        };
    case CharacterClass::Cleric:
        return {
            R"(      |      )",
            R"(    --+--    )",
            R"(      |      )",
            R"(   |_____|   )",
            R"(  [ CLERIC ] )"
        };
    case CharacterClass::Druid:
        return {
            R"(     .-.     )",
            R"(    (   )    )",
            R"(   '-.-'-'   )",
            R"(     \|/     )",
            R"(   [ DRUID ] )"
        };
    case CharacterClass::Fighter:
        return {
            R"(      ^      )",
            R"(     /|\     )",
            R"(     | |     )",
            R"(    ==+==    )",
            R"(  [ FIGHTER] )"
        };
    case CharacterClass::Monk:
        return {
            R"(     (_)     )",
            R"(    --|--    )",
            R"(     / \     )",
            R"(    _/ \_    )",
            R"(   [ MONK ]  )"
        };
    case CharacterClass::Paladin:
        return {
            R"(    _____    )",
            R"(   |  |  |   )",
            R"(   |--+--|   )",
            R"(    \_|_/    )",
            R"(  [ PALADIN] )"
        };
    case CharacterClass::Ranger:
        return {
            R"(     (\      )",
            R"(      \\     )",
            R"(   ===>>-->  )",
            R"(      //     )",
            R"(  [ RANGER ] )"
        };
    case CharacterClass::Rogue:
        return {
            R"(     /\      )",
            R"(    /  \     )",
            R"(    |  |     )",
            R"(   ==++==    )",
            R"(   [ ROGUE ] )"
        };
    case CharacterClass::Sorcerer:
        return {
            R"(    *  *     )",
            R"(   ( /\ )    )",
            R"(    \  /     )",
            R"(     ||      )",
            R"(  [SORCERER] )"
        };
    case CharacterClass::Warlock:
        return {
            R"(     .-.     )",
            R"(    ( o )    )",
            R"(     '-'     )",
            R"(   * /|\ *   )",
            R"(  [ WARLOCK] )"
        };
    case CharacterClass::Wizard:
        return {
            R"(      /\     )",
            R"(     /  \    )",
            R"(   _/____\_  )",
            R"(    (o  o)   )",
            R"(  [ WIZARD ] )"
        };
    default:
        return {
            R"(             )",
            R"(    [ ? ]    )",
            R"(             )",
            R"(             )",
            R"( [ADVENTURER])"
        };
    }
}

//ArmorType enum to a display string showing armor name and weight category
std::string getArmorName(ArmorType armor) {
    switch (armor) {
    case ArmorType::Unarmored:      return "Unarmored";
    case ArmorType::Leather:        return "Leather Armor (Light)";
    case ArmorType::StuddedLeather: return "Studded Leather (Light)";
    case ArmorType::Hide:           return "Hide Armor (Medium)";
    case ArmorType::ChainShirt:     return "Chain Shirt (Medium)";
    case ArmorType::ScaleMail:      return "Scale Mail (Medium)";
    case ArmorType::Breastplate:    return "Breastplate (Medium)";
    case ArmorType::HalfPlate:      return "Half Plate (Medium)";
    case ArmorType::RingMail:       return "Ring Mail (Heavy)";
    case ArmorType::ChainMail:      return "Chain Mail (Heavy)";
    case ArmorType::Splint:         return "Splint Armor (Heavy)";
    case ArmorType::Plate:          return "Plate Armor (Heavy)";
    default:                        return "Unarmored";
    }
}

// Character Background enum display name
std::string getBackgroundName(CharacterBackground bg) {
    switch (bg) {
    case CharacterBackground::Acolyte:  return "Acolyte";
    case CharacterBackground::Criminal: return "Criminal";
    case CharacterBackground::Guard:    return "Guard";
    case CharacterBackground::Guide:    return "Guide";
    case CharacterBackground::Sage:     return "Sage";
    case CharacterBackground::Soldier:  return "Soldier";
    default:                            return "Adventurer";
    }
}

//Origin Feat Enum, its name and brief summary
std::string getOriginFeatName(OriginFeat feat) {
    switch (feat) {
    case OriginFeat::Alert:          return "Alert (+PB to Initiative, swap Initiative with willing ally)";
    case OriginFeat::MagicInitiate:  return "Magic Initiate (2 Cantrips + 1 Level-1 Spell, 1 free cast/Long Rest)";
    case OriginFeat::SavageAttacker: return "Savage Attacker (Roll weapon damage dice twice 1/turn, use either)";
    case OriginFeat::Tough:          return "Tough (+2 Max HP per character level)";
    default:                         return "Origin Feat";
    }
}

//a numbered menu of all 12 classes 
CharacterClass chooseClass() {
    int choice = 0;

    while (true) {
        std::cout << "\nChoose a Class:\n";
        std::cout << " 1. Barbarian (d12 Hit Die)\n";
        std::cout << " 2. Bard      (d8 Hit Die)\n";
        std::cout << " 3. Cleric    (d8 Hit Die)\n";
        std::cout << " 4. Druid     (d8 Hit Die)\n";
        std::cout << " 5. Fighter   (d10 Hit Die)\n";
        std::cout << " 6. Monk      (d8 Hit Die)\n";
        std::cout << " 7. Paladin   (d10 Hit Die)\n";
        std::cout << " 8. Ranger    (d10 Hit Die)\n";
        std::cout << " 9. Rogue     (d8 Hit Die)\n";
        std::cout << "10. Sorcerer  (d6 Hit Die)\n";
        std::cout << "11. Warlock   (d8 Hit Die)\n";
        std::cout << "12. Wizard    (d6 Hit Die)\n";
        std::cout << "Enter choice (1-12): ";

        // Ensure input is within range of 1-12, then clear trailing newline
        if (std::cin >> choice && choice >= 1 && choice <= 12) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return (CharacterClass)choice;
        }

        //Reset stream and flushs invalid input
        std::cout << "Invalid selection. Please enter a number from 1 to 12.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

//The 4 official DnS PHB 5e (2024) subclasses for each class
std::string chooseSubclass(CharacterClass cClass) {
    std::array<std::string, 4> options;

    switch (cClass) {
    case CharacterClass::Barbarian:
        options = { "Path of the Berserker", "Path of the Wild Heart", "Path of the World Tree", "Path of the Zealot" };
        break;
    case CharacterClass::Bard:
        options = { "College of Dance", "College of Glamour", "College of Lore", "College of Valor" };
        break;
    case CharacterClass::Cleric:
        options = { "Life Domain", "Light Domain", "Trickery Domain", "War Domain" };
        break;
    case CharacterClass::Druid:
        options = { "Circle of the Land", "Circle of the Moon", "Circle of the Sea", "Circle of the Stars" };
        break;
    case CharacterClass::Fighter:
        options = { "Battle Master", "Champion", "Eldritch Knight", "Psi Warrior" };
        break;
    case CharacterClass::Monk:
        options = { "Warrior of Mercy", "Warrior of Shadow", "Warrior of the Elements", "Warrior of the Open Hand" };
        break;
    case CharacterClass::Paladin:
        options = { "Oath of Devotion", "Oath of Glory", "Oath of the Ancients", "Oath of Vengeance" };
        break;
    case CharacterClass::Ranger:
        options = { "Beast Master", "Fey Wanderer", "Gloom Stalker", "Hunter" };
        break;
    case CharacterClass::Rogue:
        options = { "Arcane Trickster", "Assassin", "Soulknife", "Thief" };
        break;
    case CharacterClass::Sorcerer:
        options = { "Aberrant Sorcery", "Clockwork Sorcery", "Draconic Sorcery", "Wild Magic Sorcery" };
        break;
    case CharacterClass::Warlock:
        options = { "Archfey Patron", "Celestial Patron", "Fiend Patron", "Great Old One Patron" };
        break;
    case CharacterClass::Wizard:
        options = { "Abjurer", "Diviner", "Evoker", "Illusionist" };
        break;
    }
    int choice = 0;
    while (true) {
        std::cout << "\nChoose a 2024 " << getClassName(cClass) << " Subclass:\n";
        for (int i = 0; i < 4; ++i) {
            std::cout << (i + 1) << ". " << options.at(i) << "\n";
        }
        std::cout << "Enter choice (1-4): ";
        if (std::cin >> choice && choice >= 1 && choice <= 4) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return options.at(choice - 1); // Convert 1-based user choice to 0-based array index
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 4.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
//The menu of 2024 backgrounds
CharacterBackground chooseBackground() {
    int choice = 0;
    while (true) {
        std::cout << "\nChoose a 2024 Background:\n";
        std::cout << " 1. Acolyte  (+2 WIS, +1 INT | Origin Feat: Magic Initiate)\n";
        std::cout << " 2. Criminal (+2 DEX, +1 CON | Origin Feat: Alert)\n";
        std::cout << " 3. Guard    (+2 STR, +1 WIS | Origin Feat: Alert)\n";
        std::cout << " 4. Guide    (+2 DEX, +1 WIS | Origin Feat: Magic Initiate)\n";
        std::cout << " 5. Sage     (+2 INT, +1 WIS | Origin Feat: Magic Initiate)\n";
        std::cout << " 6. Soldier  (+2 STR, +1 CON | Origin Feat: Savage Attacker)\n";
        std::cout << "Enter choice (1-6): ";
        if (std::cin >> choice && choice >= 1 && choice <= 6) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return static_cast<CharacterBackground>(choice);
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 6.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
//Human characters get to pick a second Origin Feat,
//Stopped from selecting the same feat.
OriginFeat chooseExtraOriginFeat(OriginFeat alreadyChosen) {
    int choice = 0;
    while (true) {
        std::cout << "\nHuman Versatile Trait! Choose a Bonus Origin Feat:\n";
        std::cout << " 1. Alert          (+Proficiency Bonus to Initiative)\n";
        std::cout << " 2. Magic Initiate (Bonus Cantrips & Level 1 Spell)\n";
        std::cout << " 3. Savage Attacker (Reroll weapon damage dice once per turn)\n";
        std::cout << " 4. Tough          (+2 HP per character level)\n";
        std::cout << "Enter choice (1-4): ";
        if (std::cin >> choice && choice >= 1 && choice <= 4) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            OriginFeat picked = static_cast<OriginFeat>(choice);
            // Reject duplicate Origin Feats and re-prompt
            if (picked == alreadyChosen) {
                std::cout << "You already have that Origin Feat from your Background! Pick a different one.\n";
                continue;
            }
            return picked;
        }
        // Clear invalid input and flushes the stream buffer
        std::cout << "Invalid selection. Please enter a number from 1 to 4.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
//Ask the user to enter a valid number between 1 and 20
int chooseLevel() {
    int level = 1;
    while (true) {
        std::cout << "\nEnter Character Level (1-20): ";
        if (std::cin >> level && level >= 1 && level <= 20) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return level;
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 20.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
// Displays armor options.
ArmorType chooseArmor(bool& hasShield) {
    int choice = 0;
    ArmorType chosen = ArmorType::Unarmored;
    // Loop until a valid armor option (1-12) is entered
    while (true) {
        std::cout << "\nChoose Armor:\n";
        std::cout << " 1. Unarmored       (10 + DEX, or Class Unarmored Defense)\n";
        std::cout << " 2. Leather         (11 + DEX)\n";
        std::cout << " 3. Studded Leather (12 + DEX)\n";
        std::cout << " 4. Hide            (12 + DEX, max +2)\n";
        std::cout << " 5. Chain Shirt     (13 + DEX, max +2)\n";
        std::cout << " 6. Scale Mail      (14 + DEX, max +2)\n";
        std::cout << " 7. Breastplate     (14 + DEX, max +2)\n";
        std::cout << " 8. Half Plate      (15 + DEX, max +2)\n";
        std::cout << " 9. Ring Mail       (14 Heavy)\n";
        std::cout << "10. Chain Mail      (16 Heavy)\n";
        std::cout << "11. Splint          (17 Heavy)\n";
        std::cout << "12. Plate           (18 Heavy)\n";
        std::cout << "Enter choice (1-12): ";
        if (std::cin >> choice && choice >= 1 && choice <= 12) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            chosen = (ArmorType)choice;
            break;
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 12.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    // Ask whether to equip a shield.
    char shieldChoice = 'n';
    std::cout << "Equip a Shield (+2 AC)? (y/n): ";
    std::cin >> shieldChoice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    hasShield = (shieldChoice == 'y' || shieldChoice == 'Y');
    return chosen;
}
// Calculates the Armor Class (AC) based on armor, Dexterity, Unarmored Defense, and shield
int calculateAC(const Character& c) {
    // Pre-calculate relevant ability modifiers
    int dexMod = getModifier(c.scores.at(DEX));
    int conMod = getModifier(c.scores.at(CON));
    int wisMod = getModifier(c.scores.at(WIS));
    int chaMod = getModifier(c.scores.at(CHA));
    // Default baseline AC
    int ac = 10 + dexMod;
    switch (c.armor) {
    case ArmorType::Unarmored:
        // Apply 2024 class/subclass Unarmored Defense formulas, if eligible
        if (c.charClass == CharacterClass::Barbarian) {
            ac = 10 + dexMod + conMod;
        }
        else if (c.charClass == CharacterClass::Monk && !c.hasShield) {
            // Monk Unarmored Defense only applies when not using a shield
            ac = 10 + dexMod + wisMod;
        }
        else if (c.subclass == "Draconic Sorcery") {
            ac = 10 + dexMod + chaMod;
        }
        break;
        // Light Armor: Base AC + Dexterity modifier
    case ArmorType::Leather:        ac = 11 + dexMod; break;
    case ArmorType::StuddedLeather: ac = 12 + dexMod; break;
        // Medium Armor: Base AC + Dexterity modifier, capped at +2
    case ArmorType::Hide:           ac = 12 + std::min(dexMod, 2); break;
    case ArmorType::ChainShirt:     ac = 13 + std::min(dexMod, 2); break;
    case ArmorType::ScaleMail:      ac = 14 + std::min(dexMod, 2); break;
    case ArmorType::Breastplate:    ac = 14 + std::min(dexMod, 2); break;
    case ArmorType::HalfPlate:      ac = 15 + std::min(dexMod, 2); break;
        // Heavy Armor: Flat AC (no modifier applied)
    case ArmorType::RingMail:       ac = 14; break;
    case ArmorType::ChainMail:      ac = 16; break;
    case ArmorType::Splint:         ac = 17; break;
    case ArmorType::Plate:          ac = 18; break;
    }
    // Add +2 AC bonus if a shield is equipped
    if (c.hasShield) {
        ac += 2;
    }
    return ac;
}
// Helper returning effective caster levels contributed by a single class/subclass under 2024 rules
int getEffectiveCasterLevels(CharacterClass cls, const std::string& sub, int clsLvl) {
    if (clsLvl <= 0) return 0;
    switch (cls) {
    case CharacterClass::Bard:
    case CharacterClass::Cleric:
    case CharacterClass::Druid:
    case CharacterClass::Sorcerer:
    case CharacterClass::Wizard:
        return clsLvl; // Full caster: 1x level
    case CharacterClass::Paladin:
    case CharacterClass::Ranger:
        return (clsLvl + 1) / 2; // 2024 Half caster: half level rounded up
    default:
        if ((sub == "Eldritch Knight" || sub == "Arcane Trickster") && clsLvl >= 3) {
            return clsLvl / 3; // 1/3 caster starting at level 3
        }
        return 0;
    }
}

// Populates the character's 9 spell slot levels (supporting both single-class and 2024 Multiclassing)
void applySpellSlots(Character& c) {
    c.spellSlots.fill(0);

    static const std::array<std::array<int, 9>, 20> fullCasterTable = { {
    { 2,0,0,0,0,0,0,0,0 },{ 3,0,0,0,0,0,0,0,0 },{ 4,2,0,0,0,0,0,0,0 },{ 4,3,0,0,0,0,0,0,0 },
    { 4,3,2,0,0,0,0,0,0 },{ 4,3,3,0,0,0,0,0,0 },{ 4,3,3,1,0,0,0,0,0 },{ 4,3,3,2,0,0,0,0,0 },
    { 4,3,3,3,1,0,0,0,0 },{ 4,3,3,3,2,0,0,0,0 },{ 4,3,3,3,2,1,0,0,0 },{ 4,3,3,3,2,1,0,0,0 },
    { 4,3,3,3,2,1,1,0,0 },{ 4,3,3,3,2,1,1,0,0 },{ 4,3,3,3,2,1,1,1,0 },{ 4,3,3,3,2,1,1,1,0 },
    { 4,3,3,3,2,1,1,1,1 },{ 4,3,3,3,3,1,1,1,1 },{ 4,3,3,3,3,2,1,1,1 },{ 4,3,3,3,3,2,2,1,1 }
    } };

    // Calculate combined effective spellcaster levels across primary and secondary classes
    int effCasterLvl = getEffectiveCasterLevels(c.charClass, c.subclass, c.level);
    if (c.isMulticlass) {
        effCasterLvl += getEffectiveCasterLevels(c.secondClass, c.secondSubclass, c.secondLevel);
    }

    if (effCasterLvl > 0) {
        effCasterLvl = std::min(20, effCasterLvl);
        c.spellSlots = fullCasterTable[effCasterLvl - 1];
    }

    // Add Warlock Pact Magic slots separately if either primary or secondary class is Warlock
    int warlockLvl = (c.charClass == CharacterClass::Warlock) ? c.level
        : (c.isMulticlass && c.secondClass == CharacterClass::Warlock) ? c.secondLevel
        : 0;
    if (warlockLvl > 0) {
        int pactCount = (warlockLvl == 1) ? 1 : (warlockLvl <= 10) ? 2 : (warlockLvl <= 16) ? 3 : 4;
        int pactLevel = std::min(5, (warlockLvl + 1) / 2);
        c.spellSlots[pactLevel - 1] += pactCount;
    }
}

//Background ability score increases (capped at 20) and assigns Origin Feats
void applyBackgroundAndFeats(Character& c) {
    c.originFeats.clear();
    OriginFeat bgFeat = OriginFeat::SavageAttacker;
    // Apply 2024 Background +2 / +1 Ability Score Increases (capped at 20) & corresponding Origin Feat
    switch (c.background) {
    case CharacterBackground::Acolyte:
        c.scores[WIS] = std::min(20, c.scores[WIS] + 2);
        c.scores[INT] = std::min(20, c.scores[INT] + 1);
        bgFeat = OriginFeat::MagicInitiate;
        break;
    case CharacterBackground::Criminal:
        c.scores[DEX] = std::min(20, c.scores[DEX] + 2);
        c.scores[CON] = std::min(20, c.scores[CON] + 1);
        bgFeat = OriginFeat::Alert;
        break;
    case CharacterBackground::Guard:
        c.scores[STR] = std::min(20, c.scores[STR] + 2);
        c.scores[WIS] = std::min(20, c.scores[WIS] + 1);
        bgFeat = OriginFeat::Alert;
        break;
    case CharacterBackground::Guide:
        c.scores[DEX] = std::min(20, c.scores[DEX] + 2);
        c.scores[WIS] = std::min(20, c.scores[WIS] + 1);
        bgFeat = OriginFeat::MagicInitiate;
        break;
    case CharacterBackground::Sage:
        c.scores[INT] = std::min(20, c.scores[INT] + 2);
        c.scores[WIS] = std::min(20, c.scores[WIS] + 1);
        bgFeat = OriginFeat::MagicInitiate;
        break;
    case CharacterBackground::Soldier:
        c.scores[STR] = std::min(20, c.scores[STR] + 2);
        c.scores[CON] = std::min(20, c.scores[CON] + 1);
        bgFeat = OriginFeat::SavageAttacker;
        break;
    }
    //Store the Origin Feat
    c.originFeats.push_back(bgFeat);
    // Humans gain a second, non-duplicate Origin Feat via their Versatile trait
    if (c.race == CharacterRace::Human) {
        c.originFeats.push_back(chooseExtraOriginFeat(bgFeat));
    }
}
// Assigns Saving Throw and Skill proficiencies from Background, Class, Species, and high-level features
void applyProficiencies(Character& c, std::mt19937& rng) {
    // Reset all saving throws and skill proficiencies before populating
    c.savingThrowProfs.fill(false);
    c.skillProfs.clear();
    //Insert a skill only if the character isn't already proficient in it
    auto addSkill = [&](const std::string& skill) {
        if (std::find(c.skillProfs.begin(), c.skillProfs.end(), skill) == c.skillProfs.end()) {
            c.skillProfs.push_back(skill);
        }
        };
    // 1. Background Skill Proficiencies 
    switch (c.background) {
    case CharacterBackground::Acolyte:
        addSkill("Insight");
        addSkill("Religion");
        break;
    case CharacterBackground::Criminal:
        addSkill("Sleight of Hand");
        addSkill("Stealth");
        break;
    case CharacterBackground::Guard:
        addSkill("Athletics");
        addSkill("Perception");
        break;
    case CharacterBackground::Guide:
        addSkill("Stealth");
        addSkill("Survival");
        break;
    case CharacterBackground::Sage:
        addSkill("Arcana");
        addSkill("History");
        break;
    case CharacterBackground::Soldier:
        addSkill("Athletics");
        addSkill("Intimidation");
        break;
    }
    // 2. Class Saving Throws & Class Skill Pool 
    std::vector<std::string> classSkillPool;
    size_t classSkillCount = 2;
    switch (c.charClass) {
    case CharacterClass::Barbarian:
        c.savingThrowProfs[STR] = true;
        c.savingThrowProfs[CON] = true;
        classSkillPool = { "Animal Handling", "Athletics", "Intimidation", "Nature", "Perception", "Survival" };
        break;
    case CharacterClass::Bard:
        c.savingThrowProfs[DEX] = true;
        c.savingThrowProfs[CHA] = true;
        classSkillCount = 3;
        classSkillPool = { "Acrobatics", "Arcana", "Deception", "History", "Insight", "Intimidation", "Performance", "Persuasion", "Sleight of Hand", "Stealth" };
        break;
    case CharacterClass::Cleric:
        c.savingThrowProfs[WIS] = true;
        c.savingThrowProfs[CHA] = true;
        classSkillPool = { "History", "Insight", "Medicine", "Persuasion", "Religion" };
        break;
    case CharacterClass::Druid:
        c.savingThrowProfs[INT] = true;
        c.savingThrowProfs[WIS] = true;
        classSkillPool = { "Arcana", "Animal Handling", "Insight", "Medicine", "Nature", "Perception", "Religion", "Survival" };
        break;
    case CharacterClass::Fighter:
        c.savingThrowProfs[STR] = true;
        c.savingThrowProfs[CON] = true;
        classSkillPool = { "Acrobatics", "Animal Handling", "Athletics", "History", "Insight", "Intimidation", "Persuasion", "Perception", "Survival" };
        break;
    case CharacterClass::Monk:
        c.savingThrowProfs[STR] = true;
        c.savingThrowProfs[DEX] = true;
        classSkillPool = { "Acrobatics", "Athletics", "History", "Insight", "Religion", "Stealth" };
        break;
    case CharacterClass::Paladin:
        c.savingThrowProfs[WIS] = true;
        c.savingThrowProfs[CHA] = true;
        classSkillPool = { "Athletics", "Insight", "Intimidation", "Medicine", "Persuasion", "Religion" };
        break;
    case CharacterClass::Ranger:
        c.savingThrowProfs[STR] = true;
        c.savingThrowProfs[DEX] = true;
        classSkillCount = 3;
        classSkillPool = { "Animal Handling", "Athletics", "Insight", "Investigation", "Nature", "Perception", "Stealth", "Survival" };
        break;
    case CharacterClass::Rogue:
        c.savingThrowProfs[DEX] = true;
        c.savingThrowProfs[INT] = true;
        classSkillCount = 4;
        classSkillPool = { "Acrobatics", "Athletics", "Deception", "Insight", "Intimidation", "Investigation", "Perception", "Persuasion", "Sleight of Hand", "Stealth" };
        break;
    case CharacterClass::Sorcerer:
        c.savingThrowProfs[CON] = true;
        c.savingThrowProfs[CHA] = true;
        classSkillPool = { "Arcana", "Deception", "Insight", "Intimidation", "Persuasion", "Religion" };
        break;
    case CharacterClass::Warlock:
        c.savingThrowProfs[WIS] = true;
        c.savingThrowProfs[CHA] = true;
        classSkillPool = { "Arcana", "Deception", "History", "Intimidation", "Investigation", "Nature", "Religion" };
        break;
    case CharacterClass::Wizard:
        c.savingThrowProfs[INT] = true;
        c.savingThrowProfs[WIS] = true;
        classSkillPool = { "Arcana", "History", "Insight", "Investigation", "Medicine", "Nature", "Religion" };
        break;
    }
    // 3. Human Skill Trait: 
    if (c.race == CharacterRace::Human) {
        classSkillCount += 1;
        classSkillPool.push_back("Perception");
        classSkillPool.push_back("Persuasion");
        classSkillPool.push_back("Stealth");
    }
    // Shuffle the skill pool and add unique skills until reaching 2 (background) + classSkillCount
    std::shuffle(classSkillPool.begin(), classSkillPool.end(), rng);
    size_t targetTotal = 2 + classSkillCount;
    for (const auto& candidate : classSkillPool) {
        if (c.skillProfs.size() >= targetTotal) break;
        addSkill(candidate);
    }
    // 4. High-level class saving throw upgrades
    // Monk Level 14 (Disciplined Survivor): Proficiency in all six saving throws
    if (c.charClass == CharacterClass::Monk && c.level >= 14) {
        c.savingThrowProfs.fill(true);
    }
    // Rogue Level 15 (Slippery Mind): Additional proficiency in Wisdom and Charisma saves
    if (c.charClass == CharacterClass::Rogue && c.level >= 15) {
        c.savingThrowProfs[WIS] = true;
        c.savingThrowProfs[CHA] = true;
    }
    // Alphabetize final skill proficiencies for clean sheet display
    std::sort(c.skillProfs.begin(), c.skillProfs.end());
}
// Populates the character's racial/species traits
void applyRaceFeatures(Character& c) {
    c.raceFeatures.clear();
    int lvl = c.level;
    switch (c.race) {
    case CharacterRace::Dragonborn:
        c.raceFeatures.push_back("Draconic Ancestry, Damage Resistance, Darkvision (60 ft)");
        c.raceFeatures.push_back("Breath Weapon (1d10 elemental cone/line; scales at L5, L11, L17)");
        // Level 5 unlocks Draconic Flight
        if (lvl >= 5) c.raceFeatures.push_back("Draconic Flight (Spectral wings for 10 min once per Long Rest)");
        break;
    case CharacterRace::Dwarf:
        c.raceFeatures.push_back("Darkvision (120 ft), Dwarven Resilience (Poison resistance & save advantage)");
        c.raceFeatures.push_back("Dwarven Toughness (+1 HP per level), Stonecunning (Tremorsense 60 ft)");
        break;
    case CharacterRace::Elf:
        c.raceFeatures.push_back("Darkvision (60 ft), Fey Ancestry (Advantage vs Charmed), Trance (4-hr Long Rest)");
        c.raceFeatures.push_back("Elven Lineage (Drow, High Elf, or Wood Elf cantrip & traits), Keen Senses");
        // Levels 3 and 5 unlock lineage-specific innate spells
        if (lvl >= 3) c.raceFeatures.push_back("Elven Lineage L3 Spell (Faerie Fire, Detect Magic, or Longstrider)");
        if (lvl >= 5) c.raceFeatures.push_back("Elven Lineage L5 Spell (Darkness, Misty Step, or Pass without Trace)");
        break;
    case CharacterRace::Gnome:
        c.raceFeatures.push_back("Darkvision (60 ft), Gnomish Cunning (Advantage on INT, WIS, CHA saves)");
        c.raceFeatures.push_back("Gnomish Lineage (Forest Gnome: Minor Illusion + Speak with Animals; Rock Gnome: Mending + Prestidigitation)");
        break;
    case CharacterRace::Halfling:
        c.raceFeatures.push_back("Brave (Advantage vs Frightened), Halfling Nimbleness (Move through larger creatures)");
        c.raceFeatures.push_back("Luck (Reroll 1s on d20 Tests), Naturally Stealthy");
        break;
    case CharacterRace::Human:
        c.raceFeatures.push_back("Resourceful (Gain Heroic Inspiration after every Long Rest)");
        c.raceFeatures.push_back("Skillful (1 extra Skill proficiency), Versatile (1 extra Origin Feat)");
        break;
    case CharacterRace::Tiefling:
        c.raceFeatures.push_back("Darkvision (60 ft), Otherworldly Presence (Thaumaturgy cantrip)");
        c.raceFeatures.push_back("Fiendish Legacy (Abyssal, Chthonic, or Infernal resistance + cantrip)");
        // Levels 3 and 5 unlock innate spells tied to the chosen Fiendish Legacy
        if (lvl >= 3) c.raceFeatures.push_back("Fiendish Legacy L3 Spell (Ray of Sickness, False Life, or Hellish Rebuke)");
        if (lvl >= 5) c.raceFeatures.push_back("Fiendish Legacy L5 Spell (Hold Person, Ray of Enfeeblement, or Darkness)");
        break;
    default:
        // Fallback traits for legacy/custom lineages (such as Half-Elf or Half-Orc)
        c.raceFeatures.push_back("Darkvision (60 ft), Versatile Ancestry & Lineage Traits");
        break;
    }
}
//PHB 2024 class features 
// Populates all 2024 PHB class features and ASI/Feat milestones for a given class up to `lvl`
void appendFeaturesForClass(
    std::vector<std::string>& outFeatures,
    CharacterClass cls,
    const std::string& sub,
    int lvl,
    const std::string& prefix)
{
    if (lvl <= 0) return;

    // 1. Class-specific Ability Score Improvement (ASI) / Feat milestones
    if (lvl >= 4)  outFeatures.push_back(prefix + "Level 4: Ability Score Improvement / General Feat");
    if (lvl >= 8)  outFeatures.push_back(prefix + "Level 8: Ability Score Improvement / General Feat");
    if (lvl >= 12) outFeatures.push_back(prefix + "Level 12: Ability Score Improvement / General Feat");
    if (lvl >= 16) outFeatures.push_back(prefix + "Level 16: Ability Score Improvement / General Feat");
    if (lvl >= 19) outFeatures.push_back(prefix + "Level 19: Epic Boon Feat");

    // 2. Class-specific progression milestones (including Subclass unlock at Class Level 3)
    switch (cls) {
    case CharacterClass::Barbarian:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Rage, Unarmored Defense, Weapon Mastery (2)");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Danger Sense, Reckless Attack");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Primal Knowledge, Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Extra Attack, Fast Movement (+10 ft)");
        if (lvl >= 7)  outFeatures.push_back(prefix + "Feral Instinct, Instinctive Pounce");
        if (lvl >= 9)  outFeatures.push_back(prefix + "Brutal Strike (+1d10)");
        if (lvl >= 11) outFeatures.push_back(prefix + "Relentless Rage");
        if (lvl >= 13) outFeatures.push_back(prefix + "Improved Brutal Strike");
        if (lvl >= 15) outFeatures.push_back(prefix + "Persistent Rage");
        if (lvl >= 17) outFeatures.push_back(prefix + "Improved Brutal Strike (+2d10)");
        if (lvl >= 18) outFeatures.push_back(prefix + "Indomitable Might");
        if (lvl >= 20) outFeatures.push_back(prefix + "Primal Champion (+4 STR & CON, max 25)");
        break;
    case CharacterClass::Bard:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Bardic Inspiration (d6), Spellcasting");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Expertise (2 skills), Jack of All Trades");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Font of Inspiration (d8, Short Rest recharge)");
        if (lvl >= 7)  outFeatures.push_back(prefix + "Countercharm");
        if (lvl >= 9)  outFeatures.push_back(prefix + "Expertise (2 more skills)");
        if (lvl >= 10) outFeatures.push_back(prefix + "Magical Secrets (Bardic Inspiration d10)");
        if (lvl >= 15) outFeatures.push_back(prefix + "Bardic Inspiration (d12)");
        if (lvl >= 18) outFeatures.push_back(prefix + "Superior Inspiration");
        if (lvl >= 20) outFeatures.push_back(prefix + "Words of Creation (Power Word Heal & Kill)");
        break;
    case CharacterClass::Cleric:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Spellcasting, Divine Order (Protector or Thaumaturge)");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Channel Divinity (Turn Undead / Divine Spark)");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Sear Undead");
        if (lvl >= 7)  outFeatures.push_back(prefix + "Blessed Strikes (Divine Strike or Potent Spellcasting)");
        if (lvl >= 10) outFeatures.push_back(prefix + "Divine Intervention");
        if (lvl >= 14) outFeatures.push_back(prefix + "Improved Blessed Strikes");
        if (lvl >= 20) outFeatures.push_back(prefix + "Greater Divine Intervention");
        break;
    case CharacterClass::Druid:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Spellcasting, Druidic, Primal Order (Magician or Warden)");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Wild Shape, Wild Companion");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Wild Resurgence");
        if (lvl >= 7)  outFeatures.push_back(prefix + "Elemental Fury (Potent Spellcasting or Primal Strike)");
        if (lvl >= 15) outFeatures.push_back(prefix + "Improved Elemental Fury");
        if (lvl >= 18) outFeatures.push_back(prefix + "Beast Spells");
        if (lvl >= 20) outFeatures.push_back(prefix + "Archdruid");
        break;
    case CharacterClass::Fighter:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Fighting Style, Second Wind, Weapon Mastery (3)");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Action Surge (1/rest), Tactical Mind");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Extra Attack, Tactical Shift");
        if (lvl >= 6)  outFeatures.push_back(prefix + "Level 6: Bonus Fighter ASI / Feat");
        if (lvl >= 9)  outFeatures.push_back(prefix + "Indomitable (1/day), Tactical Master");
        if (lvl >= 11) outFeatures.push_back(prefix + "Two Extra Attacks (3 attacks/Action)");
        if (lvl >= 13) outFeatures.push_back(prefix + "Indomitable (2/day), Studied Attacks");
        if (lvl >= 14) outFeatures.push_back(prefix + "Level 14: Bonus Fighter ASI / Feat");
        if (lvl >= 17) outFeatures.push_back(prefix + "Action Surge (2/rest), Indomitable (3/day)");
        if (lvl >= 20) outFeatures.push_back(prefix + "Three Extra Attacks (4 attacks/Action)");
        break;
    case CharacterClass::Monk:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Martial Arts (1d6), Unarmored Defense");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Monk's Focus, Unarmored Movement (+10 ft), Uncanny Metabolism");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Deflect Attacks, Subclass: " + sub);
        if (lvl >= 4)  outFeatures.push_back(prefix + "Slow Fall");
        if (lvl >= 5)  outFeatures.push_back(prefix + "Extra Attack, Stunning Strike, Martial Arts (1d8)");
        if (lvl >= 6)  outFeatures.push_back(prefix + "Empowered Strikes (Force damage)");
        if (lvl >= 7)  outFeatures.push_back(prefix + "Evasion");
        if (lvl >= 9)  outFeatures.push_back(prefix + "Acrobatic Movement");
        if (lvl >= 10) outFeatures.push_back(prefix + "Heightened Focus, Self-Restoration");
        if (lvl >= 11) outFeatures.push_back(prefix + "Martial Arts (1d10)");
        if (lvl >= 13) outFeatures.push_back(prefix + "Deflect Energy");
        if (lvl >= 14) outFeatures.push_back(prefix + "Disciplined Survivor (Proficiency in all saves)");
        if (lvl >= 15) outFeatures.push_back(prefix + "Perfect Focus");
        if (lvl >= 17) outFeatures.push_back(prefix + "Martial Arts (1d12)");
        if (lvl >= 18) outFeatures.push_back(prefix + "Superior Defense");
        if (lvl >= 20) outFeatures.push_back(prefix + "Body and Mind (+4 DEX & WIS, max 25)");
        break;
    case CharacterClass::Paladin:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Lay on Hands, Spellcasting, Weapon Mastery (2)");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Fighting Style, Paladin's Smite (Free Divine Smite 1/day)");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Channel Divinity, Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Extra Attack, Faithful Steed");
        if (lvl >= 6)  outFeatures.push_back(prefix + "Aura of Protection (+CHA to saves)");
        if (lvl >= 9)  outFeatures.push_back(prefix + "Abjure Foes");
        if (lvl >= 10) outFeatures.push_back(prefix + "Aura of Courage");
        if (lvl >= 11) outFeatures.push_back(prefix + "Radiant Strikes (+1d8 Radiant on melee hits)");
        if (lvl >= 14) outFeatures.push_back(prefix + "Restoring Touch");
        if (lvl >= 18) outFeatures.push_back(prefix + "Aura Expansion (30 ft)");
        break;
    case CharacterClass::Ranger:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Spellcasting, Favored Enemy (Free Hunter's Mark), Weapon Mastery (2)");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Deft Explorer, Fighting Style");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Extra Attack");
        if (lvl >= 6)  outFeatures.push_back(prefix + "Roving (+10 ft speed, Climb & Swim speed)");
        if (lvl >= 9)  outFeatures.push_back(prefix + "Expertise (2 skills)");
        if (lvl >= 10) outFeatures.push_back(prefix + "Tireless");
        if (lvl >= 13) outFeatures.push_back(prefix + "Relentless Hunter (Unbreakable Hunter's Mark concentration)");
        if (lvl >= 14) outFeatures.push_back(prefix + "Nature's Veil");
        if (lvl >= 17) outFeatures.push_back(prefix + "Precise Hunter (Advantage vs Hunter's Mark target)");
        if (lvl >= 18) outFeatures.push_back(prefix + "Feral Senses (Blindsight 30 ft)");
        if (lvl >= 20) outFeatures.push_back(prefix + "Foe Slayer (Hunter's Mark die becomes d10)");
        break;
    case CharacterClass::Rogue:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Expertise (2 skills), Sneak Attack (1d6), Thieves' Cant, Weapon Mastery (2)");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Cunning Action");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Steady Aim, Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Cunning Strike, Uncanny Dodge (Sneak Attack 3d6)");
        if (lvl >= 6)  outFeatures.push_back(prefix + "Expertise (2 more skills)");
        if (lvl >= 7)  outFeatures.push_back(prefix + "Evasion, Reliable Talent");
        if (lvl >= 10) outFeatures.push_back(prefix + "Level 10: Bonus Rogue ASI / Feat");
        if (lvl >= 11) outFeatures.push_back(prefix + "Improved Cunning Strike (Sneak Attack 6d6)");
        if (lvl >= 14) outFeatures.push_back(prefix + "Devious Strikes");
        if (lvl >= 15) outFeatures.push_back(prefix + "Slippery Mind (WIS & CHA save proficiency)");
        if (lvl >= 18) outFeatures.push_back(prefix + "Elusive");
        if (lvl >= 20) outFeatures.push_back(prefix + "Stroke of Luck (Sneak Attack 10d6)");
        break;
    case CharacterClass::Sorcerer:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Spellcasting, Innate Sorcery");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Font of Magic (Sorcery Points), Metamagic (2 options)");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Sorcerous Restoration");
        if (lvl >= 7)  outFeatures.push_back(prefix + "Sorcery Incarnate");
        if (lvl >= 10) outFeatures.push_back(prefix + "Metamagic (2 more options)");
        if (lvl >= 17) outFeatures.push_back(prefix + "Metamagic (2 more options)");
        if (lvl >= 20) outFeatures.push_back(prefix + "Arcane Apotheosis");
        break;
    case CharacterClass::Warlock:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Eldritch Invocations (1), Pact Magic");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Magical Cunning, Eldritch Invocations (3 total)");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Eldritch Invocations (5 total)");
        if (lvl >= 9)  outFeatures.push_back(prefix + "Contact Patron, Eldritch Invocations (7 total)");
        if (lvl >= 11) outFeatures.push_back(prefix + "Mystic Arcanum (6th-level spell)");
        if (lvl >= 13) outFeatures.push_back(prefix + "Mystic Arcanum (7th-level spell)");
        if (lvl >= 15) outFeatures.push_back(prefix + "Mystic Arcanum (8th-level spell), Eldritch Invocations (9 total)");
        if (lvl >= 17) outFeatures.push_back(prefix + "Mystic Arcanum (9th-level spell)");
        if (lvl >= 18) outFeatures.push_back(prefix + "Eldritch Invocations (10 total)");
        if (lvl >= 20) outFeatures.push_back(prefix + "Eldritch Master");
        break;
    case CharacterClass::Wizard:
        if (lvl >= 1)  outFeatures.push_back(prefix + "Spellcasting, Ritual Adept, Arcane Recovery");
        if (lvl >= 2)  outFeatures.push_back(prefix + "Scholar (Expertise in an academic skill)");
        if (lvl >= 3)  outFeatures.push_back(prefix + "Subclass: " + sub);
        if (lvl >= 5)  outFeatures.push_back(prefix + "Memorize Spell");
        if (lvl >= 18) outFeatures.push_back(prefix + "Spell Mastery");
        if (lvl >= 20) outFeatures.push_back(prefix + "Signature Spells");
        break;
}
}
// Populates all unlocked features for the primary class (and secondary class if multiclassed)
void applyClassFeatures(Character& c) {
    c.features.clear();

    // Label features with their class name when multiclassed so both progressions are easy to distinguish
    std::string primaryPrefix = c.isMulticlass ? ("[" + getClassName(c.charClass) + "] ") : "";
    appendFeaturesForClass(c.features, c.charClass, c.subclass, c.level, primaryPrefix);

    if (c.isMulticlass && c.secondLevel > 0) {
        std::string secondaryPrefix = "[" + getClassName(c.secondClass) + "] ";
        appendFeaturesForClass(c.features, c.secondClass, c.secondSubclass, c.secondLevel, secondaryPrefix);
    }

    std::sort(c.features.begin(), c.features.end());
} // <-- Make sure there is NO extra std::sort(c.features...) or '}' below this line!

// Template helper to randomly pick `count` unique items from a copy of `pool`
template <typename T>
std::vector<T> pickRandomItems(std::vector<T> pool, size_t count, std::mt19937& rng) {
    if (pool.empty() || count == 0) return {};
    std::shuffle(pool.begin(), pool.end(), rng);
    if (count < pool.size()) {
        pool.resize(count);
    }
    return pool;
}

// Applies active mechanical bonuses from Origin Feats (HP, Initiative, and Magic Initiate spells)
void applyOriginFeatEffects(Character& c) {
    int profBonus = CombatSystem::getProficiencyBonus(c.level);
    // Base Initiative starts as Dexterity modifier before feat bonuses
    c.initiativeBonus = getModifier(c.scores.at(DEX));
    for (OriginFeat feat : c.originFeats) {
        if (feat == OriginFeat::Tough) {
            // Tough grants +2 Max HP per character level
            c.hp += (2 * c.level);
        }
        else if (feat == OriginFeat::Alert) {
            // Alert adds Proficiency Bonus to Initiative rolls
            c.initiativeBonus += profBonus;
        }
        else if (feat == OriginFeat::MagicInitiate) {
            // Grant a spellcasting ability (INT for Sage, otherwise WIS) 
            if (c.spellcastingAbility == SpellAbility::NONE) {
                c.spellcastingAbility = (c.background == CharacterBackground::Sage) ? SpellAbility::INT : SpellAbility::WIS;
            }
            //default Magic Initiate cantrip and 1st-level reaction spell
            c.preparedSpells.push_back({ "Guidance (Magic Initiate)", 0, ActionEconomy::Action,   false, SpellAbility::NONE, "", "Utility", true });
            c.preparedSpells.push_back({ "Shield (Magic Initiate)",   1, ActionEconomy::Reaction, false, SpellAbility::NONE, "", "+5 AC",   false });
        }
    }
}
//The character's prepared/known cantrips and leveled spells
void refreshClassSpells(Character& c, std::mt19937& rng) {
    c.preparedSpells.clear();
    // Non-spellcasting classes exit immediately
    if (c.spellcastingAbility == SpellAbility::NONE) return;
    // Determine the highest spell slot level (1-9) the character currently has access to
    int maxSlotLevel = 0;
    for (int i = 8; i >= 0; --i) {
        if (c.spellSlots[i] > 0) {
            maxSlotLevel = i + 1;
            break;
        }
    }
    // Pools of cantrips and leveled spells for the character's class
    std::vector<Spell> cantripPool;
    std::vector<Spell> leveledPool;
    switch (c.charClass) {
    case CharacterClass::Bard:
        cantripPool = {
        { "Vicious Mockery", 0, ActionEconomy::Action, false, SpellAbility::WIS,  "1d6", "Psychic", false },
        { "Starry Wisp",     0, ActionEconomy::Action, true,  SpellAbility::NONE, "1d8", "Radiant", false },
        { "Thunderclap",     0, ActionEconomy::Action, false, SpellAbility::CON,  "1d6", "Thunder", false }
        };
        leveledPool = {
        { "Dissonant Whispers",        1, ActionEconomy::Action, false, SpellAbility::WIS,  "3d6",  "Psychic", false },
        { "Thunderwave",               1, ActionEconomy::Action, false, SpellAbility::CON,  "2d8",  "Thunder", false },
        { "Shatter",                   2, ActionEconomy::Action, false, SpellAbility::CON,  "3d8",  "Thunder", false },
        { "Hold Person",               2, ActionEconomy::Action, false, SpellAbility::WIS,  "",     "Control", true },
        { "Hypnotic Pattern",          3, ActionEconomy::Action, false, SpellAbility::WIS,  "",     "Control", true },
        { "Dimension Door",            4, ActionEconomy::Action, false, SpellAbility::NONE, "",     "Utility", false },
        { "Synaptic Static",           5, ActionEconomy::Action, false, SpellAbility::INT,  "8d6",  "Psychic", false },
        { "Otto's Irresistible Dance", 6, ActionEconomy::Action, false, SpellAbility::WIS,  "",     "Control", true },
        { "Forcecage",                 7, ActionEconomy::Action, false, SpellAbility::CHA,  "",     "Control", true },
        { "Dominate Monster",          8, ActionEconomy::Action, false, SpellAbility::WIS,  "",     "Control", true },
        { "Power Word Kill",           9, ActionEconomy::Action, false, SpellAbility::NONE, "100",  "Instant", false }
        };
        break;
    case CharacterClass::Cleric:
        cantripPool = {
        { "Sacred Flame",     0, ActionEconomy::Action, false, SpellAbility::DEX, "1d8", "Radiant",  false },
        { "Toll the Dead",    0, ActionEconomy::Action, false, SpellAbility::WIS, "1d8", "Necrotic", false },
        { "Word of Radiance", 0, ActionEconomy::Action, false, SpellAbility::CON, "1d6", "Radiant",  false }
        };
        leveledPool = {
        { "Guiding Bolt",     1, ActionEconomy::Action,      true,  SpellAbility::NONE, "4d6",  "Radiant",  false },
        { "Healing Word",     1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "2d4",  "Healing",  false },
        { "Spiritual Weapon", 2, ActionEconomy::BonusAction, true,  SpellAbility::NONE, "1d8",  "Force",    true },
        { "Spirit Guardians", 3, ActionEconomy::Action,      false, SpellAbility::WIS,  "3d8",  "Radiant",  true },
        { "Banishment",       4, ActionEconomy::Action,      false, SpellAbility::CHA,  "",     "Control",  true },
        { "Flame Strike",     5, ActionEconomy::Action,      false, SpellAbility::DEX,  "10d6", "Fire",     false },
        { "Heal",             6, ActionEconomy::Action,      false, SpellAbility::NONE, "70",   "Healing",  false },
        { "Fire Storm",       7, ActionEconomy::Action,      false, SpellAbility::DEX,  "7d10", "Fire",     false },
        { "Sunburst",         8, ActionEconomy::Action,      false, SpellAbility::CON,  "12d6", "Radiant",  false },
        { "Mass Heal",        9, ActionEconomy::Action,      false, SpellAbility::NONE, "700",  "Healing",  false }
        };
        break;
    case CharacterClass::Druid:
        cantripPool = {
        { "Starry Wisp",   0, ActionEconomy::Action, true, SpellAbility::NONE, "1d8",  "Radiant", false },
        { "Produce Flame", 0, ActionEconomy::Action, true, SpellAbility::NONE, "1d8",  "Fire",    false },
        { "Poison Spray",  0, ActionEconomy::Action, true, SpellAbility::NONE, "1d12", "Poison",  false }
        };
        leveledPool = {
        { "Ice Knife",       1, ActionEconomy::Action, true,  SpellAbility::NONE, "1d10", "Piercing",  false },
        { "Cure Wounds",     1, ActionEconomy::Action, false, SpellAbility::NONE, "2d8",  "Healing",   false },
        { "Moonbeam",        2, ActionEconomy::Action, false, SpellAbility::CON,  "2d10", "Radiant",   true },
        { "Call Lightning",  3, ActionEconomy::Action, false, SpellAbility::DEX,  "3d10", "Lightning", true },
        { "Wall of Fire",    4, ActionEconomy::Action, false, SpellAbility::DEX,  "5d8",  "Fire",      true },
        { "Cone of Cold",    5, ActionEconomy::Action, false, SpellAbility::CON,  "8d8",  "Cold",      false },
        { "Sunbeam",         6, ActionEconomy::Action, false, SpellAbility::CON,  "6d8",  "Radiant",   true },
        { "Reverse Gravity", 7, ActionEconomy::Action, false, SpellAbility::DEX,  "",     "Control",   true },
        { "Sunburst",        8, ActionEconomy::Action, false, SpellAbility::CON,  "12d6", "Radiant",   false },
        { "Shapechange",     9, ActionEconomy::Action, false, SpellAbility::NONE, "",     "Buff",      true }
        };
        break;
    case CharacterClass::Paladin:
        // Half-casters (Paladin/Ranger) 
        leveledPool = {
        { "Divine Smite",     1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "2d8",  "Radiant", false },
        { "Searing Smite",    1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "1d6",  "Fire",    true },
        { "Shining Smite",    2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "2d6",  "Radiant", true },
        { "Blinding Smite",   3, ActionEconomy::BonusAction, false, SpellAbility::NONE, "3d8",  "Radiant", true },
        { "Staggering Smite", 4, ActionEconomy::BonusAction, false, SpellAbility::WIS,  "4d6",  "Psychic", false },
        { "Banishing Smite",  5, ActionEconomy::BonusAction, false, SpellAbility::NONE, "5d10", "Force",   true }
        };
        break;
    case CharacterClass::Ranger:
        leveledPool = {
        { "Hunter's Mark",    1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "1d6", "Force",       true },
        { "Ensnaring Strike", 1, ActionEconomy::BonusAction, false, SpellAbility::STR,  "1d6", "Piercing",    true },
        { "Spike Growth",     2, ActionEconomy::Action,      false, SpellAbility::NONE, "2d4", "Piercing",    true },
        { "Lightning Arrow",  3, ActionEconomy::BonusAction, false, SpellAbility::DEX,  "4d8", "Lightning",   false },
        { "Grasping Vine",    4, ActionEconomy::BonusAction, true,  SpellAbility::NONE, "4d8", "Bludgeoning", true },
        { "Swift Quiver",     5, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",    "Buff",        true }
        };
        break;
    case CharacterClass::Sorcerer:
        cantripPool = {
        { "Sorcerous Burst", 0, ActionEconomy::Action, true, SpellAbility::NONE, "1d8",  "Elemental", false },
        { "Fire Bolt",       0, ActionEconomy::Action, true, SpellAbility::NONE, "1d10", "Fire",      false },
        { "Ray of Frost",    0, ActionEconomy::Action, true, SpellAbility::NONE, "1d8",  "Cold",      false }
        };
        leveledPool = {
        { "Chromatic Orb",    1, ActionEconomy::Action, true,  SpellAbility::NONE, "3d8",     "Elemental",   false },
        { "Magic Missile",    1, ActionEconomy::Action, false, SpellAbility::NONE, "3d4+3",   "Force",       false },
        { "Scorching Ray",    2, ActionEconomy::Action, true,  SpellAbility::NONE, "6d6",     "Fire",        false },
        { "Fireball",         3, ActionEconomy::Action, false, SpellAbility::DEX,  "8d6",     "Fire",        false },
        { "Ice Storm",        4, ActionEconomy::Action, false, SpellAbility::DEX,  "2d8+4d6", "Bludgeoning", false },
        { "Cone of Cold",     5, ActionEconomy::Action, false, SpellAbility::CON,  "8d8",     "Cold",        false },
        { "Chain Lightning",  6, ActionEconomy::Action, false, SpellAbility::DEX,  "10d8",    "Lightning",   false },
        { "Finger of Death",  7, ActionEconomy::Action, false, SpellAbility::CON,  "7d8+30",  "Necrotic",    false },
        { "Incendiary Cloud", 8, ActionEconomy::Action, false, SpellAbility::DEX,  "10d8",    "Fire",        true },
        { "Meteor Swarm",     9, ActionEconomy::Action, false, SpellAbility::DEX,  "40d6",    "Fire",        false }
        };
        break;
    case CharacterClass::Warlock:
        cantripPool = {
        { "Eldritch Blast", 0, ActionEconomy::Action, true,  SpellAbility::NONE, "1d10", "Force",    false },
        { "Toll the Dead",  0, ActionEconomy::Action, false, SpellAbility::WIS,  "1d8",  "Necrotic", false },
        { "Chill Touch",    0, ActionEconomy::Action, true,  SpellAbility::NONE, "1d10", "Necrotic", false }
        };
        leveledPool = {
        { "Hex",             1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "1d6",  "Necrotic", true },
        { "Hellish Rebuke",  1, ActionEconomy::Reaction,    false, SpellAbility::DEX,  "2d10", "Fire",     false },
        { "Darkness",        2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Control",  true },
        { "Hunger of Hadar", 3, ActionEconomy::Action,      false, SpellAbility::DEX,  "2d6",  "Cold",     true },
        { "Shadow of Moil",  4, ActionEconomy::Action,      false, SpellAbility::NONE, "2d8",  "Necrotic", true },
        { "Synaptic Static", 5, ActionEconomy::Action,      false, SpellAbility::INT,  "8d6",  "Psychic",  false }
        };
        if (c.level >= 11) leveledPool.push_back({ "Soul Cage (Arcanum)",          6, ActionEconomy::Reaction, false, SpellAbility::NONE, "",    "Utility", false });
        if (c.level >= 13) leveledPool.push_back({ "Forcecage (Arcanum)",          7, ActionEconomy::Action,   false, SpellAbility::CHA,  "",    "Control", true });
        if (c.level >= 15) leveledPool.push_back({ "Maddening Darkness (Arcanum)", 8, ActionEconomy::Action,   false, SpellAbility::WIS,  "8d8", "Psychic", true });
        if (c.level >= 17) leveledPool.push_back({ "Foresight (Arcanum)",          9, ActionEconomy::Action,   false, SpellAbility::NONE, "",    "Buff",    false });
        break;
            case CharacterClass::Wizard:
            default:
                // Wizard spell list
                cantripPool = {
                { "Fire Bolt",    0, ActionEconomy::Action, true,  SpellAbility::NONE, "1d10", "Fire",    false },
                { "Ray of Frost", 0, ActionEconomy::Action, true,  SpellAbility::NONE, "1d8",  "Cold",    false },
                { "Mind Sliver",  0, ActionEconomy::Action, false, SpellAbility::INT,  "1d6",  "Psychic", false }
                };
                leveledPool = {
                { "Magic Missile",        1, ActionEconomy::Action,      false, SpellAbility::NONE, "3d4+3",   "Force",     false },
                { "Chromatic Orb",        1, ActionEconomy::Action,      true,  SpellAbility::NONE, "3d8",     "Elemental", false },
                { "Misty Step",           2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",        "Utility",   false },
                { "Fireball",             3, ActionEconomy::Action,      false, SpellAbility::DEX,  "8d6",     "Fire",      false },
                { "Greater Invisibility", 4, ActionEconomy::Action,      false, SpellAbility::NONE, "",        "Buff",      true },
                { "Wall of Force",        5, ActionEconomy::Action,      false, SpellAbility::NONE, "",        "Control",   true },
                { "Disintegrate",         6, ActionEconomy::Action,      false, SpellAbility::DEX,  "10d6+40", "Force",     false },
                { "Teleport",             7, ActionEconomy::Action,      false, SpellAbility::NONE, "",        "Utility",   false },
                { "Maze",                 8, ActionEconomy::Action,      false, SpellAbility::INT,  "",        "Control",   true },
                { "Wish",                 9, ActionEconomy::Action,      false, SpellAbility::NONE, "",        "Reality",   false }
                };
                break;
        }

            // Filter the class's leveled spell pool down to spells the character has unlocked by slot level
        std::vector<Spell> unlockedSpells;
        for (const auto& sp : leveledPool) {
            if (sp.level <= maxSlotLevel || (c.charClass == CharacterClass::Warlock && sp.level >= 6)) {
                unlockedSpells.push_back(sp);
            }
        }

        // Determine how many cantrips (2, or 3 at level 10+) and leveled spells to prepare
        size_t cantripCount = cantripPool.empty() ? 0 : (c.level >= 10 ? 3 : 2);
        size_t spellCount = std::min(unlockedSpells.size(), static_cast<size_t>(2 + (c.level / 3)));

        // Randomly select cantrips and leveled spells from the available pools
        auto pickedCantrips = pickRandomItems(cantripPool, cantripCount, rng);
        auto pickedSpells = pickRandomItems(unlockedSpells, spellCount, rng);

        // Sort leveled spells ascending by spell level for clean sheet presentation
        std::sort(pickedSpells.begin(), pickedSpells.end(), [](const Spell& a, const Spell& b) {
            return a.level < b.level;
            });

        // Append picked cantrips first, followed by sorted leveled spells, to preparedSpells
        c.preparedSpells.insert(c.preparedSpells.end(), pickedCantrips.begin(), pickedCantrips.end());
        c.preparedSpells.insert(c.preparedSpells.end(), pickedSpells.begin(), pickedSpells.end());
    }

    // Calculates Max HP and configures spellcasting ability, starting weapons, and Weapon Masteries
    void applyClassDetails(Character& c, std::mt19937& rng) {
        int conMod = getModifier(c.scores.at(CON));
        int hitDie = 8;
        int avgGain = 5;

        // Assign Hit Die and average HP gain per level
        switch (c.charClass) {
        case CharacterClass::Barbarian:
            hitDie = 12; avgGain = 7; break;
        case CharacterClass::Fighter:
        case CharacterClass::Paladin:
        case CharacterClass::Ranger:
            hitDie = 10; avgGain = 6; break;
        case CharacterClass::Sorcerer:
        case CharacterClass::Wizard:
            hitDie = 6; avgGain = 4; break;
        default:
            hitDie = 8; avgGain = 5; break; // Bard, Cleric, Druid, Monk, Rogue, Warlock
        }

        // Level 1 grants max Hit Die + CON
        c.hp = (hitDie + conMod) + ((c.level - 1) * (avgGain + conMod));

        // Apply Dwarf racial trait bonus 
        if (c.race == CharacterRace::Dwarf) {
            c.hp += c.level;
        }

        // Guarantee at least 1 HP per level
        if (c.hp < c.level) c.hp = c.level;

        // Configure class spellcasting ability, weapon count, Weapon Mastery slots, and candidate weapon pool
        std::vector<Weapon> weaponPool;
        size_t weaponCount = 1;
        size_t masteryCount = 0;

        switch (c.charClass) {
        case CharacterClass::Barbarian:
            c.spellcastingAbility = SpellAbility::NONE;
            weaponCount = 2; masteryCount = 2;
            weaponPool = {
            { "Greataxe",   true,  false, false, false, "1d12", "Slashing",    WeaponMastery::Cleave },
            { "Greatsword", true,  false, false, false, "2d6",  "Slashing",    WeaponMastery::Graze },
            { "Maul",       true,  false, false, false, "2d6",  "Bludgeoning", WeaponMastery::Topple },
            { "Handaxe",    false, false, false, true,  "1d6",  "Slashing",    WeaponMastery::Vex },
            { "Javelin",    false, true,  false, false, "1d6",  "Piercing",    WeaponMastery::Slow }
            };
            break;
        case CharacterClass::Bard:
            c.spellcastingAbility = SpellAbility::CHA;
            weaponCount = 1;
            weaponPool = {
            { "Rapier",     true,  false, true, false, "1d8", "Piercing", WeaponMastery::Vex },
            { "Shortsword", true,  false, true, true,  "1d6", "Piercing", WeaponMastery::Vex },
            { "Dagger",     false, false, true, true,  "1d4", "Piercing", WeaponMastery::Nick }
            };
            break;
        case CharacterClass::Cleric:
            c.spellcastingAbility = SpellAbility::WIS;
            weaponCount = 1;
            weaponPool = {
            { "Mace",           false, false, false, false, "1d6", "Bludgeoning", WeaponMastery::Sap },
            { "Warhammer",      true,  false, false, false, "1d8", "Bludgeoning", WeaponMastery::Push },
            { "Light Crossbow", false, true,  false, false, "1d8", "Piercing",    WeaponMastery::Slow }
            };
            break;
        case CharacterClass::Druid:
            c.spellcastingAbility = SpellAbility::WIS;
            weaponCount = 1;
            weaponPool = {
            { "Quarterstaff", false, false, false, false, "1d6", "Bludgeoning", WeaponMastery::Topple },
            { "Scimitar",     true,  false, true,  true,  "1d6", "Slashing",    WeaponMastery::Nick },
            { "Sling",        false, true,  false, false, "1d4", "Bludgeoning", WeaponMastery::Slow }
            };
            break;
        case CharacterClass::Fighter:
            c.spellcastingAbility = SpellAbility::NONE;
            weaponCount = 2; masteryCount = 3;
            weaponPool = {
            { "Longsword",  true, false, false, false, "1d8",  "Slashing",    WeaponMastery::Sap },
            { "Greatsword", true, false, false, false, "2d6",  "Slashing",    WeaponMastery::Graze },
            { "Warhammer",  true, false, false, false, "1d8",  "Bludgeoning", WeaponMastery::Push },
            { "Halberd",    true, false, false, false, "1d10", "Slashing",    WeaponMastery::Cleave },
            { "Longbow",    true, true,  false, false, "1d8",  "Piercing",    WeaponMastery::Slow }
            };
            break;
        case CharacterClass::Monk:
            c.spellcastingAbility = SpellAbility::NONE;
            weaponCount = 2;
            weaponPool = {
            { "Unarmed Strike", false, false, true,  false, "1d6", "Bludgeoning", WeaponMastery::None },
            { "Dagger",         false, false, true,  true,  "1d4", "Piercing",    WeaponMastery::Nick },
            { "Shortsword",     true,  false, true,  true,  "1d6", "Piercing",    WeaponMastery::Vex },
            { "Quarterstaff",   false, false, false, false, "1d6", "Bludgeoning", WeaponMastery::Topple }
            };
            break;
        case CharacterClass::Paladin:
            c.spellcastingAbility = SpellAbility::CHA;
            weaponCount = 2; masteryCount = 2;
            weaponPool = {
            { "Longsword",  true,  false, false, false, "1d8", "Slashing",    WeaponMastery::Sap },
            { "Warhammer",  true,  false, false, false, "1d8", "Bludgeoning", WeaponMastery::Push },
            { "Greatsword", true,  false, false, false, "2d6", "Slashing",    WeaponMastery::Graze },
            { "Javelin",    false, true,  false, false, "1d6", "Piercing",    WeaponMastery::Slow }
            };
            break;
        case CharacterClass::Ranger:
            c.spellcastingAbility = SpellAbility::WIS;
            weaponCount = 2; masteryCount = 2;
            weaponPool = {
            { "Scimitar",   true, false, true,  true,  "1d6", "Slashing", WeaponMastery::Nick },
            { "Shortsword", true, false, true,  true,  "1d6", "Piercing", WeaponMastery::Vex },
            { "Longbow",    true, true,  false, false, "1d8", "Piercing", WeaponMastery::Slow },
            { "Longsword",  true, false, false, false, "1d8", "Slashing", WeaponMastery::Sap }
            };
            break;
        case CharacterClass::Rogue:
            c.spellcastingAbility = SpellAbility::NONE;
            weaponCount = 2; masteryCount = 2;
            weaponPool = {
    { "Shortsword", true,  false, true,  true,  "1d6", "Piercing", WeaponMastery::Vex },
    { "Dagger",     false, false, true,  true,  "1d4", "Piercing", WeaponMastery::Nick },
    { "Rapier",     true,  false, true,  false, "1d8", "Piercing", WeaponMastery::Vex },
    { "Shortbow",   false, true,  false, false, "1d6", "Piercing", WeaponMastery::Vex }
            };
            break;
        case CharacterClass::Sorcerer:
            c.spellcastingAbility = SpellAbility::CHA;
            weaponCount = 1;
            weaponPool = {
            { "Dagger",       false, false, true,  true,  "1d4", "Piercing",    WeaponMastery::Nick },
            { "Quarterstaff", false, false, false, false, "1d6", "Bludgeoning", WeaponMastery::Topple }
            };
            break;
        case CharacterClass::Warlock:
            c.spellcastingAbility = SpellAbility::CHA;
            weaponCount = 1;
            weaponPool = {
            { "Sickle",       false, false, false, true,  "1d4", "Slashing",    WeaponMastery::Nick },
            { "Dagger",       false, false, true,  true,  "1d4", "Piercing",    WeaponMastery::Nick },
            { "Quarterstaff", false, false, false, false, "1d6", "Bludgeoning", WeaponMastery::Topple }
            };
            break;
        case CharacterClass::Wizard:
            c.spellcastingAbility = SpellAbility::INT;
            weaponCount = 1;
            weaponPool = {
            { "Quarterstaff", false, false, false, false, "1d6", "Bludgeoning", WeaponMastery::Topple },
            { "Dagger",       false, false, true,  true,  "1d4", "Piercing",    WeaponMastery::Nick }
            };
            break;
        }
        // Randomly equip starting weapons and mark them proficient 
        c.equippedWeapons = pickRandomItems(weaponPool, weaponCount, rng);
        c.proficientWeapons.clear();
        c.masteredWeapons.clear();
        for (size_t i = 0; i < c.equippedWeapons.size(); ++i) {
            c.proficientWeapons.push_back(c.equippedWeapons[i].name);
            if (i < masteryCount) {
                c.masteredWeapons.push_back(c.equippedWeapons[i].name);
            }
        }
        // Populate spell slots, spells, feat bonuses, species traits, class features, and proficiencies
        applySpellSlots(c);
        refreshClassSpells(c, rng);
        applyOriginFeatEffects(c);
        applyRaceFeatures(c);
        applyClassFeatures(c);
        applyProficiencies(c, rng);
        // Generate the character's combat action list from weapons, spells, and stats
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
    // Prompts the user to choose between rolling 4d6 drop lowest, Standard Array, or manual stat entry
    std::array<int, ABILITY_COUNT> chooseAbilityScores(std::mt19937& rng) {
        std::array<int, ABILITY_COUNT> scores{};
        const std::array<std::string, ABILITY_COUNT> statNames = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };
        int method = 0;

        // Ask the user which ability score generation method they want to use
        while (true) {
            std::cout << "\nChoose Ability Score Generation Method:\n";
            std::cout << " 1. Roll 4d6 (Drop Lowest)\n";
            std::cout << " 2. Standard Array (15, 14, 13, 12, 10, 8)\n";
            std::cout << " 3. Manual Input (Enter base scores 3-18)\n";
            std::cout << "Enter choice (1-3): ";

            if (std::cin >> method && method >= 1 && method <= 3) {
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                break;
            }
            std::cout << "Invalid selection. Please enter 1, 2, or 3.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        if (method == 1) {
            // Option 1: Roll 4d6 drop lowest for all 6 stats
            for (int i = 0; i < ABILITY_COUNT; ++i) {
                scores[i] = roll4d6DropLowest(rng);
            }
        }
        else if (method == 2) {
            // Option 2: Standard Array (assigned in order, or you can customize assignment)
            scores = { 15, 14, 13, 12, 10, 8 };
        }
        else {
            // Option 3: Manual input with validation (base scores 3-18 before Background/Race bonuses)
            std::cout << "\nEnter base ability scores (3-18) before Background/Race bonuses:\n";
            for (int i = 0; i < ABILITY_COUNT; ++i) {
                int val = 0;
                while (true) {
                    std::cout << "  " << statNames[i] << ": ";
                    if (std::cin >> val && val >= 3 && val <= 18) {
                        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                        scores[i] = val;
                        break;
                    }
                    std::cout << "  Invalid score. Please enter a number from 3 to 18.\n";
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }
        }

        return scores;
    }
    // Constructs and initializes a complete Character from user selections
    Character createCharacter(const std::string& name, CharacterRace chosenRace, CharacterClass chosenClass,
        const std::string& chosenSubclass, CharacterBackground chosenBg, int chosenLevel,
        ArmorType chosenArmor, bool hasShield, std::mt19937& rng)
    {
        Character c;
        c.name = name;
        c.race = chosenRace;
        c.charClass = chosenClass;
        c.subclass = chosenSubclass;
        c.background = chosenBg;
        c.level = chosenLevel;
        c.armor = chosenArmor;
        c.hasShield = hasShield;

        // Generate or manually input the 6 base ability scores (STR, DEX, CON, INT, WIS, CHA)
        c.scores = chooseAbilityScores(rng);

        // Apply racial and background ability score increases & Origin Feats once before HP/Initiative math
        applyRaceBonuses(c.race, c.scores);
        applyBackgroundAndFeats(c);

        // Apply class Hit Dice, HP, starting weapons, spells, traits, and proficiencies
        applyClassDetails(c, rng);

        // Open the interactive 2024 Feats & Epic Boons selector
        FeatDatabase::openFeatMenu(c);

        // Open the interactive D&D 2024 equipment catalog & manual item creator
        ItemDatabase::openEquipmentMenu(c);

        // Calculate final Armor Class after all stats, feats, armor, and shield selections are set
        c.armorClass = calculateAC(c);

        return c;
    }
    // Advances the character's primary class by 1 level (enforcing total character level <= 20)
    void levelUp(Character& c, std::mt19937& rng) {
        int totalLevel = c.level + (c.isMulticlass ? c.secondLevel : 0);
        if (totalLevel >= 20) {
            std::cout << c.name << " is already at maximum total character level (20)!\n";
            return;
        }

        c.level++;

        int conMod = getModifier(c.scores.at(CON));
        int avgGain = 5;
        switch (c.charClass) {
        case CharacterClass::Barbarian: avgGain = 7; break;
        case CharacterClass::Fighter:
        case CharacterClass::Paladin:
        case CharacterClass::Ranger:    avgGain = 6; break;
        case CharacterClass::Sorcerer:
        case CharacterClass::Wizard:    avgGain = 4; break;
        default:                        avgGain = 5; break;
        }

        bool hasTough = (std::find(c.originFeats.begin(), c.originFeats.end(), OriginFeat::Tough) != c.originFeats.end());
        int hpGain = std::max(1, avgGain + conMod + (c.race == CharacterRace::Dwarf ? 1 : 0) + (hasTough ? 2 : 0));
        c.hp += hpGain;

        applySpellSlots(c);
        refreshClassSpells(c, rng);

        int profBonus = CombatSystem::getProficiencyBonus(c.level + (c.isMulticlass ? c.secondLevel : 0));
        c.initiativeBonus = getModifier(c.scores.at(DEX));
        for (OriginFeat feat : c.originFeats) {
            if (feat == OriginFeat::Alert) {
                c.initiativeBonus += profBonus;
            }
            else if (feat == OriginFeat::MagicInitiate) {
                c.preparedSpells.push_back({ "Guidance (Magic Initiate)", 0, ActionEconomy::Action,   false, SpellAbility::NONE, "", "Utility", true });
                c.preparedSpells.push_back({ "Shield (Magic Initiate)",   1, ActionEconomy::Reaction, false, SpellAbility::NONE, "", "+5 AC",   false });
            }
        }

        if (c.charClass == CharacterClass::Monk && c.level >= 14) {
            c.savingThrowProfs.fill(true);
        }
        if (c.charClass == CharacterClass::Rogue && c.level >= 15) {
            c.savingThrowProfs[WIS] = true;
            c.savingThrowProfs[CHA] = true;
        }

        applyRaceFeatures(c);
        applyClassFeatures(c);
        if (c.isMulticlass) {
            c.features.push_back("Multiclass: " + getClassName(c.secondClass) + " Level " + std::to_string(c.secondLevel) +
                (c.secondLevel >= 3 ? " (" + c.secondSubclass + ")" : ""));
        }

        c.armorClass = calculateAC(c);
        c.actions = CombatSystem::buildActionList(
            c.level + (c.isMulticlass ? c.secondLevel : 0),
            c.scores,
            c.spellcastingAbility,
            c.equippedWeapons,
            c.proficientWeapons,
            c.masteredWeapons,
            c.preparedSpells
        );

        std::cout << "\n*** LEVEL UP! " << c.name << " is now " << getClassName(c.charClass)
            << " Level " << c.level << " (+" << hpGain << " HP) ***\n";
    }

    // Helper returning the fixed average HP gain per level for any class
    int getClassAvgHpGain(CharacterClass cls) {
        switch (cls) {
        case CharacterClass::Barbarian: return 7;
        case CharacterClass::Fighter:
        case CharacterClass::Paladin:
        case CharacterClass::Ranger:    return 6;
        case CharacterClass::Sorcerer:
        case CharacterClass::Wizard:    return 4;
        default:                        return 5;
        }
    }

    // Adds a secondary class or advances an existing secondary class by +1 level (total level capped at 20)
    void addOrLevelMulticlass(Character& c, std::mt19937& rng) {
        int totalLevel = c.level + c.secondLevel;
        if (totalLevel >= 20) {
            std::cout << c.name << " is already at maximum total character level (20)!\n";
            return;
        }

        if (!c.isMulticlass) {
            std::cout << "\n--- Choose Secondary Class for Multiclassing ---\n";
            CharacterClass picked = chooseClass();
            if (picked == c.charClass) {
                std::cout << "You already have " << getClassName(c.charClass) << " as your primary class!\n";
                return;
            }
            c.isMulticlass = true;
            c.secondClass = picked;
            c.secondLevel = 1;
            c.secondSubclass = "(Unlocks at Class Level 3)";
        }
        else {
            c.secondLevel++;
        }

        // Prompt for secondary subclass once the secondary class reaches Level 3
        if (c.secondLevel == 3) {
            std::cout << "\n" << getClassName(c.secondClass) << " reached Level 3! Choose Subclass:\n";
            c.secondSubclass = chooseSubclass(c.secondClass);
        }

        // Grant average Hit Die HP + CON + Dwarf/Tough bonuses for the new multiclass level
        int conMod = getModifier(c.scores.at(CON));
        int avgGain = getClassAvgHpGain(c.secondClass);
        bool hasTough = (std::find(c.originFeats.begin(), c.originFeats.end(), OriginFeat::Tough) != c.originFeats.end());
        int hpGain = std::max(1, avgGain + conMod + (c.race == CharacterRace::Dwarf ? 1 : 0) + (hasTough ? 2 : 0));
        c.hp += hpGain;

        // Assign a spellcasting ability if the secondary class is a caster and primary wasn't
        if (c.spellcastingAbility == SpellAbility::NONE) {
            if (c.secondClass == CharacterClass::Wizard) c.spellcastingAbility = SpellAbility::INT;
            else if (c.secondClass == CharacterClass::Cleric || c.secondClass == CharacterClass::Druid || c.secondClass == CharacterClass::Ranger) c.spellcastingAbility = SpellAbility::WIS;
            else if (c.secondClass == CharacterClass::Bard || c.secondClass == CharacterClass::Paladin || c.secondClass == CharacterClass::Sorcerer || c.secondClass == CharacterClass::Warlock) c.spellcastingAbility = SpellAbility::CHA;
        }

        // Refresh spell slots, features, AC, and combat actions using total character level
        applySpellSlots(c);
        applyClassFeatures(c);
        c.features.push_back("Multiclass: " + getClassName(c.secondClass) + " Level " + std::to_string(c.secondLevel) +
            (c.secondLevel >= 3 ? " (" + c.secondSubclass + ")" : ""));

        c.armorClass = calculateAC(c);
        c.actions = CombatSystem::buildActionList(
            c.level + c.secondLevel, c.scores, c.spellcastingAbility,
            c.equippedWeapons, c.proficientWeapons, c.masteredWeapons, c.preparedSpells
        );

        std::cout << "\n*** MULTICLASS UPDATE! " << c.name << " is now "
            << getClassName(c.charClass) << " " << c.level << " / "
            << getClassName(c.secondClass) << " " << c.secondLevel
            << " (+" << hpGain << " HP) ***\n";
    }

    // Formats and writes the complete character sheet to any output stream (std::cout or std::ofstream)
    void writeSheet(std::ostream& out, const Character& c) {
        int totalLvl = c.level + (c.isMulticlass ? c.secondLevel : 0);
        int profBonus = CombatSystem::getProficiencyBonus(totalLvl);

        out << "========================================================\n";
        out << "             D&D 5e (2024) CHARACTER SHEET              \n";
        out << "========================================================\n";

        std::string classLine = "Level:      " + std::to_string(c.level) + " " + getClassName(c.charClass) + " (" + c.subclass + ")";
        if (c.isMulticlass) {
            classLine += " / " + std::to_string(c.secondLevel) + " " + getClassName(c.secondClass) +
                (c.secondLevel >= 3 ? " (" + c.secondSubclass + ")" : "");
        }

        std::array<std::string, 5> art = getClassAsciiArt(c.charClass);
        std::array<std::string, 5> info = {
            "Name:       " + c.name,
            classLine,
            "Background: " + getBackgroundName(c.background),
            "Armor:      " + getArmorName(c.armor) + (c.hasShield ? " + Shield" : ""),
            "HP: " + std::to_string(c.hp) + " | AC: " + std::to_string(c.armorClass) +
                " | Init: " + (c.initiativeBonus >= 0 ? "+" : "") + std::to_string(c.initiativeBonus)
        };

        for (size_t i = 0; i < art.size(); ++i) {
            out << art[i] << " | " << info[i] << "\n";
        }

        out << "--------------------------------------------------------\n";
        out << "ABILITY SCORES:\n";
        const std::array<std::string, 6> statNames = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };
        for (int i = 0; i < ABILITY_COUNT; ++i) {
            int mod = getModifier(c.scores[i]);
            out << "  " << statNames[i] << ": " << c.scores[i]
                << " (" << (mod >= 0 ? "+" : "") << mod << ")\n";
        }

        out << "--------------------------------------------------------\n";
        out << "SAVING THROWS (* = Proficient"
            << (c.saveBonus > 0 ? ", +" + std::to_string(c.saveBonus) + " Magic Item Bonus" : "")
            << "):\n";
        for (int i = 0; i < ABILITY_COUNT; ++i) {
            int saveMod = getModifier(c.scores[i]) + (c.savingThrowProfs[i] ? profBonus : 0) + c.saveBonus;
            out << (c.savingThrowProfs[i] ? " * " : "   ")
                << statNames[i] << ": " << (saveMod >= 0 ? "+" : "") << saveMod << "\n";
        }

        if (!c.skillProfs.empty()) {
            auto getSkillAbility = [](const std::string& sk) -> int {
                if (sk == "Athletics") return STR;
                if (sk == "Acrobatics" || sk == "Sleight of Hand" || sk == "Stealth") return DEX;
                if (sk == "Arcana" || sk == "History" || sk == "Investigation" || sk == "Nature" || sk == "Religion") return INT;
                if (sk == "Animal Handling" || sk == "Insight" || sk == "Medicine" || sk == "Perception" || sk == "Survival") return WIS;
                return CHA;
                };

            out << "--------------------------------------------------------\n";
            out << "SKILL PROFICIENCIES (PB +" << profBonus << "):\n";
            for (const auto& sk : c.skillProfs) {
                int statIdx = getSkillAbility(sk);
                int totalMod = getModifier(c.scores[statIdx]) + profBonus;
                out << "  * " << sk << " (" << statNames[statIdx] << "): "
                    << (totalMod >= 0 ? "+" : "") << totalMod << "\n";
            }
        }

        bool hasSlots = false;
        for (int s : c.spellSlots) {
            if (s > 0) { hasSlots = true; break; }
        }
        if (hasSlots) {
            out << "--------------------------------------------------------\n";
            out << "SPELL SLOTS: ";
            for (int i = 0; i < 9; ++i) {
                if (c.spellSlots[i] > 0) {
                    out << "L" << (i + 1) << " [" << c.spellSlots[i] << "]  ";
                }
            }
            out << "\n";
        }
        if (!c.originFeats.empty()) {
            out << "--------------------------------------------------------\n";
            out << "ORIGIN FEATS:\n";
            for (OriginFeat feat : c.originFeats) {
                out << "  * " << getOriginFeatName(feat) << "\n";
            }
        }
        if (!c.raceFeatures.empty()) {
            out << "--------------------------------------------------------\n";
            out << "SPECIES / RACIAL ABILITIES:\n";
            for (const auto& trait : c.raceFeatures) {
                out << "  * " << trait << "\n";
            }
        }
        if (!c.features.empty()) {
            out << "--------------------------------------------------------\n";
            out << "CLASS ABILITIES & FEATURES:\n";
            for (const auto& feat : c.features) {
                out << "  * " << feat << "\n";
            }
        }
        if (!c.inventory.empty()) {
            out << "--------------------------------------------------------\n";
            out << "INVENTORY & EQUIPMENT:\n";
            for (const auto& item : c.inventory) {
                out << "  * " << item << "\n";
            }
        }
        out << "--------------------------------------------------------\n";
        out << "COMBAT ACTIONS & SPELLS:\n";
        for (const auto& act : c.actions) {
            out << "  * " << act.name
                << " | " << act.hitOrSaveText
                << " | " << act.damageText << "\n";
            if (!act.notes.empty()) {
                out << "      -> " << act.notes << "\n";
            }
        }
        out << "========================================================\n";
    }
    // Prints the formatted character sheet directly to the console window
    void printSheet(const Character& c) {
        writeSheet(std::cout, c);
    }
    // Exports the formatted character sheet to a "_Sheet.txt" file (and companion ".sav" file)
    void saveSheetToFile(const Character& c) {
        std::string filename = c.name.empty() ? "CharacterSheet.txt" : (c.name + "_Sheet.txt");
        std::ofstream file(filename);
        if (file.is_open()) {
            writeSheet(file, c);
            std::cout << "Saved character sheet to " << filename << "\n";
        }
        else {
            std::cout << "Error: Could not open file for saving.\n";
        }
        saveCharacterData(c);
    }
    // Saves raw character state in a clean key=value format to ".sav"
    void saveCharacterData(const Character& c) {
        std::string filename = c.name.empty() ? "CharacterSheet.sav" : (c.name + ".sav");
        std::ofstream file(filename);
        if (!file.is_open()) return;

        file << "NAME=" << c.name << "\n";
        file << "RACE=" << static_cast<int>(c.race) << "\n";
        file << "CLASS=" << static_cast<int>(c.charClass) << "\n";
        file << "SUBCLASS=" << c.subclass << "\n";
        file << "IS_MULTICLASS=" << (c.isMulticlass ? 1 : 0) << "\n";
        file << "SECOND_CLASS=" << static_cast<int>(c.secondClass) << "\n";
        file << "SECOND_SUBCLASS=" << c.secondSubclass << "\n";
        file << "SECOND_LEVEL=" << c.secondLevel << "\n";
        file << "BACKGROUND=" << static_cast<int>(c.background) << "\n";
        file << "LEVEL=" << c.level << "\n";
        file << "ARMOR=" << static_cast<int>(c.armor) << "\n";
        file << "SHIELD=" << (c.hasShield ? 1 : 0) << "\n";
        file << "HP=" << c.hp << "\n";
        file << "SCORES=" << c.scores[0] << " " << c.scores[1] << " " << c.scores[2] << " "
            << c.scores[3] << " " << c.scores[4] << " " << c.scores[5] << "\n";

        for (OriginFeat feat : c.originFeats) {
            file << "FEAT=" << static_cast<int>(feat) << "\n";
        }
        for (const auto& f : c.features) {
            if (f.rfind("Feat (", 0) == 0 || f.rfind("Custom Feat:", 0) == 0) {
                file << "EXTRA_FEAT=" << f << "\n";
            }
        }
        for (const auto& sk : c.skillProfs) {
            file << "SKILL=" << sk << "\n";
        }
        for (const auto& item : c.inventory) {
            file << "ITEM=" << item << "\n";
        }
        for (const auto& w : c.equippedWeapons) {
            file << "WEAPON=" << w.name << "|" << w.isMartial << "|" << w.isRanged << "|"
                << w.isFinesse << "|" << w.isLight << "|" << w.damageDice << "|"
                << w.damageType << "|" << static_cast<int>(w.mastery) << "\n";
        }
        for (const auto& sp : c.preparedSpells) {
            file << "SPELL=" << sp.name << "|" << sp.level << "|" << static_cast<int>(sp.economy) << "|"
                << (sp.isAttackRoll ? 1 : 0) << "|" << static_cast<int>(sp.saveAbility) << "|"
                << sp.damageDice << "|" << sp.damageType << "|" << (sp.concentration ? 1 : 0) << "\n";
        }
    }

    // Loads a saved ".sav" character file and rebuilds derived stats, spells, features, and combat actions
    bool loadCharacterData(const std::string& filename, Character& c, std::mt19937& rng) {
        std::ifstream file(filename);
        if (!file.is_open()) return false;

        c = Character{};
        std::vector<std::string> savedExtraFeats;
        std::vector<Spell> savedSpells;
        std::string line;

        while (std::getline(file, line)) {
            size_t eq = line.find('=');
            if (eq == std::string::npos) continue;
            std::string key = line.substr(0, eq);
            std::string val = line.substr(eq + 1);

            if (key == "NAME") c.name = val;
            else if (key == "RACE") c.race = static_cast<CharacterRace>(std::stoi(val));
            else if (key == "CLASS") c.charClass = static_cast<CharacterClass>(std::stoi(val));
            else if (key == "SUBCLASS") c.subclass = val;
            else if (key == "IS_MULTICLASS") c.isMulticlass = (std::stoi(val) == 1);
            else if (key == "SECOND_CLASS") c.secondClass = static_cast<CharacterClass>(std::stoi(val));
            else if (key == "SECOND_SUBCLASS") c.secondSubclass = val;
            else if (key == "SECOND_LEVEL") c.secondLevel = std::stoi(val);
            else if (key == "BACKGROUND") c.background = static_cast<CharacterBackground>(std::stoi(val));
            else if (key == "LEVEL") c.level = std::stoi(val);
            else if (key == "ARMOR") c.armor = static_cast<ArmorType>(std::stoi(val));
            else if (key == "SHIELD") c.hasShield = (std::stoi(val) == 1);
            else if (key == "HP") c.hp = std::stoi(val);
            else if (key == "SCORES") {
                std::istringstream ss(val);
                for (int i = 0; i < ABILITY_COUNT; ++i) ss >> c.scores[i];
            }
            else if (key == "FEAT") c.originFeats.push_back(static_cast<OriginFeat>(std::stoi(val)));
            else if (key == "EXTRA_FEAT") savedExtraFeats.push_back(val);
            else if (key == "SKILL") c.skillProfs.push_back(val);
            else if (key == "ITEM") c.inventory.push_back(val);
            else if (key == "WEAPON") {
                std::istringstream ss(val);
                std::string part;
                Weapon w;
                std::getline(ss, w.name, '|');
                std::getline(ss, part, '|'); w.isMartial = (part == "1");
                std::getline(ss, part, '|'); w.isRanged = (part == "1");
                std::getline(ss, part, '|'); w.isFinesse = (part == "1");
                std::getline(ss, part, '|'); w.isLight = (part == "1");
                std::getline(ss, w.damageDice, '|');
                std::getline(ss, w.damageType, '|');
                std::getline(ss, part, '|'); w.mastery = static_cast<WeaponMastery>(std::stoi(part));
                c.equippedWeapons.push_back(w);
                c.proficientWeapons.push_back(w.name);
                if (w.mastery != WeaponMastery::None) c.masteredWeapons.push_back(w.name);
            }
            else if (key == "SPELL") {
                std::istringstream ss(val);
                std::string part;
                Spell sp;
                std::getline(ss, sp.name, '|');
                std::getline(ss, part, '|'); sp.level = std::stoi(part);
                std::getline(ss, part, '|'); sp.economy = static_cast<ActionEconomy>(std::stoi(part));
                std::getline(ss, part, '|'); sp.isAttackRoll = (part == "1");
                std::getline(ss, part, '|'); sp.saveAbility = static_cast<SpellAbility>(std::stoi(part));
                std::getline(ss, sp.damageDice, '|');
                std::getline(ss, sp.damageType, '|');
                std::getline(ss, part, '|'); sp.concentration = (part == "1");
                savedSpells.push_back(sp);
            }
        }

        int savedHp = c.hp;
        applyClassDetails(c, rng);
        c.hp = savedHp;

        // Re-apply combined multiclass spell slots and secondary class tag if multiclassed
        applySpellSlots(c);
        if (c.isMulticlass) {
            c.features.push_back("Multiclass: " + getClassName(c.secondClass) + " Level " + std::to_string(c.secondLevel) +
                (c.secondLevel >= 3 ? " (" + c.secondSubclass + ")" : ""));
        }

        for (const auto& ef : savedExtraFeats) {
            c.features.push_back(ef);
        }

        if (!savedSpells.empty()) {
            c.preparedSpells = savedSpells;
        }

        ItemDatabase::applyMagicItemEffects(c);

        c.armorClass = calculateAC(c);
        c.actions = CombatSystem::buildActionList(
            c.level + (c.isMulticlass ? c.secondLevel : 0),
            c.scores, c.spellcastingAbility,
            c.equippedWeapons, c.proficientWeapons, c.masteredWeapons, c.preparedSpells
        );
        return true;
    }

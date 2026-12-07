#include "Class.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>

// Rolls four 6-sided dice, drops the lowest roll, and returns the sum of the highest three
int roll4d6DropLowest(std::mt19937& rng) {
    std::uniform_int_distribution<int> d6(1, 6);
    std::array<int, 4> rolls = { d6(rng), d6(rng), d6(rng), d6(rng) };
    std::sort(rolls.begin(), rolls.end()); // Sort ascending so index 0 is the lowest roll
    return std::accumulate(rolls.begin() + 1, rolls.end(), 0); // Sum indices 1, 2, and 3
}

// Calculates the standard D&D ability modifier from an ability score (rounding down toward negative infinity)
int getModifier(int score) {
    return (int)std::floor((score - 10) / 2.0);
}

// Converts a CharacterClass enum value into its human-readable class name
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

// Converts an ArmorType enum value into a display string showing armor name and weight category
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

// Converts a CharacterBackground enum value into its display name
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

// Converts an OriginFeat enum value into its name and brief mechanical summary
std::string getOriginFeatName(OriginFeat feat) {
    switch (feat) {
    case OriginFeat::Alert:          return "Alert (+PB to Initiative, swap Initiative with willing ally)";
    case OriginFeat::MagicInitiate:  return "Magic Initiate (2 Cantrips + 1 Level-1 Spell, 1 free cast/Long Rest)";
    case OriginFeat::SavageAttacker: return "Savage Attacker (Roll weapon damage dice twice 1/turn, use either)";
    case OriginFeat::Tough:          return "Tough (+2 Max HP per character level)";
    default:                         return "Origin Feat";
    }
}

// Displays a numbered menu of all 12 core classes and validates user input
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

        // Ensure numeric input is within valid range 1-12, then clear trailing newline
        if (std::cin >> choice && choice >= 1 && choice <= 12) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return (CharacterClass)choice;
        }

        // Reset stream state and flush invalid input on error
        std::cout << "Invalid selection. Please enter a number from 1 to 12.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Populates the 4 official 2024 PHB subclasses for the chosen class and prompts the user to pick one
std::string chooseSubclass(CharacterClass cClass) {
    std::array<std::string, 4> options;

    // Load the 4 subclass names corresponding to the selected class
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

// Displays a menu of 2024 backgrounds (showing stat boosts and Origin Feats) and validates input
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

// Prompts Human characters (via the Versatile trait) to pick a second Origin Feat,
// preventing them from selecting the same feat already granted by their Background.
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

        // Clear invalid input and flush the stream buffer
        std::cout << "Invalid selection. Please enter a number from 1 to 4.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

// Prompts the user to enter a valid character level between 1 and 20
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

// Displays armor options, validates selection, and updates the `hasShield` reference parameter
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

    // Ask whether to equip a shield and update the caller's boolean flag via reference
    char shieldChoice = 'n';
    std::cout << "Equip a Shield (+2 AC)? (y/n): ";
    std::cin >> shieldChoice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    hasShield = (shieldChoice == 'y' || shieldChoice == 'Y');

    return chosen;
}

// Calculates total Armor Class (AC) based on armor type, Dexterity cap, Unarmored Defense, and shield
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
        // Apply 2024 class/subclass Unarmored Defense formulas if eligible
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
        // Light Armor: Base AC + full Dexterity modifier
    case ArmorType::Leather:        ac = 11 + dexMod; break;
    case ArmorType::StuddedLeather: ac = 12 + dexMod; break;
        // Medium Armor: Base AC + Dexterity modifier capped at +2
    case ArmorType::Hide:           ac = 12 + std::min(dexMod, 2); break;
    case ArmorType::ChainShirt:     ac = 13 + std::min(dexMod, 2); break;
    case ArmorType::ScaleMail:      ac = 14 + std::min(dexMod, 2); break;
    case ArmorType::Breastplate:    ac = 14 + std::min(dexMod, 2); break;
    case ArmorType::HalfPlate:      ac = 15 + std::min(dexMod, 2); break;
        // Heavy Armor: Flat AC (no Dexterity modifier applied)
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

// Populates the character's 9 spell slot levels based on class, subclass, and level under 2024 rules
void applySpellSlots(Character& c) {
    // Reset all spell slot counts (levels 1 through 9) to 0
    c.spellSlots.fill(0);
    int lvl = c.level;

    // 2024 Full Casters (Bard, Cleric, Druid, Sorcerer, Wizard): 20 levels x 9 spell slot levels
    static const std::array<std::array<int, 9>, 20> fullCasterTable = { {
    { 2,0,0,0,0,0,0,0,0 },{ 3,0,0,0,0,0,0,0,0 },{ 4,2,0,0,0,0,0,0,0 },{ 4,3,0,0,0,0,0,0,0 },
    { 4,3,2,0,0,0,0,0,0 },{ 4,3,3,0,0,0,0,0,0 },{ 4,3,3,1,0,0,0,0,0 },{ 4,3,3,2,0,0,0,0,0 },
    { 4,3,3,3,1,0,0,0,0 },{ 4,3,3,3,2,0,0,0,0 },{ 4,3,3,3,2,1,0,0,0 },{ 4,3,3,3,2,1,0,0,0 },
    { 4,3,3,3,2,1,1,0,0 },{ 4,3,3,3,2,1,1,0,0 },{ 4,3,3,3,2,1,1,1,0 },{ 4,3,3,3,2,1,1,1,0 },
    { 4,3,3,3,2,1,1,1,1 },{ 4,3,3,3,3,1,1,1,1 },{ 4,3,3,3,3,2,1,1,1 },{ 4,3,3,3,3,2,2,1,1 }
    } };

    // 2024 Half Casters (Paladin, Ranger): Gain spell slots starting at Level 1
    static const std::array<std::array<int, 9>, 20> halfCasterTable = { {
    { 2,0,0,0,0,0,0,0,0 },{ 2,0,0,0,0,0,0,0,0 },{ 3,0,0,0,0,0,0,0,0 },{ 3,0,0,0,0,0,0,0,0 },
    { 4,2,0,0,0,0,0,0,0 },{ 4,2,0,0,0,0,0,0,0 },{ 4,3,0,0,0,0,0,0,0 },{ 4,3,0,0,0,0,0,0,0 },
    { 4,3,2,0,0,0,0,0,0 },{ 4,3,2,0,0,0,0,0,0 },{ 4,3,3,0,0,0,0,0,0 },{ 4,3,3,0,0,0,0,0,0 },
    { 4,3,3,1,0,0,0,0,0 },{ 4,3,3,1,0,0,0,0,0 },{ 4,3,3,2,0,0,0,0,0 },{ 4,3,3,2,0,0,0,0,0 },
    { 4,3,3,3,1,0,0,0,0 },{ 4,3,3,3,1,0,0,0,0 },{ 4,3,3,3,2,0,0,0,0 },{ 4,3,3,3,2,0,0,0,0 }
    } };

    switch (c.charClass) {
    case CharacterClass::Bard:
    case CharacterClass::Cleric:
    case CharacterClass::Druid:
    case CharacterClass::Sorcerer:
    case CharacterClass::Wizard:
        c.spellSlots = fullCasterTable[lvl - 1];
        break;
    case CharacterClass::Paladin:
    case CharacterClass::Ranger:
        c.spellSlots = halfCasterTable[lvl - 1];
        break;
    case CharacterClass::Warlock: {
        // 2024 Pact Magic: All slots share the same slot level (up to 5th level)
        int pactCount = (lvl == 1) ? 1 : (lvl <= 10) ? 2 : (lvl <= 16) ? 3 : 4;
        int pactLevel = std::min(5, (lvl + 1) / 2);
        c.spellSlots[pactLevel - 1] = pactCount;
        break;
    }
    default:
        // 1/3 Casters (Eldritch Knight / Arcane Trickster): Use 1/3 effective caster level starting at Level 3
        if ((c.subclass == "Eldritch Knight" || c.subclass == "Arcane Trickster") && lvl >= 3) {
            int effLvl = std::max(1, lvl / 3);
            c.spellSlots = fullCasterTable[effLvl - 1];
            c.spellcastingAbility = SpellAbility::INT;
        }
        break;
    }
}

// Applies 2024 Background ability score increases (capped at 20) and assigns Origin Feats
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

    // Store the Origin Feat granted by the chosen Background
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

    // Helper lambda to insert a skill only if the character isn't already proficient in it
    auto addSkill = [&](const std::string& skill) {
        if (std::find(c.skillProfs.begin(), c.skillProfs.end(), skill) == c.skillProfs.end()) {
            c.skillProfs.push_back(skill);
        }
        };

    // 1. 2024 Background Skill Proficiencies (2 fixed skills granted per Background)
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

    // 2. 2024 Class Saving Throws & Class Skill Pool (most classes pick 2; Bard/Ranger pick 3; Rogue picks 4)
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

    // 3. Human Skillful Trait: Grants 1 additional skill proficiency (weighted with common utility skills)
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

    // 4. High-level 2024 class saving throw upgrades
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

// Populates the character's racial/species traits, including level-gated abilities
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

// Populates all 2024 PHB class features and ASI/Feat milestones unlocked up to the character's level
void applyClassFeatures(Character& c) {
    c.features.clear();
    int lvl = c.level;

    // 1. Universal 2024 Ability Score Improvement (ASI) / Feat milestones shared by all classes
    if (lvl >= 4)  c.features.push_back("Level 4: Ability Score Improvement / General Feat");
    if (lvl >= 8)  c.features.push_back("Level 8: Ability Score Improvement / General Feat");
    if (lvl >= 12) c.features.push_back("Level 12: Ability Score Improvement / General Feat");
    if (lvl >= 16) c.features.push_back("Level 16: Ability Score Improvement / General Feat");
    if (lvl >= 19) c.features.push_back("Level 19: Epic Boon Feat");

    // 2. Class-specific progression milestones (including Subclass unlock at Level 3)
    switch (c.charClass) {
    case CharacterClass::Barbarian:
        if (lvl >= 1)  c.features.push_back("Rage, Unarmored Defense, Weapon Mastery (2)");
        if (lvl >= 2)  c.features.push_back("Danger Sense, Reckless Attack");
        if (lvl >= 3)  c.features.push_back("Primal Knowledge, Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Extra Attack, Fast Movement (+10 ft)");
        if (lvl >= 7)  c.features.push_back("Feral Instinct, Instinctive Pounce");
        if (lvl >= 9)  c.features.push_back("Brutal Strike (+1d10)");
        if (lvl >= 11) c.features.push_back("Relentless Rage");
        if (lvl >= 13) c.features.push_back("Improved Brutal Strike");
        if (lvl >= 15) c.features.push_back("Persistent Rage");
        if (lvl >= 17) c.features.push_back("Improved Brutal Strike (+2d10)");
        if (lvl >= 18) c.features.push_back("Indomitable Might");
        if (lvl >= 20) c.features.push_back("Primal Champion (+4 STR & CON, max 25)"); // Capstone stat boost
        break;
    case CharacterClass::Bard:
        if (lvl >= 1)  c.features.push_back("Bardic Inspiration (d6), Spellcasting");
        if (lvl >= 2)  c.features.push_back("Expertise (2 skills), Jack of All Trades");
        if (lvl >= 3)  c.features.push_back("Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Font of Inspiration (d8, Short Rest recharge)");
        if (lvl >= 7)  c.features.push_back("Countercharm");
        if (lvl >= 9)  c.features.push_back("Expertise (2 more skills)");
        if (lvl >= 10) c.features.push_back("Magical Secrets (Bardic Inspiration d10)");
        if (lvl >= 15) c.features.push_back("Bardic Inspiration (d12)");
        if (lvl >= 18) c.features.push_back("Superior Inspiration");
        if (lvl >= 20) c.features.push_back("Words of Creation (Power Word Heal & Kill)");
        break;
    case CharacterClass::Cleric:
        if (lvl >= 1)  c.features.push_back("Spellcasting, Divine Order (Protector or Thaumaturge)");
        if (lvl >= 2)  c.features.push_back("Channel Divinity (Turn Undead / Divine Spark)");
        if (lvl >= 3)  c.features.push_back("Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Sear Undead");
        if (lvl >= 7)  c.features.push_back("Blessed Strikes (Divine Strike or Potent Spellcasting)");
        if (lvl >= 10) c.features.push_back("Divine Intervention");
        if (lvl >= 14) c.features.push_back("Improved Blessed Strikes");
        if (lvl >= 20) c.features.push_back("Greater Divine Intervention");
        break;
    case CharacterClass::Druid:
        if (lvl >= 1)  c.features.push_back("Spellcasting, Druidic, Primal Order (Magician or Warden)");
        if (lvl >= 2)  c.features.push_back("Wild Shape, Wild Companion");
        if (lvl >= 3)  c.features.push_back("Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Wild Resurgence");
        if (lvl >= 7)  c.features.push_back("Elemental Fury (Potent Spellcasting or Primal Strike)");
        if (lvl >= 15) c.features.push_back("Improved Elemental Fury");
        if (lvl >= 18) c.features.push_back("Beast Spells");
        if (lvl >= 20) c.features.push_back("Archdruid");
        break;
    case CharacterClass::Fighter:
        if (lvl >= 1)  c.features.push_back("Fighting Style, Second Wind, Weapon Mastery (3)");
        if (lvl >= 2)  c.features.push_back("Action Surge (1/rest), Tactical Mind");
        if (lvl >= 3)  c.features.push_back("Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Extra Attack, Tactical Shift");
        if (lvl >= 6)  c.features.push_back("Level 6: Bonus Fighter ASI / Feat"); // Fighter extra ASI
        if (lvl >= 9)  c.features.push_back("Indomitable (1/day), Tactical Master");
        if (lvl >= 11) c.features.push_back("Two Extra Attacks (3 attacks/Action)");
        if (lvl >= 13) c.features.push_back("Indomitable (2/day), Studied Attacks");
        if (lvl >= 14) c.features.push_back("Level 14: Bonus Fighter ASI / Feat"); // Fighter extra ASI
        if (lvl >= 17) c.features.push_back("Action Surge (2/rest), Indomitable (3/day)");
        if (lvl >= 20) c.features.push_back("Three Extra Attacks (4 attacks/Action)");
        break;
    case CharacterClass::Monk:
        if (lvl >= 1)  c.features.push_back("Martial Arts (1d6), Unarmored Defense");
        if (lvl >= 2)  c.features.push_back("Monk's Focus, Unarmored Movement (+10 ft), Uncanny Metabolism");
        if (lvl >= 3)  c.features.push_back("Deflect Attacks, Subclass: " + c.subclass);
        if (lvl >= 4)  c.features.push_back("Slow Fall");
        if (lvl >= 5)  c.features.push_back("Extra Attack, Stunning Strike, Martial Arts (1d8)");
        if (lvl >= 6)  c.features.push_back("Empowered Strikes (Force damage)");
        if (lvl >= 7)  c.features.push_back("Evasion");
        if (lvl >= 9)  c.features.push_back("Acrobatic Movement");
        if (lvl >= 10) c.features.push_back("Heightened Focus, Self-Restoration");
        if (lvl >= 11) c.features.push_back("Martial Arts (1d10)");
        if (lvl >= 13) c.features.push_back("Deflect Energy");
        if (lvl >= 14) c.features.push_back("Disciplined Survivor (Proficiency in all saves)");
        if (lvl >= 15) c.features.push_back("Perfect Focus");
        if (lvl >= 17) c.features.push_back("Martial Arts (1d12)");
        if (lvl >= 18) c.features.push_back("Superior Defense");
        if (lvl >= 20) c.features.push_back("Body and Mind (+4 DEX & WIS, max 25)"); // Capstone stat boost
        break;
    case CharacterClass::Paladin:
        if (lvl >= 1)  c.features.push_back("Lay on Hands, Spellcasting, Weapon Mastery (2)");
        if (lvl >= 2)  c.features.push_back("Fighting Style, Paladin's Smite (Free Divine Smite 1/day)");
        if (lvl >= 3)  c.features.push_back("Channel Divinity, Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Extra Attack, Faithful Steed");
        if (lvl >= 6)  c.features.push_back("Aura of Protection (+CHA to saves)");
        if (lvl >= 9)  c.features.push_back("Abjure Foes");
        if (lvl >= 10) c.features.push_back("Aura of Courage");
        if (lvl >= 11) c.features.push_back("Radiant Strikes (+1d8 Radiant on melee hits)");
        if (lvl >= 14) c.features.push_back("Restoring Touch");
        if (lvl >= 18) c.features.push_back("Aura Expansion (30 ft)");
        break;
    case CharacterClass::Ranger:
        if (lvl >= 1)  c.features.push_back("Spellcasting, Favored Enemy (Free Hunter's Mark), Weapon Mastery (2)");
        if (lvl >= 2)  c.features.push_back("Deft Explorer, Fighting Style");
        if (lvl >= 3)  c.features.push_back("Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Extra Attack");
        if (lvl >= 6)  c.features.push_back("Roving (+10 ft speed, Climb & Swim speed)");
        if (lvl >= 9)  c.features.push_back("Expertise (2 skills)");
        if (lvl >= 10) c.features.push_back("Tireless");
        if (lvl >= 13) c.features.push_back("Relentless Hunter (Unbreakable Hunter's Mark concentration)");
        if (lvl >= 14) c.features.push_back("Nature's Veil");
        if (lvl >= 17) c.features.push_back("Precise Hunter (Advantage vs Hunter's Mark target)");
        if (lvl >= 18) c.features.push_back("Feral Senses (Blindsight 30 ft)");
        if (lvl >= 20) c.features.push_back("Foe Slayer (Hunter's Mark die becomes d10)");
        break;
    case CharacterClass::Rogue:
        if (lvl >= 1)  c.features.push_back("Expertise (2 skills), Sneak Attack (1d6), Thieves' Cant, Weapon Mastery (2)");
        if (lvl >= 2)  c.features.push_back("Cunning Action");
        if (lvl >= 3)  c.features.push_back("Steady Aim, Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Cunning Strike, Uncanny Dodge (Sneak Attack 3d6)");
        if (lvl >= 6)  c.features.push_back("Expertise (2 more skills)");
        if (lvl >= 7)  c.features.push_back("Evasion, Reliable Talent");
        if (lvl >= 10) c.features.push_back("Level 10: Bonus Rogue ASI / Feat"); // Rogue extra ASI
        if (lvl >= 11) c.features.push_back("Improved Cunning Strike (Sneak Attack 6d6)");
        if (lvl >= 14) c.features.push_back("Devious Strikes");
        if (lvl >= 15) c.features.push_back("Slippery Mind (WIS & CHA save proficiency)");
        if (lvl >= 18) c.features.push_back("Elusive");
        if (lvl >= 20) c.features.push_back("Stroke of Luck (Sneak Attack 10d6)");
        break;
    case CharacterClass::Sorcerer:
        if (lvl >= 1)  c.features.push_back("Spellcasting, Innate Sorcery");
        if (lvl >= 2)  c.features.push_back("Font of Magic (Sorcery Points), Metamagic (2 options)");
        if (lvl >= 3)  c.features.push_back("Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Sorcerous Restoration");
        if (lvl >= 7)  c.features.push_back("Sorcery Incarnate");
        if (lvl >= 10) c.features.push_back("Metamagic (2 more options)");
        if (lvl >= 17) c.features.push_back("Metamagic (2 more options)");
        if (lvl >= 20) c.features.push_back("Arcane Apotheosis");
        break;
    case CharacterClass::Warlock:
        if (lvl >= 1)  c.features.push_back("Eldritch Invocations (1), Pact Magic");
        if (lvl >= 2)  c.features.push_back("Magical Cunning, Eldritch Invocations (3 total)");
        if (lvl >= 3)  c.features.push_back("Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Eldritch Invocations (5 total)");
        if (lvl >= 9)  c.features.push_back("Contact Patron, Eldritch Invocations (7 total)");
        if (lvl >= 11) c.features.push_back("Mystic Arcanum (6th-level spell)");
        if (lvl >= 13) c.features.push_back("Mystic Arcanum (7th-level spell)");
        if (lvl >= 15) c.features.push_back("Mystic Arcanum (8th-level spell), Eldritch Invocations (9 total)");
        if (lvl >= 17) c.features.push_back("Mystic Arcanum (9th-level spell)");
        if (lvl >= 18) c.features.push_back("Eldritch Invocations (10 total)");
        if (lvl >= 20) c.features.push_back("Eldritch Master");
        break;
    case CharacterClass::Wizard:
        if (lvl >= 1)  c.features.push_back("Spellcasting, Ritual Adept, Arcane Recovery");
        if (lvl >= 2)  c.features.push_back("Scholar (Expertise in an academic skill)");
        if (lvl >= 3)  c.features.push_back("Subclass: " + c.subclass);
        if (lvl >= 5)  c.features.push_back("Memorize Spell");
        if (lvl >= 18) c.features.push_back("Spell Mastery");
        if (lvl >= 20) c.features.push_back("Signature Spells");
        break;
    }

    // Alphabetize all unlocked class features and ASI milestones for clean output
    std::sort(c.features.begin(), c.features.end());
}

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
            // Grant a spellcasting ability (INT for Sage, otherwise WIS) if the character isn't already a caster
            if (c.spellcastingAbility == SpellAbility::NONE) {
                c.spellcastingAbility = (c.background == CharacterBackground::Sage) ? SpellAbility::INT : SpellAbility::WIS;
            }
            // Add default Magic Initiate cantrip and 1st-level reaction spell
            c.preparedSpells.push_back({ "Guidance (Magic Initiate)", 0, ActionEconomy::Action,   false, SpellAbility::NONE, "", "Utility", true });
            c.preparedSpells.push_back({ "Shield (Magic Initiate)",   1, ActionEconomy::Reaction, false, SpellAbility::NONE, "", "+5 AC",   false });
        }
    }
}

// Populates the character's prepared/known cantrips and leveled spells based on class and highest spell slot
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

    // Pools of candidate cantrips and leveled spells for the character's class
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
        { "Guiding Bolt",     1, ActionEconomy::Action,      true,  SpellAbility::NONE, "4d6",  "Radiant" ,  false },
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
        // Half-casters (Paladin/Ranger) do not receive class cantrips in 2024 rules; populate leveled smites up to 5th level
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
        // Standard Pact Magic spells (levels 1 through 5)
        leveledPool = {
        { "Hex",             1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "1d6",  "Necrotic", true },
        { "Hellish Rebuke",  1, ActionEconomy::Reaction,    false, SpellAbility::DEX,  "2d10", "Fire",     false },
        { "Darkness",        2, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Control",  true },
        { "Hunger of Hadar", 3, ActionEconomy::Action,      false, SpellAbility::DEX,  "2d6",  "Cold",     true },
        { "Shadow of Moil",  4, ActionEconomy::Action,      false, SpellAbility::NONE, "2d8",  "Necrotic", true },
        { "Synaptic Static", 5, ActionEconomy::Action,      false, SpellAbility::INT,  "8d6",  "Psychic",  false }
        };
        // Append high-level Mystic Arcanum spells (6th–9th level) as Warlock reaches each milestone
        if (c.level >= 11) leveledPool.push_back({ "Soul Cage (Arcanum)",          6, ActionEconomy::Reaction, false, SpellAbility::NONE, "",    "Utility", false });
        if (c.level >= 13) leveledPool.push_back({ "Forcecage (Arcanum)",          7, ActionEconomy::Action,   false, SpellAbility::CHA,  "",    "Control", true });
        if (c.level >= 15) leveledPool.push_back({ "Maddening Darkness (Arcanum)", 8, ActionEconomy::Action,   false, SpellAbility::WIS,  "8d8", "Psychic", true });
        if (c.level >= 17) leveledPool.push_back({ "Foresight (Arcanum)",          9, ActionEconomy::Action,   false, SpellAbility::NONE, "",    "Buff",    false });
        break;
    case CharacterClass::Wizard:
    default:
        // Wizard spell list also serves as the default arcane fallback (e.g., for Eldritch Knight / Arcane Trickster)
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
    // (Warlocks also include their 6th–9th level Mystic Arcanum spells even though Pact slots cap at 5th)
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

    // Assign Hit Die size and average fixed HP gain per level after Level 1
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

    // Level 1 grants max Hit Die + CON; subsequent levels use average gain + CON
    c.hp = (hitDie + conMod) + ((c.level - 1) * (avgGain + conMod));

    // Apply Dwarf racial trait bonus (+1 Max HP per character level)
    if (c.race == CharacterRace::Dwarf) {
        c.hp += c.level;
    }

    // Guarantee at least 1 HP per character level even with a negative Constitution modifier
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

    // Randomly equip starting weapons and mark them proficient (plus Weapon Mastery for eligible martial classes)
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

// Factory function that constructs and initializes a complete Character from user selections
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

    // Roll 4d6 drop lowest for each of the 6 ability scores (STR, DEX, CON, INT, WIS, CHA)
    for (int i = 0; i < ABILITY_COUNT; ++i) {
        c.scores[i] = roll4d6DropLowest(rng);
    }

    // Apply background boosts/feats, class progression/equipment, and final Armor Class
    applyBackgroundAndFeats(c);
    applyClassDetails(c, rng);
    c.armorClass = calculateAC(c);

    return c;
}

// Advances an existing character by 1 level (up to Level 20) and recalculates HP, spells, features, and actions
void levelUp(Character& c, std::mt19937& rng) {
    if (c.level >= 20) {
        std::cout << c.name << " is already at maximum level (20)!\n";
        return;
    }

    c.level++;

    // Determine fixed average HP gain per level based on class Hit Die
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

    // Calculate total HP gained this level, including Dwarf (+1) and Tough (+2) per-level bonuses (minimum +1 HP)
    bool hasTough = (std::find(c.originFeats.begin(), c.originFeats.end(), OriginFeat::Tough) != c.originFeats.end());
    int hpGain = std::max(1, avgGain + conMod + (c.race == CharacterRace::Dwarf ? 1 : 0) + (hasTough ? 2 : 0));
    c.hp += hpGain;

    // Refresh spell slots and prepared spells for the new level
    applySpellSlots(c);
    refreshClassSpells(c, rng);

    // Recalculate Initiative (accounting for updated Proficiency Bonus if Alert is owned) and re-append Magic Initiate spells
    int profBonus = CombatSystem::getProficiencyBonus(c.level);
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

    // Check high-level saving throw milestones (Monk L14 Disciplined Survivor, Rogue L15 Slippery Mind)
    if (c.charClass == CharacterClass::Monk && c.level >= 14) {
        c.savingThrowProfs.fill(true);
    }
    if (c.charClass == CharacterClass::Rogue && c.level >= 15) {
        c.savingThrowProfs[WIS] = true;
        c.savingThrowProfs[CHA] = true;
    }

    // Refresh unlocked species traits, class features, AC, and combat actions
    applyRaceFeatures(c);
    applyClassFeatures(c);
    c.armorClass = calculateAC(c);
    c.actions = CombatSystem::buildActionList(
        c.level,
        c.scores,
        c.spellcastingAbility,
        c.equippedWeapons,
        c.proficientWeapons,
        c.masteredWeapons,
        c.preparedSpells
    );

    std::cout << "\n*** LEVEL UP! " << c.name << " is now Level " << c.level
        << " (+" << hpGain << " HP) ***\n";
}

// Formats and writes the complete character sheet to any output stream (std::cout or std::ofstream)
void writeSheet(std::ostream& out, const Character& c) {
    int profBonus = CombatSystem::getProficiencyBonus(c.level);

    // Header & core combat summary (Name, Level/Class/Subclass, Background, Armor, HP, AC, Initiative)
    out << "========================================\n";
    out << "       D&D 5e (2024) CHARACTER SHEET    \n";
    out << "========================================\n";
    out << "Name:       " << c.name << "\n";
    out << "Level:      " << c.level << " " << getClassName(c.charClass) << " (" << c.subclass << ")\n";
    out << "Background: " << getBackgroundName(c.background) << "\n";
    out << "Armor:      " << getArmorName(c.armor) << (c.hasShield ? " + Shield" : "") << "\n";
    out << "HP:         " << c.hp << "   |   AC: " << c.armorClass
        << "   |   Initiative: " << (c.initiativeBonus >= 0 ? "+" : "") << c.initiativeBonus << "\n";

    // Six core Ability Scores and their signed modifiers
    out << "----------------------------------------\n";
    out << "ABILITY SCORES:\n";
    const std::array<std::string, 6> statNames = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };
    for (int i = 0; i < ABILITY_COUNT; ++i) {
        int mod = getModifier(c.scores[i]);
        out << "  " << statNames[i] << ": " << c.scores[i]
            << " (" << (mod >= 0 ? "+" : "") << mod << ")\n";
    }

    // Saving Throws (adds Proficiency Bonus if proficient, marked with '*')
    out << "----------------------------------------\n";
    out << "SAVING THROWS (* = Proficient):\n";
    for (int i = 0; i < ABILITY_COUNT; ++i) {
        int saveMod = getModifier(c.scores[i]) + (c.savingThrowProfs[i] ? profBonus : 0);
        out << (c.savingThrowProfs[i] ? " * " : "   ")
            << statNames[i] << ": " << (saveMod >= 0 ? "+" : "") << saveMod << "\n";
    }

    // Proficient Skills mapped to their governing ability score + Proficiency Bonus
    if (!c.skillProfs.empty()) {
        auto getSkillAbility = [](const std::string& sk) -> int {
            if (sk == "Athletics") return STR;
            if (sk == "Acrobatics" || sk == "Sleight of Hand" || sk == "Stealth") return DEX;
            if (sk == "Arcana" || sk == "History" || sk == "Investigation" || sk == "Nature" || sk == "Religion") return INT;
            if (sk == "Animal Handling" || sk == "Insight" || sk == "Medicine" || sk == "Perception" || sk == "Survival") return WIS;
            return CHA;
            };

        out << "----------------------------------------\n";
        out << "SKILL PROFICIENCIES (PB +" << profBonus << "):\n";
        for (const auto& sk : c.skillProfs) {
            int statIdx = getSkillAbility(sk);
            int totalMod = getModifier(c.scores[statIdx]) + profBonus;
            out << "  * " << sk << " (" << statNames[statIdx] << "): "
                << (totalMod >= 0 ? "+" : "") << totalMod << "\n";
        }
    }

    // Available Spell Slots by level (displayed only if the character has at least one slot)
    bool hasSlots = false;
    for (int s : c.spellSlots) {
        if (s > 0) { hasSlots = true; break; }
    }
    if (hasSlots) {
        out << "----------------------------------------\n";
        out << "SPELL SLOTS: ";
        for (int i = 0; i < 9; ++i) {
            if (c.spellSlots[i] > 0) {
                out << "L" << (i + 1) << " [" << c.spellSlots[i] << "]  ";
            }
        }
        out << "\n";
    }

    // Origin Feats section
    if (!c.originFeats.empty()) {
        out << "----------------------------------------\n";
        out << "ORIGIN FEATS:\n";
        for (OriginFeat feat : c.originFeats) {
            out << "  * " << getOriginFeatName(feat) << "\n";
        }
    }

    // Species / Racial traits section
    if (!c.raceFeatures.empty()) {
        out << "----------------------------------------\n";
        out << "SPECIES / RACIAL ABILITIES:\n";
        for (const auto& trait : c.raceFeatures) {
            out << "  * " << trait << "\n";
        }
    }

    // Class features and ASI/Feat milestones section
    if (!c.features.empty()) {
        out << "----------------------------------------\n";
        out << "CLASS ABILITIES & FEATURES:\n";
        for (const auto& feat : c.features) {
            out << "  * " << feat << "\n";
        }
    }

    // Combat actions, weapon attacks, and prepared spells with hit/save DC, damage, and notes
    out << "----------------------------------------\n";
    out << "COMBAT ACTIONS & SPELLS:\n";
    for (const auto& act : c.actions) {
        out << "  * " << act.name
            << " | " << act.hitOrSaveText
            << " | " << act.damageText << "\n";
        if (!act.notes.empty()) {
            out << "      -> " << act.notes << "\n";
        }
    }
    out << "========================================\n";
}

// Prints the formatted character sheet directly to the console window
void printSheet(const Character& c) {
    writeSheet(std::cout, c);
}

// Exports the formatted character sheet to a "<Name>_Sheet.txt" file (or "CharacterSheet.txt" if unnamed)
void saveSheetToFile(const Character& c) {
    std::string filename = c.name.empty() ? "CharacterSheet.txt" : (c.name + "_Sheet.txt");
    std::ofstream file(filename);

    // Verify the file opened successfully before writing the sheet
    if (file.is_open()) {
        writeSheet(file, c);
        std::cout << "Saved character sheet to " << filename << "\n";
    }
    else {
        std::cout << "Error: Could not open file for saving.\n";
    }
}
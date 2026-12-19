#include "Class.h"
#include "FeatDatabase.h"
#include "ItemDatabase.h"
#include "Race.h"
#include "SpellDatabase.h"
#include <algorithm>
#include <cmath>
#include <functional>
#include <iostream>
#include <numeric>

int roll4d6DropLowest(std::mt19937& rng) {
    std::uniform_int_distribution<int> d6(1, 6);
    std::array<int, 4> rolls{};
    for (int i = 0; i < 4; ++i) {
        rolls[i] = d6(rng);
    }
    std::sort(rolls.begin(), rolls.end());
    return std::accumulate(rolls.begin() + 1, rolls.end(), 0);
}

int getModifier(int score) {
    return static_cast<int>(std::floor((score - 10) / 2.0));
}

std::string getClassName(CharacterClass cClass) {
    static const std::array<std::string, 12> names = {
        "Barbarian", "Bard", "Cleric", "Druid", "Fighter", "Monk",
        "Paladin", "Ranger", "Rogue", "Sorcerer", "Warlock", "Wizard"
    };
    int idx = static_cast<int>(cClass) - 1;
    return (idx >= 0 && idx < 12) ? names[idx] : "Unknown";
}

std::string getBackgroundName(CharacterBackground bg) {
	static const std::array<std::string, 16> names = {
		"Acolyte", "Criminal", "Guard", "Guide", "Sage", "Soldier",
		"Artisan", "Charlatan", "Entertainer", "Farmer", "Hermit",
		"Merchant", "Noble", "Sailor", "Scribe", "Wayfarer"
	};
	int idx = static_cast<int>(bg) - 1;
	return (idx >= 0 && idx < 16) ? names[idx] : "Unknown";
}

std::string getOriginFeatName(OriginFeat feat) {
	static const std::array<std::string, 10> names = {
		"Alert", "Magic Initiate", "Savage Attacker", "Tough",
		"Crafter", "Healer", "Lucky", "Musician", "Skilled", "Tavern Brawler"
	};
	int idx = static_cast<int>(feat) - 1;
	return (idx >= 0 && idx < 10) ? names[idx] : "Unknown";
}

std::vector<std::string> getSubclassesForClass(CharacterClass cClass) {
	switch (cClass) {
	case CharacterClass::Barbarian: return { "Path of the Berserker", "Path of the Wild Heart", "Path of the World Tree", "Path of the Zealot" };
	case CharacterClass::Bard:      return { "College of Dance", "College of Glamour", "College of Lore", "College of Valor" };
	case CharacterClass::Cleric:    return { "Life Domain", "Light Domain", "Trickery Domain", "War Domain" };
	case CharacterClass::Druid:     return { "Circle of the Land", "Circle of the Moon", "Circle of the Sea", "Circle of the Stars" };
	case CharacterClass::Fighter:   return { "Battle Master", "Champion", "Eldritch Knight", "Psi Warrior" };
	case CharacterClass::Monk:      return { "Warrior of Mercy", "Warrior of Shadow", "Warrior of the Elements", "Warrior of the Open Hand" };
	case CharacterClass::Paladin:   return { "Oath of Devotion", "Oath of Glory", "Oath of the Ancients", "Oath of Vengeance" };
	case CharacterClass::Ranger:    return { "Beast Master", "Fey Wanderer", "Gloom Stalker", "Hunter" };
	case CharacterClass::Rogue:     return { "Arcane Trickster", "Assassin", "Soulknife", "Thief" };
	case CharacterClass::Sorcerer:  return { "Aberrant Sorcery", "Clockwork Sorcery", "Draconic Sorcery", "Wild Magic Sorcery" };
	case CharacterClass::Warlock:   return { "Archfey Patron", "Celestial Patron", "Fiend Patron", "Great Old One Patron" };
	case CharacterClass::Wizard:    return { "Abjurer", "Diviner", "Evoker", "Illusionist" };
	default:                        return {};
	}
}

int calculateAC(const Character& c) {
	int dexMod = getModifier(c.scores.at(DEX));
	int conMod = getModifier(c.scores.at(CON));
	int wisMod = getModifier(c.scores.at(WIS));
	int shieldBonus = c.hasShield ? 2 : 0;

	if (c.armor == ArmorType::Unarmored) {
		int baseAC = 10 + dexMod;
		bool hasBarb = (c.charClass == CharacterClass::Barbarian || (c.isMulticlass && c.secondClass == CharacterClass::Barbarian));
		bool hasMonk = (c.charClass == CharacterClass::Monk || (c.isMulticlass && c.secondClass == CharacterClass::Monk));

		if (hasBarb) baseAC = std::max(baseAC, 10 + dexMod + conMod);
		if (hasMonk && !c.hasShield) baseAC = std::max(baseAC, 10 + dexMod + wisMod);
		return baseAC + shieldBonus;
	}

	switch (c.armor) {
	case ArmorType::Leather:        return 11 + dexMod + shieldBonus;
	case ArmorType::StuddedLeather: return 12 + dexMod + shieldBonus;
	case ArmorType::Hide:           return 12 + std::min(dexMod, 2) + shieldBonus;
	case ArmorType::ChainShirt:     return 13 + std::min(dexMod, 2) + shieldBonus;
	case ArmorType::ScaleMail:      return 14 + std::min(dexMod, 2) + shieldBonus;
	case ArmorType::Breastplate:    return 14 + std::min(dexMod, 2) + shieldBonus;
	case ArmorType::HalfPlate:      return 15 + std::min(dexMod, 2) + shieldBonus;
	case ArmorType::RingMail:       return 14 + shieldBonus;
	case ArmorType::ChainMail:      return 16 + shieldBonus;
	case ArmorType::Splint:         return 17 + shieldBonus;
	case ArmorType::Plate:          return 18 + shieldBonus;
	default:                        return 10 + dexMod + shieldBonus;
	}
}

int getEffectiveCasterLevels(CharacterClass cls, const std::string& sub, int clsLvl) {
	if (clsLvl <= 0) return 0;
	switch (cls) {
	case CharacterClass::Bard:
	case CharacterClass::Cleric:
	case CharacterClass::Druid:
	case CharacterClass::Sorcerer:
	case CharacterClass::Wizard:
		return clsLvl;
	case CharacterClass::Paladin:
	case CharacterClass::Ranger:
		return (clsLvl + 1) / 2;
	default:
		if ((sub == "Eldritch Knight" || sub == "Arcane Trickster") && clsLvl >= 3) {
			return clsLvl / 3;
		}
		return 0;
	}
}

std::string getArmorName(ArmorType armor) {
    static const std::array<std::string, 12> names = {
        "Unarmored", "Leather Armor (Light)", "Studded Leather Armor (Light)",
        "Hide Armor (Medium)", "Chain Shirt (Medium)", "Scale Mail (Medium)",
        "Breastplate (Medium)", "Half Plate (Medium)", "Ring Mail (Heavy)",
        "Chain Mail (Heavy)", "Splint Armor (Heavy)", "Plate Armor (Heavy)"
    };
    int idx = static_cast<int>(armor) - 1;
    return (idx >= 0 && idx < 12) ? names[idx] : "Unarmored";
}

	if (effCasterLvl > 0) {
		c.spellSlots = fullCasterTable[std::min(20, effCasterLvl) - 1];
	}

	int warlockLvl = (c.charClass == CharacterClass::Warlock) ? c.level
		: (c.isMulticlass && c.secondClass == CharacterClass::Warlock) ? c.secondLevel : 0;
	if (warlockLvl > 0) {
		int pactCount = (warlockLvl == 1) ? 1 : (warlockLvl <= 10) ? 2 : (warlockLvl <= 16) ? 3 : 4;
		int pactLevel = std::min(5, (warlockLvl + 1) / 2);
		c.spellSlots[pactLevel - 1] += pactCount;
	}
}

void applyRaceFeatures(Character& c) {
	c.raceFeatures.clear();
	int totalLvl = c.level + (c.isMulticlass ? c.secondLevel : 0);

	switch (c.race) {
	case CharacterRace::Dragonborn:
		c.raceFeatures.push_back("Draconic Ancestry, Damage Resistance, Darkvision (60 ft)");
		c.raceFeatures.push_back("Breath Weapon (Line or Cone, DEX save)");
		if (totalLvl >= 5) c.raceFeatures.push_back("Draconic Flight (Spectral wings for 10 mins)");
		break;
	case CharacterRace::Dwarf:
		c.raceFeatures.push_back("Darkvision (120 ft), Dwarven Resilience (Poison resistance)");
		c.raceFeatures.push_back("Dwarven Toughness (+1 HP per level), Stonecunning (Tremorsense 60 ft)");
		break;
	case CharacterRace::Elf:
		c.raceFeatures.push_back("Darkvision (60 ft), Fey Ancestry, Keen Senses, Trance");
		c.raceFeatures.push_back("Elven Lineage (Cantrip at L1, L3 spell, L5 spell)");
		break;
	case CharacterRace::Gnome:
		c.raceFeatures.push_back("Darkvision (60 ft), Gnomish Cunning (Advantage on INT/WIS/CHA saves)");
		c.raceFeatures.push_back("Gnomish Lineage (Minor Illusion / Speak with Animals)");
		break;
	case CharacterRace::HalfElf:
		c.raceFeatures.push_back("Darkvision (60 ft), Fey Ancestry, Skill Versatility (+2 Skills)");
		break;
	case CharacterRace::Halfling:
		c.raceFeatures.push_back("Brave (Advantage vs Frightened), Halfling Nimbleness");
		c.raceFeatures.push_back("Luck (Reroll 1s on d20 Tests), Naturally Stealthy");
		break;
	case CharacterRace::HalfOrc:
		c.raceFeatures.push_back("Darkvision (60 ft), Relentless Endurance (Drop to 1 HP instead of 0)");
		c.raceFeatures.push_back("Savage Attacks (Extra damage die on melee crit)");
		break;
	case CharacterRace::Human:
		c.raceFeatures.push_back("Resourceful (Heroic Inspiration after Long Rest)");
		c.raceFeatures.push_back("Skillful (+1 Skill), Versatile (+1 Origin Feat)");
		break;
	case CharacterRace::Tiefling:
		c.raceFeatures.push_back("Darkvision (60 ft), Otherworldly Presence (Thaumaturgy)");
		c.raceFeatures.push_back("Fiendish Legacy (Damage resistance + L1, L3, L5 spells)");
		break;
	}
}

//ASCII art rows identifying the character's class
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
            R"(     )",
            R"(    [ ? ]    )",
            R"(     )",
            R"(     )",
            R"( [ADVENTURER])"
        };
    }
    int choice = 0;
    while (true) {
        std::cout << "\nChoose a Class (1-12):\n";
        std::cout << " 1. Barbarian   5. Fighter    9. Rogue\n";
        std::cout << " 2. Bard6. Monk      10. Sorcerer\n";
        std::cout << " 3. Cleric      7. Paladin   11. Warlock\n";
        std::cout << " 4. Druid       8. Ranger    12. Wizard\n";
        std::cout << "Enter choice: ";
        if (std::cin >> choice && choice >= 1 && choice <= 12) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return static_cast<CharacterClass>(choice);
        }
        std::cout << "Enter choice (1-4): ";
        if (std::cin >> choice && choice >= 1 && choice <= 4) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return options[choice - 1];
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 4.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
CharacterBackground chooseBackground() {
    int choice = 0;
    while (true) {
        std::cout << "\nChoose a 2024 Background:\n";
        std::cout << " 1. Acolyte     (+2 WIS, +1 INT | Magic Initiate)\n";
        std::cout << " 2. Criminal    (+2 DEX, +1 CON | Alert)\n";
        std::cout << " 3. Guard       (+2 STR, +1 WIS | Alert)\n";
        std::cout << " 4. Guide       (+2 DEX, +1 WIS | Magic Initiate)\n";
        std::cout << " 5. Sage        (+2 INT, +1 WIS | Magic Initiate)\n";
        std::cout << " 6. Soldier     (+2 STR, +1 CON | Savage Attacker)\n";
        std::cout << " 7. Artisan     (+2 INT, +1 STR | Crafter)\n";
        std::cout << " 8. Charlatan   (+2 CHA, +1 DEX | Skilled)\n";
        std::cout << " 9. Entertainer (+2 CHA, +1 DEX | Musician)\n";
        std::cout << "10. Farmer      (+2 CON, +1 WIS | Tough)\n";
        std::cout << "11. Hermit      (+2 WIS, +1 CON | Healer)\n";
        std::cout << "12. Merchant    (+2 CHA, +1 INT | Lucky)\n";
        std::cout << "13. Noble       (+2 CHA, +1 STR | Skilled)\n";
        std::cout << "14. Sailor      (+2 DEX, +1 WIS | Tavern Brawler)\n";
        std::cout << "15. Scribe      (+2 INT, +1 WIS | Skilled)\n";
        std::cout << "16. Wayfarer    (+2 DEX, +1 CHA | Lucky)\n";
        std::cout << "Enter choice (1-16): ";
        if (std::cin >> choice && choice >= 1 && choice <= 16) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return static_cast<CharacterBackground>(choice);
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 16.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
OriginFeat chooseExtraOriginFeat(OriginFeat alreadyChosen) {
    int choice = 0;
    while (true) {
        std::cout << "\nHuman Versatile Trait! Choose a Bonus Origin Feat:\n";
        std::cout << " 1. Alert\n";
        std::cout << " 2. Magic Initiate\n";
        std::cout << " 3. Savage Attacker\n";
        std::cout << " 4. Tough\n";
        std::cout << " 5. Crafter\n";
        std::cout << " 6. Healer\n";
        std::cout << " 7. Lucky\n";
        std::cout << " 8. Musician\n";
        std::cout << " 9. Skilled\n";
        std::cout << "10. Tavern Brawler\n";
        std::cout << "Enter choice (1-10): ";
        if (std::cin >> choice && choice >= 1 && choice <= 10) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            OriginFeat picked = static_cast<OriginFeat>(choice);
            if (picked == alreadyChosen) {
                std::cout << "You already have " << getOriginFeatName(alreadyChosen) << " from your Background! Pick another.\n";
                continue;
            }
            return picked;
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 10.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
int chooseLevel() {
    int lvl = 1;
    while (true) {
        std::cout << "\nEnter starting Character Level (1-20): ";
        if (std::cin >> lvl && lvl >= 1 && lvl <= 20) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return lvl;
        }
        std::cout << "Invalid level. Please enter a number from 1 to 20.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}
ArmorType chooseArmor(bool& hasShield) {
    int choice = 0;
    ArmorType chosen = ArmorType::Unarmored;
    while (true) {
        std::cout << "\nChoose Armor (1-12):\n";
        std::cout << "  1. Unarmored (10 + DEX)\n";
        std::cout << "  2. Leather (11 + DEX)          3. Studded Leather (12 + DEX)\n";
        std::cout << "  4. Hide (12 + DEX max 2)       5. Chain Shirt (13 + DEX max 2)\n";
        std::cout << "  6. Scale Mail (14 + DEX max 2) 7. Breastplate (14 + DEX max 2)\n";
        std::cout << "  8. Half Plate (15 + DEX max 2) 9. Ring Mail (14)\n";
        std::cout << " 10. Chain Mail (16)            11. Splint (17)\n";
        std::cout << " 12. Plate (18)\n";
        std::cout << "Enter choice: ";
        if (std::cin >> choice && choice >= 1 && choice <= 12) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            chosen = static_cast<ArmorType>(choice);
            break;
        }
        std::cout << "Invalid selection. Please enter a number from 1 to 12.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    char shieldChoice = 'n';
    std::cout << "Equip a Shield (+2 AC)? (y/n): ";
    std::cin >> shieldChoice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    hasShield = (shieldChoice == 'y' || shieldChoice == 'Y');

    return static_cast<ArmorType>(choice);
}
    // Prompts the user to roll 4d6 drop lowest, use Standard Array, or manually enter 6 base ability scores
    std::array<int, ABILITY_COUNT> chooseAbilityScores(std::mt19937 & rng) {
        std::array<int, ABILITY_COUNT> scores{};
        const std::array<std::string, ABILITY_COUNT> statNames = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };
        int method = 0;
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
            for (int i = 0; i < ABILITY_COUNT; ++i) {
                scores[i] = roll4d6DropLowest(rng);
            }
        }
        else if (method == 2) {
            scores = { 15, 14, 13, 12, 10, 8 };
        }
        else {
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

// Calculates Armor Class 
int calculateAC(const Character& c) {
    int dexMod = getModifier(c.scores.at(DEX));
    int conMod = getModifier(c.scores.at(CON));
    int wisMod = getModifier(c.scores.at(WIS));
    int shieldBonus = c.hasShield ? 2 : 0;

    if (c.armor == ArmorType::Unarmored) {
        int baseAC = 10 + dexMod;
        bool hasBarb = (c.charClass == CharacterClass::Barbarian || (c.isMulticlass && c.secondClass == CharacterClass::Barbarian));
        bool hasMonk = (c.charClass == CharacterClass::Monk || (c.isMulticlass && c.secondClass == CharacterClass::Monk));

        if (hasBarb) baseAC = std::max(baseAC, 10 + dexMod + conMod);
        if (hasMonk && !c.hasShield) baseAC = std::max(baseAC, 10 + dexMod + wisMod);
        return baseAC + shieldBonus;
    }

    switch (c.armor) {
    case ArmorType::Leather:        return 11 + dexMod + shieldBonus;
    case ArmorType::StuddedLeather: return 12 + dexMod + shieldBonus;
    case ArmorType::Hide:           return 12 + std::min(dexMod, 2) + shieldBonus;
    case ArmorType::ChainShirt:     return 13 + std::min(dexMod, 2) + shieldBonus;
    case ArmorType::ScaleMail:      return 14 + std::min(dexMod, 2) + shieldBonus;
    case ArmorType::Breastplate:    return 14 + std::min(dexMod, 2) + shieldBonus;
    case ArmorType::HalfPlate:      return 15 + std::min(dexMod, 2) + shieldBonus;
    case ArmorType::RingMail:       return 14 + shieldBonus;
    case ArmorType::ChainMail:      return 16 + shieldBonus;
    case ArmorType::Splint:         return 17 + shieldBonus;
    case ArmorType::Plate:          return 18 + shieldBonus;
    default:                        return 10 + dexMod + shieldBonus;
    }
}

int getEffectiveCasterLevels(CharacterClass cls, const std::string& sub, int clsLvl) {
    if (clsLvl <= 0) return 0;
    switch (cls) {
    case CharacterClass::Bard:
    case CharacterClass::Cleric:
    case CharacterClass::Druid:
    case CharacterClass::Sorcerer:
    case CharacterClass::Wizard:
        return clsLvl;
    case CharacterClass::Paladin:
    case CharacterClass::Ranger:
        return (clsLvl + 1) / 2;
    default:
        if ((sub == "Eldritch Knight" || sub == "Arcane Trickster") && clsLvl >= 3) {
            return clsLvl / 3;
        }
        return 0;
    }
}

void applySpellSlots(Character& c) {
    c.spellSlots.fill(0);
    int lvl = c.level;
    static const std::array<std::array<int, 9>, 20> fullCasterTable = { {
        { 2,0,0,0,0,0,0,0,0 },{ 3,0,0,0,0,0,0,0,0 },{ 4,2,0,0,0,0,0,0,0 },{ 4,3,0,0,0,0,0,0,0 },
        { 4,3,2,0,0,0,0,0,0 },{ 4,3,3,0,0,0,0,0,0 },{ 4,3,3,1,0,0,0,0,0 },{ 4,3,3,2,0,0,0,0,0 },
        { 4,3,3,3,1,0,0,0,0 },{ 4,3,3,3,2,0,0,0,0 },{ 4,3,3,3,2,1,0,0,0 },{ 4,3,3,3,2,1,0,0,0 },
        { 4,3,3,3,2,1,1,0,0 },{ 4,3,3,3,2,1,1,0,0 },{ 4,3,3,3,2,1,1,1,0 },{ 4,3,3,3,2,1,1,1,0 },
        { 4,3,3,3,2,1,1,1,1 },{ 4,3,3,3,3,1,1,1,1 },{ 4,3,3,3,3,2,1,1,1 },{ 4,3,3,3,3,2,2,1,1 }
    } };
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
        int pactCount = (lvl == 1) ? 1 : (lvl <= 10) ? 2 : (lvl <= 16) ? 3 : 4;
        int pactLevel = std::min(5, (lvl + 1) / 2);
        c.spellSlots[pactLevel - 1] = pactCount;
        break;
    }
    default:
        if ((c.subclass == "Eldritch Knight" || c.subclass == "Arcane Trickster") && lvl >= 3) {
            int effLvl = std::max(1, lvl / 3);
            c.spellSlots = fullCasterTable[effLvl - 1];
            c.spellcastingAbility = SpellAbility::INT;
        }
        break;
    }
}
void applyBackgroundAndFeats(Character& c) {
    c.originFeats.clear();
    OriginFeat bgFeat = OriginFeat::SavageAttacker;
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
    case CharacterRace::Dwarf:
        c.raceFeatures.push_back("Darkvision (120 ft), Dwarven Resilience (Poison resistance)");
        c.raceFeatures.push_back("Dwarven Toughness (+1 HP per level), Stonecunning (Tremorsense 60 ft)");
        break;
    case CharacterRace::Elf:
        c.raceFeatures.push_back("Darkvision (60 ft), Fey Ancestry, Keen Senses, Trance");
        c.raceFeatures.push_back("Elven Lineage (Cantrip at L1, L3 spell, L5 spell)");
        break;
    case CharacterBackground::Artisan:
        c.scores[INT] = std::min(20, c.scores[INT] + 2);
        c.scores[STR] = std::min(20, c.scores[STR] + 1);
        bgFeat = OriginFeat::Crafter;
        break;
    case CharacterBackground::Charlatan:
        c.scores[CHA] = std::min(20, c.scores[CHA] + 2);
        c.scores[DEX] = std::min(20, c.scores[DEX] + 1);
        bgFeat = OriginFeat::Skilled;
        break;
    case CharacterBackground::Entertainer:
        c.scores[CHA] = std::min(20, c.scores[CHA] + 2);
        c.scores[DEX] = std::min(20, c.scores[DEX] + 1);
        bgFeat = OriginFeat::Musician;
        break;
    case CharacterBackground::Farmer:
        c.scores[CON] = std::min(20, c.scores[CON] + 2);
        c.scores[WIS] = std::min(20, c.scores[WIS] + 1);
        bgFeat = OriginFeat::Tough;
        break;
    case CharacterBackground::Hermit:
        c.scores[WIS] = std::min(20, c.scores[WIS] + 2);
        c.scores[CON] = std::min(20, c.scores[CON] + 1);
        bgFeat = OriginFeat::Healer;
        break;
    case CharacterBackground::Merchant:
        c.scores[CHA] = std::min(20, c.scores[CHA] + 2);
        c.scores[INT] = std::min(20, c.scores[INT] + 1);
        bgFeat = OriginFeat::Lucky;
        break;
    case CharacterBackground::Noble:
        c.scores[CHA] = std::min(20, c.scores[CHA] + 2);
        c.scores[STR] = std::min(20, c.scores[STR] + 1);
        bgFeat = OriginFeat::Skilled;
        break;
    case CharacterBackground::Sailor:
        c.scores[DEX] = std::min(20, c.scores[DEX] + 2);
        c.scores[WIS] = std::min(20, c.scores[WIS] + 1);
        bgFeat = OriginFeat::TavernBrawler;
        break;
    case CharacterBackground::Scribe:
        c.scores[INT] = std::min(20, c.scores[INT] + 2);
        c.scores[WIS] = std::min(20, c.scores[WIS] + 1);
        bgFeat = OriginFeat::Skilled;
        break;
    case CharacterBackground::Wayfarer:
        c.scores[DEX] = std::min(20, c.scores[DEX] + 2);
        c.scores[CHA] = std::min(20, c.scores[CHA] + 1);
        bgFeat = OriginFeat::Lucky;
        break;
    }
    c.originFeats.push_back(bgFeat);
    if (c.race == CharacterRace::Human) {
        c.originFeats.push_back(chooseExtraOriginFeat(bgFeat));
    }
}
void applyProficiencies(Character& c, std::mt19937& rng) {
    c.savingThrowProfs.fill(false);
    c.skillProfs.clear();
    auto addSkill = [&](const std::string& skill) {
        if (std::find(c.skillProfs.begin(), c.skillProfs.end(), skill) == c.skillProfs.end()) {
            c.skillProfs.push_back(skill);
        }
        };
    switch (c.background) {
    case CharacterBackground::Acolyte:
        addSkill("Insight");
        addSkill("Religion");
        break;
    case CharacterRace::HalfElf:
        c.raceFeatures.push_back("Darkvision (60 ft), Fey Ancestry, Skill Versatility (+2 Skills)");
        break;
    case CharacterRace::Halfling:
        c.raceFeatures.push_back("Brave (Advantage vs Frightened), Halfling Nimbleness");
        c.raceFeatures.push_back("Luck (Reroll 1s on d20 Tests), Naturally Stealthy");
        break;
    case CharacterRace::HalfOrc:
        c.raceFeatures.push_back("Darkvision (60 ft), Relentless Endurance (Drop to 1 HP instead of 0)");
        c.raceFeatures.push_back("Savage Attacks (Extra damage die on melee crit)");
        break;
    case CharacterRace::Human:
        c.raceFeatures.push_back("Resourceful (Heroic Inspiration after Long Rest)");
        c.raceFeatures.push_back("Skillful (+1 Skill), Versatile (+1 Origin Feat)");
        break;
    case CharacterRace::Tiefling:
        c.raceFeatures.push_back("Darkvision (60 ft), Otherworldly Presence (Thaumaturgy)");
        c.raceFeatures.push_back("Fiendish Legacy (Damage resistance + L1, L3, L5 spells)");
        break;
    case CharacterBackground::Artisan:
        addSkill("Investigation");
        addSkill("Persuasion");
        break;
    case CharacterBackground::Charlatan:
        addSkill("Deception");
        addSkill("Sleight of Hand");
        break;
    case CharacterBackground::Entertainer:
        addSkill("Acrobatics");
        addSkill("Performance");
        break;
    case CharacterBackground::Farmer:
        addSkill("Animal Handling");
        addSkill("Nature");
        break;
    case CharacterBackground::Hermit:
        addSkill("Medicine");
        addSkill("Religion");
        break;
    case CharacterBackground::Merchant:
        addSkill("Animal Handling");
        addSkill("Persuasion");
        break;
    case CharacterBackground::Noble:
        addSkill("History");
        addSkill("Persuasion");
        break;
    case CharacterBackground::Sailor:
        addSkill("Acrobatics");
        addSkill("Perception");
        break;
    case CharacterBackground::Scribe:
        addSkill("Investigation");
        addSkill("Perception");
        break;
    case CharacterBackground::Wayfarer:
        addSkill("Insight");
        addSkill("Stealth");
        break;
    }
    std::vector<std::string> classSkillPool;
    size_t classSkillCount = 2;
    switch (c.charClass) {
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
    if (c.race == CharacterRace::Human) {
        classSkillCount += 1;
        classSkillPool.push_back("Perception");
        classSkillPool.push_back("Persuasion");
        classSkillPool.push_back("Stealth");
    }
    std::shuffle(classSkillPool.begin(), classSkillPool.end(), rng);
    size_t targetTotal = 2 + classSkillCount;
    for (const auto& candidate : classSkillPool) {
        if (c.skillProfs.size() >= targetTotal) break;
        addSkill(candidate);
    }
    if (c.charClass == CharacterClass::Monk && c.level >= 14) {
        c.savingThrowProfs.fill(true);
    }
    std::sort(c.features.begin(), c.features.end());
}
template <typename T>
std::vector<T> pickRandomItems(std::vector<T> pool, size_t count, std::mt19937& rng) {
    if (pool.empty() || count == 0) return {};
    std::shuffle(pool.begin(), pool.end(), rng);
    if (count < pool.size()) {
        pool.resize(count);
    }
    bool hasSkilled = std::find(
        c.originFeats.begin(), c.originFeats.end(), OriginFeat::Skilled
    ) != c.originFeats.end();
    if (hasSkilled) {
        std::vector<std::string> allSkills = {
        "Acrobatics", "Animal Handling", "Arcana", "Athletics",
        "Deception", "History", "Insight", "Intimidation",
        "Investigation", "Medicine", "Nature", "Perception",
        "Performance", "Persuasion", "Religion", "Sleight of Hand",
        "Stealth", "Survival"
        };
        std::shuffle(allSkills.begin(), allSkills.end(), rng);
        size_t skilledTarget = c.skillProfs.size() + 3;
        for (const auto& candidate : allSkills) {
            if (c.skillProfs.size() >= skilledTarget) break;
            addSkill(candidate);
        }
    }
    std::sort(c.skillProfs.begin(), c.skillProfs.end());
}
void applyRaceFeatures(Character& c) {
    c.raceFeatures.clear();
    int lvl = c.level;
    switch (c.race) {
    case CharacterRace::Dragonborn:
        c.raceFeatures.push_back("Draconic Ancestry, Damage Resistance, Darkvision (60 ft)");
        c.raceFeatures.push_back("Breath Weapon (1d10 elemental cone/line; scales at L5, L11, L17)");
        if (lvl >= 5) c.raceFeatures.push_back("Draconic Flight (Spectral wings for 10 min once per Long Rest)");
        break;
    case CharacterRace::Dwarf:
        c.raceFeatures.push_back("Darkvision (120 ft), Dwarven Resilience (Poison resistance & save advantage)");
        c.raceFeatures.push_back("Dwarven Toughness (+1 HP per level), Stonecunning (Tremorsense 60 ft)");
        break;
    case CharacterRace::Elf:
        c.raceFeatures.push_back("Darkvision (60 ft), Fey Ancestry (Advantage vs Charmed), Trance (4-hr Long Rest)");
        c.raceFeatures.push_back("Elven Lineage (Drow, High Elf, or Wood Elf cantrip & traits), Keen Senses");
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
        if (lvl >= 3) c.raceFeatures.push_back("Fiendish Legacy L3 Spell (Ray of Sickness, False Life, or Hellish Rebuke)");
        if (lvl >= 5) c.raceFeatures.push_back("Fiendish Legacy L5 Spell (Hold Person, Ray of Enfeeblement, or Darkness)");
        break;
    case CharacterRace::Aasimar:
        c.raceFeatures.push_back("Celestial Resistance (Necrotic & Radiant), Darkvision (60 ft)");
        c.raceFeatures.push_back("Healing Hands (PB d4s once/Long Rest), Light Bearer (Light cantrip)");
        if (lvl >= 3) c.raceFeatures.push_back("Celestial Revelation (Heavenly Wings, Inner Radiance, or Necrotic Shroud)");
        break;
    case CharacterRace::Goliath:
        c.raceFeatures.push_back("Giant Ancestry (Cloud, Fire, Frost, Hill, Stone, or Storm boon, PB/Long Rest)");
        c.raceFeatures.push_back("Large Form (at L5, 10 min/Long Rest), Powerful Build, Speed 35 ft");
        break;
    case CharacterRace::Orc:
        c.raceFeatures.push_back("Adrenaline Rush (Bonus Action Dash + Temp HP equal to PB, PB/Rest)");
        c.raceFeatures.push_back("Darkvision (120 ft), Relentless Endurance (Drop to 1 HP instead of 0, 1/Long Rest)");
        break;
    default:
        c.raceFeatures.push_back("Darkvision (60 ft), Versatile Ancestry & Lineage Traits");
        break;
    }
}
void applyClassFeatures(Character& c) {
    c.features.clear();
    int lvl = c.level;
    if (lvl >= 4)  c.features.push_back("Level 4: Ability Score Improvement / General Feat");
    if (lvl >= 8)  c.features.push_back("Level 8: Ability Score Improvement / General Feat");
    if (lvl >= 12) c.features.push_back("Level 12: Ability Score Improvement / General Feat");
    if (lvl >= 16) c.features.push_back("Level 16: Ability Score Improvement / General Feat");
    if (lvl >= 19) c.features.push_back("Level 19: Epic Boon Feat");
    switch (c.charClass) {
    case CharacterClass::Barbarian:
        c.savingThrowProfs[STR] = true; c.savingThrowProfs[CON] = true;
        classSkillPool = { "Animal Handling", "Athletics", "Intimidation", "Nature", "Perception", "Survival" };
        break;
    case CharacterClass::Bard:
        c.savingThrowProfs[DEX] = true; c.savingThrowProfs[CHA] = true;
        skillCount = 3;
        classSkillPool = { "Acrobatics", "Athletics", "Deception", "History", "Insight", "Intimidation", "Perception", "Performance", "Persuasion", "Sleight of Hand", "Stealth" };
        break;
    case CharacterClass::Cleric:
        c.savingThrowProfs[WIS] = true; c.savingThrowProfs[CHA] = true;
        classSkillPool = { "History", "Insight", "Medicine", "Persuasion", "Religion" };
        break;
    case CharacterClass::Druid:
        c.savingThrowProfs[INT] = true; c.savingThrowProfs[WIS] = true;
        classSkillPool = { "Arcana", "Animal Handling", "Insight", "Medicine", "Nature", "Perception", "Religion", "Survival" };
        break;
    case CharacterClass::Fighter:
        c.savingThrowProfs[STR] = true; c.savingThrowProfs[CON] = true;
        classSkillPool = { "Acrobatics", "Animal Handling", "Athletics", "History", "Insight", "Intimidation", "Perception", "Survival" };
        break;
    case CharacterClass::Monk:
        c.savingThrowProfs[STR] = true; c.savingThrowProfs[DEX] = true;
        classSkillPool = { "Acrobatics", "Athletics", "History", "Insight", "Religion", "Stealth" };
        break;
    case CharacterClass::Paladin:
        c.savingThrowProfs[WIS] = true; c.savingThrowProfs[CHA] = true;
        classSkillPool = { "Athletics", "Insight", "Intimidation", "Medicine", "Persuasion", "Religion" };
        break;
    case CharacterClass::Ranger:
        c.savingThrowProfs[STR] = true; c.savingThrowProfs[DEX] = true;
        skillCount = 3;
        classSkillPool = { "Animal Handling", "Athletics", "Insight", "Investigation", "Nature", "Perception", "Stealth", "Survival" };
        break;
    case CharacterClass::Rogue:
        c.savingThrowProfs[DEX] = true; c.savingThrowProfs[INT] = true;
        skillCount = 4;
        classSkillPool = { "Acrobatics", "Athletics", "Deception", "Insight", "Intimidation", "Investigation", "Perception", "Performance", "Persuasion", "Sleight of Hand", "Stealth" };
        break;
    case CharacterClass::Sorcerer:
        c.savingThrowProfs[CON] = true; c.savingThrowProfs[CHA] = true;
        classSkillPool = { "Arcana", "Deception", "Insight", "Intimidation", "Persuasion", "Religion" };
        break;
    case CharacterClass::Warlock:
        c.savingThrowProfs[WIS] = true; c.savingThrowProfs[CHA] = true;
        classSkillPool = { "Arcana", "Deception", "History", "Intimidation", "Investigation", "Nature", "Religion" };
        break;
    case CharacterClass::Wizard:
        c.savingThrowProfs[INT] = true; c.savingThrowProfs[WIS] = true;
        classSkillPool = { "Arcana", "History", "Insight", "Investigation", "Medicine", "Religion" };
        break;
    }
    if (c.charClass == CharacterClass::Monk && c.level >= 14) c.savingThrowProfs.fill(true);
    if (c.charClass == CharacterClass::Rogue && c.level >= 15) {
        c.savingThrowProfs[WIS] = true;
        c.savingThrowProfs[CHA] = true;
    }
    c.skillProfs = pickRandomItems(classSkillPool, skillCount, rng);
    std::vector<std::string> bgSkills;
    switch (c.background) {
    case CharacterBackground::Acolyte:  bgSkills = { "Insight", "Religion" }; break;
    case CharacterBackground::Criminal: bgSkills = { "Sleight of Hand", "Stealth" }; break;
    case CharacterBackground::Guard:    bgSkills = { "Athletics", "Perception" }; break;
    case CharacterBackground::Guide:    bgSkills = { "Stealth", "Survival" }; break;
    case CharacterBackground::Sage:     bgSkills = { "Arcana", "History" }; break;
    case CharacterBackground::Soldier:  bgSkills = { "Athletics", "Intimidation" }; break;
    }
    for (const auto& sk : bgSkills) {
        if (std::find(c.skillProfs.begin(), c.skillProfs.end(), sk) == c.skillProfs.end()) {
            c.skillProfs.push_back(sk);
        }
    }
    std::sort(c.skillProfs.begin(), c.skillProfs.end());
    applyExpertise(c);
}
void applyOriginFeatEffects(Character& c) {
    int totalLvl = c.level + (c.isMulticlass ? c.secondLevel : 0);
    int profBonus = CombatSystem::getProficiencyBonus(totalLvl);
    c.initiativeBonus = getModifier(c.scores.at(DEX));
    for (OriginFeat feat : c.originFeats) {
        if (feat == OriginFeat::Alert) {
            c.initiativeBonus += profBonus;
        }
        else if (feat == OriginFeat::MagicInitiate) {
            c.preparedSpells.push_back({ "Guidance (Magic Initiate)", 0, ActionEconomy::Action,   false, SpellAbility::NONE, "", "Utility", true });
            c.preparedSpells.push_back({ "Shield (Magic Initiate)",   1, ActionEconomy::Reaction, false, SpellAbility::NONE, "", "+5 AC",   false });
        }
        else if (feat == OriginFeat::Tough) {
            c.hp += (2 * totalLvl);
        }
    }
}
void applyBackgroundAndFeatsImpl(Character& c, bool isInteractive) {
    c.originFeats.clear();
    OriginFeat bgFeat = OriginFeat::Tough;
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
        c.scores[CON] = std::min(20, c.scores[CON] + 1);
        bgFeat = OriginFeat::MagicInitiate;
        break;
    case CharacterBackground::Soldier:
        c.scores[STR] = std::min(20, c.scores[STR] + 2);
        c.scores[CON] = std::min(20, c.scores[CON] + 1);
        bgFeat = OriginFeat::SavageAttacker;
        break;
    }
    c.originFeats.push_back(bgFeat);
    if (c.race == CharacterRace::Human) {
        if (isInteractive) {
            c.originFeats.push_back(chooseExtraOriginFeat(bgFeat));
        }
        else {
            c.originFeats.push_back(bgFeat == OriginFeat::Tough ? OriginFeat::Alert : OriginFeat::Tough);
        }
    }
}
void applyBackgroundAndFeats(Character& c) {
    applyBackgroundAndFeatsImpl(c, true);
}
void refreshClassSpells(Character& c, std::mt19937& rng) {
    c.preparedSpells.clear();
    int maxSlotLevel = 0;
    for (int i = 8; i >= 0; --i) {
        if (c.spellSlots[i] > 0) {
            maxSlotLevel = i + 1;
            break;
        }
    }
    if (maxSlotLevel == 0) return;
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
        { "Dissonant Whispers",        1, ActionEconomy::Action,      false, SpellAbility::WIS,  "3d6", "Psychic", false },
        { "Healing Word",              1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "2d4", "Healing", false },
        { "Shatter",                   2, ActionEconomy::Action,      false, SpellAbility::CON,  "3d8", "Thunder", false },
        { "Hypnotic Pattern",          3, ActionEconomy::Action,      false, SpellAbility::WIS,  "",    "Control", true },
        { "Dimension Door",            4, ActionEconomy::Action,      false, SpellAbility::NONE, "",    "Utility", false },
        { "Synaptic Static",           5, ActionEconomy::Action,      false, SpellAbility::INT,  "8d6", "Psychic", false },
        { "Otto's Irresistible Dance", 6, ActionEconomy::Action,      false, SpellAbility::WIS,  "",    "Control", true },
        { "Forcecage",                 7, ActionEconomy::Action,      false, SpellAbility::CHA,  "",    "Control", true },
        { "Power Word Stun",           8, ActionEconomy::Action,      false, SpellAbility::CON,  "",    "Control", false },
        { "Power Word Heal",           9, ActionEconomy::Action,      false, SpellAbility::NONE, "700", "Healing", false }
        };
        break;
    case CharacterClass::Cleric:
        cantripPool = {
        { "Sacred Flame",     0, ActionEconomy::Action, false, SpellAbility::DEX, "1d8", "Radiant",  false },
        { "Toll the Dead",    0, ActionEconomy::Action, false, SpellAbility::WIS, "1d8", "Necrotic", false },
        { "Word of Radiance", 0, ActionEconomy::Action, false, SpellAbility::CON, "1d6", "Radiant",  false }
        };
        leveledPool = {
        { "Guiding Bolt",     1, ActionEconomy::Action,      true,  SpellAbility::NONE, "4d6",  "Radiant", false },
        { "Cure Wounds",      1, ActionEconomy::Action,      false, SpellAbility::NONE, "2d8",  "Healing", false },
        { "Spiritual Weapon", 2, ActionEconomy::BonusAction, true,  SpellAbility::NONE, "1d8",  "Force",   true },
        { "Spirit Guardians", 3, ActionEconomy::Action,      false, SpellAbility::WIS,  "3d8",  "Radiant", true },
        { "Banishment",       4, ActionEconomy::Action,      false, SpellAbility::CHA,  "",     "Control", true },
        { "Flame Strike",     5, ActionEconomy::Action,      false, SpellAbility::DEX,  "10d6", "Fire",    false },
        { "Heal",             6, ActionEconomy::Action,      false, SpellAbility::NONE, "70",   "Healing", false },
        { "Fire Storm",       7, ActionEconomy::Action,      false, SpellAbility::DEX,  "7d10", "Fire",    false },
        { "Sunburst",         8, ActionEconomy::Action,      false, SpellAbility::CON,  "12d6", "Radiant", false },
        { "Mass Heal",        9, ActionEconomy::Action,      false, SpellAbility::NONE, "700",  "Healing", false }
        };
        break;
    case CharacterClass::Druid:
        cantripPool = {
        { "Starry Wisp",   0, ActionEconomy::Action, true, SpellAbility::NONE, "1d8",  "Radiant", false },
        { "Produce Flame", 0, ActionEconomy::Action, true, SpellAbility::NONE, "1d8",  "Fire",    false },
        { "Poison Spray",  0, ActionEconomy::Action
        , true, SpellAbility::NONE, "1d12", "Poison",  false }
        };
        leveledPool = {
        { "Thunderwave",      1, ActionEconomy::Action, false, SpellAbility::CON,  "2d8",     "Thunder",     false },
        { "Entangle",         1, ActionEconomy::Action, false, SpellAbility::STR,  "",        "Control",     true },
        { "Moonbeam",         2, ActionEconomy::Action, false, SpellAbility::CON,  "2d10",    "Radiant",     true },
        { "Call Lightning",   3, ActionEconomy::Action, false, SpellAbility::DEX,  "3d10",    "Lightning",   true },
        { "Ice Storm",        4, ActionEconomy::Action, false, SpellAbility::DEX,  "2d8+4d6", "Bludgeoning", false },
        { "Wall of Stone",    5, ActionEconomy::Action, false, SpellAbility::DEX,  "",        "Control",     true },
        { "Sunbeam",          6, ActionEconomy::Action, false, SpellAbility::CON,  "6d8",     "Radiant",     true },
        { "Reverse Gravity",  7, ActionEconomy::Action, false, SpellAbility::DEX,  "",        "Control",     true },
        { "Incendiary Cloud", 8, ActionEconomy::Action, false, SpellAbility::DEX,  "10d8",    "Fire",        true },
        { "Shapechange",      9, ActionEconomy::Action, false, SpellAbility::NONE, "",        "Buff",        true }
        };
        break;
    case CharacterClass::Paladin:
        leveledPool = {
        { "Divine Smite",    1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "2d8",  "Radiant", false },
        { "Bless",           1, ActionEconomy::Action,      false, SpellAbility::NONE, "",     "Buff",    true },
        { "Shining Smite",   2, ActionEconomy::BonusAction, false, SpellAbility::NONE, "2d6",  "Radiant", true },
        { "Blinding Smite",  3, ActionEconomy::BonusAction, false, SpellAbility::CON,  "3d8",  "Radiant", false },
        { "Banishing Smite", 5, ActionEconomy::BonusAction, false, SpellAbility::NONE, "5d10", "Force",   true }
        };
        break;
    case CharacterClass::Ranger:
        leveledPool = {
        { "Hunter's Mark",    1, ActionEconomy::BonusAction, false, SpellAbility::NONE, "1d6", "Force",     true },
        { "Ensnaring Strike", 1, ActionEconomy::BonusAction, false, SpellAbility::STR,  "1d6", "Piercing",  true },
        { "Spike Growth",     2, ActionEconomy::Action,      false, SpellAbility::NONE, "2d4", "Piercing",  true },
        { "Lightning Arrow",  3, ActionEconomy::BonusAction, false, SpellAbility::DEX,  "4d8", "Lightning", false },
        { "Swift Quiver",     5, ActionEconomy::BonusAction, false, SpellAbility::NONE, "",    "Buff",      true }
        };
        break;
    case CharacterClass::Sorcerer:
        cantripPool = {
        { "Sorcerous Burst", 0, ActionEconomy::Action, true,  SpellAbility::NONE, "1d8",  "Elemental", false },
        { "Fire Bolt",       0, ActionEconomy::Action, true,  SpellAbility::NONE, "1d10", "Fire",      false },
        { "Mind Sliver",     0, ActionEconomy::Action, false, SpellAbility::INT,  "1d6",  "Psychic",   false }
        };
        leveledPool = {
        { "Chromatic Orb",    1, ActionEconomy::Action, true,  SpellAbility::NONE, "3d8",     "Elemental",   false },
        { "Magic Missile",    1, ActionEconomy::Action, false, SpellAbility::NONE, "3d4+3",   "Force",       false },
        { "Scorching Ray",    2, ActionEconomy::Action, true,  SpellAbility::NONE, "6d6",     "Fire",        false },
        { "Fireball",         3, ActionEconomy::Action, false, SpellAbility::DEX,  "8d6",     "Fire",        false },
        { "Ice Storm",        4, ActionEconomy::Action, false, SpellAbility::DEX,  "2d8+4d6", "Bludgeoning", false },
        { "Cone of Cold",     5, ActionEconomy::Action, false, SpellAbility::CON,  "8d8",     "Cold",        false },
        { "Chain Lightning",  6, ActionEconomy::Action, true,  SpellAbility::NONE, "10d8",    "Lightning",   false },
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
    std::vector<Spell> unlockedLeveled;
    for (const Spell& s : leveledPool) {
        if (s.level <= maxSlotLevel) {
            unlockedLeveled.push_back(s);
        }
    }
    for (const Spell& s : pickRandomItems(cantripPool, 2, rng)) {
        c.preparedSpells.push_back(s);
    }
    for (const Spell& s : pickRandomItems(unlockedLeveled, 2, rng)) {
        c.preparedSpells.push_back(s);
    }
}
void applyClassDetails(Character& c, std::mt19937& rng) {
	int conMod = getModifier(c.scores.at(CON));
	int avgGain = getClassAvgHpGain(c.charClass);
	int hitDie = (avgGain - 1) * 2;
	c.hp = (hitDie + conMod) + ((c.level - 1) * (avgGain + conMod));
	if (c.race == CharacterRace::Dwarf) c.hp += c.level;
	if (c.hp < c.level) c.hp = c.level;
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
		weaponPool = {
		{ "Rapier",     true,  false, true, false, "1d8", "Piercing", WeaponMastery::Vex },
		{ "Shortsword", true,  false, true, true,  "1d6", "Piercing", WeaponMastery::Vex },
		{ "Dagger",     false, false, true, true,  "1d4", "Piercing", WeaponMastery::Nick }
		};
		break;
	case CharacterClass::Cleric:
		c.spellcastingAbility = SpellAbility::WIS;
		weaponPool = {
		{ "Mace",           false, false, false, false, "1d6", "Bludgeoning", WeaponMastery::Sap },
		{ "Warhammer",      true,  false, false, false, "1d8", "Bludgeoning", WeaponMastery::Push },
		{ "Light Crossbow", false, true,  false, false, "1d8", "Piercing",    WeaponMastery::Slow }
		};
		break;
	case CharacterClass::Druid:
		c.spellcastingAbility = SpellAbility::WIS;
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
		weaponPool = {
		{ "Dagger",       false, false, true,  true,  "1d4", "Piercing",    WeaponMastery::Nick },
		{ "Quarterstaff", false, false, false, false, "1d6", "Bludgeoning", WeaponMastery::Topple }
		};
		break;
	case CharacterClass::Warlock:
		c.spellcastingAbility = SpellAbility::CHA;
		weaponPool = {
		{ "Sickle",       false, false, false, true,  "1d4", "Slashing",    WeaponMastery::Nick },
		{ "Dagger",       false, false, true,  true,  "1d4", "Piercing",    WeaponMastery::Nick },
		{ "Quarterstaff", false, false, false, false, "1d6", "Bludgeoning", WeaponMastery::Topple }
		};
		break;
	case CharacterClass::Wizard:
		c.spellcastingAbility = SpellAbility::INT;
		weaponPool = {
		{ "Quarterstaff", false, false, false, false, "1d6", "Bludgeoning", WeaponMastery::Topple },
		{ "Dagger",       false, false, true,  true,  "1d4", "Piercing",    WeaponMastery::Nick }
		};
		break;
	}
	c.equippedWeapons = pickRandomItems(weaponPool, weaponCount, rng);
	c.proficientWeapons.clear();
	c.masteredWeapons.clear();
	for (size_t i = 0; i < c.equippedWeapons.size(); ++i) {
		c.proficientWeapons.push_back(c.equippedWeapons[i].name);
		if (i < masteryCount) c.masteredWeapons.push_back(c.equippedWeapons[i].name);
	}
	applySpellSlots(c);
	refreshClassSpells(c, rng);
	applyOriginFeatEffects(c);
	applyRaceFeatures(c);
	applyClassFeatures(c);
	applyProficiencies(c, rng);
	c.actions = CombatSystem::buildActionList(
		c.level + (c.isMulticlass ? c.secondLevel : 0),
		c.scores, c.spellcastingAbility,
		c.equippedWeapons, c.proficientWeapons, c.masteredWeapons, c.preparedSpells
	);
}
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
	c.scores = chooseAbilityScores(rng);
	applyRaceBonuses(c.race, c.scores);
	applyBackgroundAndFeats(c);
	applyClassDetails(c, rng);
	ItemDatabase::applyStartingEquipment(c);
	SpellDatabase::applySubclassSpells(c);
	FeatDatabase::openFeatMenu(c);
	ItemDatabase::openEquipmentMenu(c);
	if (c.charClass == CharacterClass::Warlock) SpellDatabase::openInvocationMenu(c);
	if (c.spellcastingAbility != SpellAbility::NONE) SpellDatabase::openSpellbookMenu(c);
	ItemDatabase::applyMagicItemEffects(c);
	c.armorClass = calculateAC(c);
	return c;
}
static void writeSheet(std::ostream& out, const Character& c) {
    auto art = getClassAsciiArt(c.charClass);
    std::string classLine = "Level " + std::to_string(c.level) + " " + getClassName(c.charClass);
    if (!c.subclass.empty()) {
        classLine += " (" + c.subclass + ")";
    }
    std::array<std::string, 5> headerLines = {
    "Name:       " + c.name,
    "Class:      " + classLine,
    "Background: " + getBackgroundName(c.background),
    "HP: " + std::to_string(c.hp)
    + "   |   AC: " + std::to_string(calculateAC(c))
    + "   |   Init: " + (c.initiativeBonus >= 0 ? "+" : "") + std::to_string(c.initiativeBonus),
    "Armor:      " + getArmorName(c.armor) + (c.hasShield ? " + Shield" : "")
    };
    out << "\n============================================================\n";
    for (size_t i = 0; i < 5; ++i) {
        out << art[i] << "   " << headerLines[i] << "\n";
    }
    out << "============================================================\n\n";
    out << "ABILITY SCORES\n";
    out << "------------------------------------------------------------\n";
    static const std::array<const char*, 6> labels = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };
    for (int i = 0; i < 6; ++i) {
        int score = c.scores[i];
        int mod = getModifier(score);
        std::string cell = std::string(labels[i]) + " " + std::to_string(score)
            + " (" + (mod >= 0 ? "+" : "") + std::to_string(mod) + ")";
        out << std::left << std::setw(14) << cell;
        if (i == 2 || i == 5) {
            out << "\n";
        }
    }
    int profBonus = CombatSystem::getProficiencyBonus(c.level);
    int speed = (c.race == CharacterRace::Goliath) ? 35 : 30;
    if (c.charClass == CharacterClass::Barbarian && c.level >= 5 &&
        c.armor != ArmorType::RingMail && c.armor != ArmorType::ChainMail &&
        c.armor != ArmorType::Splint && c.armor != ArmorType::Plate) {
        speed += 10;
    }
    if (c.charClass == CharacterClass::Monk && c.armor == ArmorType::Unarmored && !c.hasShield) {
        if (c.level >= 18) speed += 30;
        else if (c.level >= 14) speed += 25;
        else if (c.level >= 10) speed += 20;
        else if (c.level >= 6)  speed += 15;
        else if (c.level >= 2)  speed += 10;
    }
    if (c.charClass == CharacterClass::Ranger && c.level >= 6 &&
        c.armor != ArmorType::RingMail && c.armor != ArmorType::ChainMail &&
        c.armor != ArmorType::Splint && c.armor != ArmorType::Plate) {
        speed += 10;
    }
    out << "\nSpeed: " << speed << " ft   |   Proficiency Bonus: +" << profBonus << "\n\n";
    out << "SAVING THROWS (* = Proficient)\n";
    out << "------------------------------------------------------------\n";
    for (int i = 0; i < 6; ++i) {
        int saveMod = getModifier(c.scores[i]) + (c.savingThrowProfs[i] ? profBonus : 0);
        std::string cell = std::string(labels[i]) + (c.savingThrowProfs[i] ? "* " : "  ")
            + (saveMod >= 0 ? "+" : "") + std::to_string(saveMod);
        out << std::left << std::setw(14) << cell;
        if (i == 2 || i == 5) {
            out << "\n";
        }
    }
    out << "\n";
    bool hasSlots = false;
    for (int count : c.spellSlots) {
        if (count > 0) {
            hasSlots = true;
            break;
        }
    }
    if (hasSlots) {
        out << (c.charClass == CharacterClass::Warlock ? "PACT MAGIC SLOTS\n" : "SPELL SLOTS\n");
        out << "------------------------------------------------------------\n";
        for (int i = 0; i < 9; ++i) {
            if (c.spellSlots[i] > 0) {
                out << "  L" << (i + 1) << ": " << c.spellSlots[i];
            }
        }
        out << "\n\n";
    }
    out << "SKILLS\n";
    out << "------------------------------------------------------------\n";
    for (size_t i = 0; i < c.skillProfs.size(); ++i) {
        if (i > 0) out << ", ";
        out << c.skillProfs[i];
    }
    out << "\n\n";
    out << "ORIGIN FEATS\n";
    out << "------------------------------------------------------------\n";
    int strMod = getModifier(c.scores[STR]);
    std::mt19937 featRng(static_cast<unsigned int>(
        std::hash<std::string>{}(c.name) ^ (static_cast<size_t>(c.level) * 2654435761u)
        ));
    static const std::vector<std::string> artisanTools = {
    "Alchemist's Supplies", "Brewer's Supplies", "Calligrapher's Supplies",
    "Carpenter's Tools", "Cartographer's Tools", "Cobbler's Tools",
    "Cook's Utensils", "Glassblower's Tools", "Jeweler's Tools",
    "Leatherworker's Tools", "Mason's Tools", "Painter's Supplies",
    "Potter's Tools", "Smith's Tools", "Tinker's Tools",
    "Weaver's Tools", "Woodcarver's Tools"
    };
    static const std::vector<std::string> musicalInstruments = {
    "Bagpipes", "Drum", "Dulcimer", "Flute", "Horn",
    "Lute", "Lyre", "Pan Flute", "Shawm", "Viol"
    };
    for (OriginFeat feat : c.originFeats) {
        out << "  - " << getOriginFeatName(feat) << "\n";
        if (feat == OriginFeat::Lucky) {
            out << "      Luck Points: " << profBonus << " / Long Rest\n";
        }
        else if (feat == OriginFeat::TavernBrawler) {
            int hitBonus = strMod + profBonus;
            out << "      Unarmed Strike: "
                << (hitBonus >= 0 ? "+" : "") << hitBonus << " to hit | 1d4"
                << (strMod >= 0 ? "+" : "") << strMod
                << " Bludgeoning (reroll 1s, Push 5 ft 1/turn)\n";
        }
        else if (feat == OriginFeat::Crafter) {
            auto pickedTools = pickRandomItems(artisanTools, 3, featRng);
            out << "      Artisan's Tools: "
                << pickedTools[0] << ", " << pickedTools[1] << ", " << pickedTools[2]
                << " | 20% nonmagical gear discount\n";
        }
        else if (feat == OriginFeat::Healer) {
            out << "      Battle Medic: 1d4 + " << profBonus
                << " HP (uses Healer's Kit, reroll 1s)\n";
        }
        else if (feat == OriginFeat::Musician) {
            auto pickedInstruments = pickRandomItems(musicalInstruments, 3, featRng);
            out << "      Musical Instruments: "
                << pickedInstruments[0] << ", " << pickedInstruments[1] << ", " << pickedInstruments[2]
                << " | Inspire up to " << profBonus << " allies after Rest\n";
        }
    }
    out << "\n";
    out << "SPECIES TRAITS\n";
    out << "------------------------------------------------------------\n";
    for (const auto& trait : c.raceFeatures) {
        out << "  - " << trait << "\n";
    }
    out << "\n";
    out << "CLASS FEATURES\n";
    out << "------------------------------------------------------------\n";
    for (const auto& feature : c.features) {
        out << "  - " << feature << "\n";
    }
    out << "\n";
    if (!c.preparedSpells.empty()) {
        out << "PREPARED SPELLS\n";
        out << "------------------------------------------------------------\n";
        for (const auto& sp : c.preparedSpells) {
            out << "  - [L" << sp.level << "] " << sp.name << "\n";
        }
        out << "\n";
    }
}

// Prints the character sheet to console window
void printSheet(const Character& c) {
    writeSheet(std::cout, c);
}
// Exports the character sheet to a "_Sheet.txt" file 
void saveSheetToFile(const Character& c) {
    std::string filename = (c.name.empty() ? "character" : c.name) + "_sheet.txt";
    std::ofstream file(filename);
    if (file.is_open()) {
        writeSheet(file, c);
        std::cout << "Saved character sheet to " << filename << "\n";
    }
}

#include "Class.h"
#include <algorithm>
#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
#include <numeric>

int roll4d6DropLowest(std::mt19937& rng) {
    std::uniform_int_distribution<int> d6(1, 6);
    std::array<int, 4> rolls = { d6(rng), d6(rng), d6(rng), d6(rng) };
    std::sort(rolls.begin(), rolls.end());
    return std::accumulate(rolls.begin() + 1, rolls.end(), 0);
}

int getModifier(int score) {
    return (int)std::floor((score - 10) / 2.0);
}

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

        if (std::cin >> choice && choice >= 1 && choice <= 12) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return (CharacterClass)choice;
        }

        std::cout << "Invalid selection. Please enter a number from 1 to 12.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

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
            return options.at(choice - 1);
        }

        std::cout << "Invalid selection. Please enter a number from 1 to 4.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}

ArmorType chooseArmor(bool& hasShield) {
    int choice = 0;
    ArmorType chosen = ArmorType::Unarmored;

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

    char shieldChoice = 'n';
    std::cout << "Equip a Shield (+2 AC)? (y/n): ";
    std::cin >> shieldChoice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    hasShield = (shieldChoice == 'y' || shieldChoice == 'Y');

    return chosen;
}

int calculateAC(const Character& c) {
    int dexMod = getModifier(c.scores.at(DEX));
    int conMod = getModifier(c.scores.at(CON));
    int wisMod = getModifier(c.scores.at(WIS));
    int chaMod = getModifier(c.scores.at(CHA));
    int ac = 10 + dexMod;

    switch (c.armor) {
    case ArmorType::Unarmored:
        if (c.charClass == CharacterClass::Barbarian) {
            ac = 10 + dexMod + conMod;
        }
        else if (c.charClass == CharacterClass::Monk && !c.hasShield) {
            ac = 10 + dexMod + wisMod;
        }
        else if (c.subclass == "Draconic Sorcery") {
            ac = 10 + dexMod + chaMod; // 2024 Draconic Resilience: 10 + DEX + CHA
        }
        else if (c.subclass == "College of Dance" && !c.hasShield) {
            ac = 10 + dexMod + chaMod; // 2024 Unarmored Defense: 10 + DEX + CHA
        }
        else {
            ac = 10 + dexMod;
        }
        break;
    case ArmorType::Leather:        ac = 11 + dexMod; break;
    case ArmorType::StuddedLeather: ac = 12 + dexMod; break;
    case ArmorType::Hide:           ac = 12 + std::min(2, dexMod); break;
    case ArmorType::ChainShirt:     ac = 13 + std::min(2, dexMod); break;
    case ArmorType::ScaleMail:      ac = 14 + std::min(2, dexMod); break;
    case ArmorType::Breastplate:    ac = 14 + std::min(2, dexMod); break;
    case ArmorType::HalfPlate:      ac = 15 + std::min(2, dexMod); break;
    case ArmorType::RingMail:       ac = 14; break;
    case ArmorType::ChainMail:      ac = 16; break;
    case ArmorType::Splint:         ac = 17; break;
    case ArmorType::Plate:          ac = 18; break;
    }

    if (c.hasShield) {
        ac += 2;
    }

    return ac;
}

void applyClassDetails(Character& c) {
    int conMod = getModifier(c.scores.at(CON));
    int hitDie = 10;

    switch (c.charClass) {
    case CharacterClass::Barbarian: hitDie = 12; c.inventory = { "Greataxe", "Handaxe (4)", "Explorer's Pack" }; break;
    case CharacterClass::Bard:      hitDie = 8;  c.inventory = { "Rapier", "Lute", "Entertainer's Pack" }; break;
    case CharacterClass::Cleric:    hitDie = 8;  c.inventory = { "Mace", "Holy Symbol", "Priest's Pack" }; break;
    case CharacterClass::Druid:     hitDie = 8;  c.inventory = { "Scimitar", "Druidic Focus", "Explorer's Pack" }; break;
    case CharacterClass::Fighter:   hitDie = 10; c.inventory = { "Longsword", "Longbow", "Dungeoneer's Pack" }; break;
    case CharacterClass::Monk:      hitDie = 8;  c.inventory = { "Shortsword", "Dart (10)", "Explorer's Pack" }; break;
    case CharacterClass::Paladin:   hitDie = 10; c.inventory = { "Longsword", "Javelin (5)", "Holy Symbol", "Priest's Pack" }; break;
    case CharacterClass::Ranger:    hitDie = 10; c.inventory = { "Shortsword (2)", "Longbow", "Explorer's Pack" }; break;
    case CharacterClass::Rogue:     hitDie = 8;  c.inventory = { "Rapier", "Shortbow", "Thieves' Tools" }; break;
    case CharacterClass::Sorcerer:  hitDie = 6;  c.inventory = { "Light Crossbow", "Arcane Focus", "Dagger (2)", "Dungeoneer's Pack" }; break;
    case CharacterClass::Warlock:   hitDie = 8;  c.inventory = { "Sickle", "Arcane Focus", "Dagger (2)", "Scholar's Pack" }; break;
    case CharacterClass::Wizard:    hitDie = 6;  c.inventory = { "Quarterstaff", "Spellbook", "Component Pouch", "Scholar's Pack" }; break;
    }
    if (c.armor != ArmorType::Unarmored) {
        c.inventory.insert(c.inventory.begin(), getArmorName(c.armor));
    }
    if (c.hasShield) {
        c.inventory.insert(c.inventory.begin(), "Shield (+2 AC)");
    }
    c.hp = std::max(1, hitDie + conMod);
    c.armorClass = calculateAC(c);
}
Character createCharacter(const std::string& name, CharacterRace chosenRace, CharacterClass chosenClass,
    const std::string& chosenSubclass, ArmorType chosenArmor, bool hasShield, std::mt19937& rng) {
    Character c;
    c.name = name.empty() ? "Adventurer" : name;
    c.race = chosenRace;
    c.charClass = chosenClass;
    c.subclass = chosenSubclass;
    c.armor = chosenArmor;
    c.hasShield = hasShield;
    for (int i = 0; i < ABILITY_COUNT; ++i) {
        c.scores.at(i) = roll4d6DropLowest(rng);
    }
    applyRaceBonuses(c.race, c.scores);
    applyClassDetails(c);
    return c;
}
void writeSheet(std::ostream& out, const Character& c) {
    const std::array<std::string, 6> labels = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };
    out << "====================================================\n";
    out << "                D&D 2024 CHARACTER SHEET            \n";
    out << "====================================================\n";
    out << "Name:     " << c.name << "\n";
    out << "Species:  " << getRaceName(c.race) << "\n";
    out << "Class:    " << getClassName(c.charClass) << " (" << c.subclass << ")\n";
    out << "Armor:    " << getArmorName(c.armor) << (c.hasShield ? " + Shield" : "") << "\n";
    out << "HP:       " << c.hp << "   |   Armor Class (AC): " << c.armorClass << "\n";
    out << "----------------------------------------------------\n";
    out << "ABILITY SCORES:\n";
    for (int i = 0; i < ABILITY_COUNT; ++i) {
        int mod = getModifier(c.scores.at(i));
        out << "  " << labels.at(i) << ": " << c.scores.at(i)
            << " (" << (mod >= 0 ? "+" : "") << mod << ")\n";
    }
    out << "----------------------------------------------------\n";
    out << "EQUIPMENT & INVENTORY:\n";
    int invSize = (int)c.inventory.size();
    for (int i = 0; i < invSize; ++i) {
        out << "  - " << c.inventory.at(i) << "\n";
    }
    out << "====================================================\n";
}
void printSheet(const Character& c) {
    std::cout << "\n";
    writeSheet(std::cout, c);
}
void saveSheetToFile(const Character& c) {
    std::string safeName = c.name;
    for (int i = 0; i < (int)safeName.size(); ++i) {
        if (safeName.at(i) == ' ') {
            safeName.at(i) = '_';
        }
    }
    std::string filename = safeName + "_Sheet.txt";
    std::ofstream outFile(filename);
    if (outFile.is_open()) {
        writeSheet(outFile, c);
        outFile.close();
        std::cout << "\nSaved printable character sheet to: " << filename << "\n";
    }
    else {
        std::cout << "\nError: Could not create file " << filename << "\n";
    }
}
#include "Class.h"
#include "Race.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

std::array<std::string, 5> getClassAsciiArt(CharacterClass cClass) {
    switch (cClass) {
    case CharacterClass::Barbarian:
        return { R"(   /\_/\     )", R"(  ( > < ) _  )", R"(   /|_|\=(_)=)", R"(  / | | \ |  )", R"( [BARBARIAN] )" };
    case CharacterClass::Bard:
        return { R"(     _       )", R"(    / \      )", R"(   |o o| /)  )", R"(    \_/==((  )", R"(   [ BARD ]  )" };
    case CharacterClass::Cleric:
        return { R"(      |      )", R"(    --+--    )", R"(      |      )", R"(   |_____|   )", R"(  [ CLERIC ] )" };
    case CharacterClass::Druid:
        return { R"(     .-.     )", R"(    (   )    )", R"(   '-.-'-'   )", R"(     \|/     )", R"(   [ DRUID ] )" };
    case CharacterClass::Fighter:
        return { R"(      ^      )", R"(     /|\     )", R"(     | |     )", R"(    ==+==    )", R"(  [ FIGHTER] )" };
    case CharacterClass::Monk:
        return { R"(     (_)     )", R"(    --|--    )", R"(     / \     )", R"(    _/ \_    )", R"(   [ MONK ]  )" };
    case CharacterClass::Paladin:
        return { R"(    _____    )", R"(   |  |  |   )", R"(   |--+--|   )", R"(    \_|_/    )", R"(  [ PALADIN] )" };
    case CharacterClass::Ranger:
        return { R"(     (\      )", R"(      \\     )", R"(   ===>>-->  )", R"(      //     )", R"(  [ RANGER ] )" };
    case CharacterClass::Rogue:
        return { R"(     /\      )", R"(    /  \     )", R"(    |  |     )", R"(   ==++==    )", R"(   [ ROGUE ] )" };
    case CharacterClass::Sorcerer:
        return { R"(    *  *     )", R"(   ( /\ )    )", R"(    \  /     )", R"(     ||      )", R"(  [SORCERER] )" };
    case CharacterClass::Warlock:
        return { R"(     .-.     )", R"(    ( o )    )", R"(     '-'     )", R"(   * /|\ *   )", R"(  [ WARLOCK] )" };
    case CharacterClass::Wizard:
        return { R"(      /\     )", R"(     /  \    )", R"(   _/____\_  )", R"(    (o  o)   )", R"(  [ WIZARD ] )" };
    default:
        return { R"(             )", R"(    [ ? ]    )", R"(             )", R"(             )", R"( [ADVENTURER])" };
    }
}

void writeSheet(std::ostream& out, const Character& c) {
    int totalLvl = c.level + (c.isMulticlass ? c.secondLevel : 0);
    int profBonus = CombatSystem::getProficiencyBonus(totalLvl);
    const std::string border = "+==============================================================================+\n";
    const std::string div = "+------------------------------------------------------------------------------+\n";

    auto fmtMod = [](int m) -> std::string {
        return (m >= 0 ? "+" : "") + std::to_string(m);
        };

    auto printBoxLine = [&](const std::string& text, const std::string& wrapIndent = "     ") {
        const size_t maxWidth = 76;
        if (text.size() <= maxWidth) {
            out << "| " << std::left << std::setw(maxWidth) << text << " |\n";
            return;
        }

        size_t pos = 0;
        bool firstLine = true;
        while (pos < text.size()) {
            std::string prefix = firstLine ? "" : wrapIndent;
            size_t avail = (maxWidth > prefix.size()) ? (maxWidth - prefix.size()) : maxWidth;

            if (pos + avail >= text.size()) {
                out << "| " << std::left << std::setw(maxWidth) << (prefix + text.substr(pos)) << " |\n";
                break;
            }

            size_t breakPos = text.rfind(' ', pos + avail);
            if (breakPos == std::string::npos || breakPos <= pos) {
                breakPos = pos + avail;
            }

            std::string chunk = prefix + text.substr(pos, breakPos - pos);
            out << "| " << std::left << std::setw(maxWidth) << chunk << " |\n";

            pos = breakPos;
            while (pos < text.size() && text[pos] == ' ') {
                ++pos;
            }
            firstLine = false;
        }
        };

    out << "\n" << border;
    printBoxLine("                     D&D 5e (2024) OFFICIAL CHARACTER SHEET");
    out << div;

    std::string classLine = "Class:      " + getClassName(c.charClass) + " " + std::to_string(c.level) + " (" + c.subclass + ")";
    if (c.isMulticlass) {
        classLine += " / " + getClassName(c.secondClass) + " " + std::to_string(c.secondLevel) +
            (c.secondLevel >= 3 ? " (" + c.secondSubclass + ")" : "");
    }

    std::array<std::string, 5> art = getClassAsciiArt(c.charClass);
    std::array<std::string, 5> info = {
        "Name:       " + c.name + "  (Total Level " + std::to_string(totalLvl) + " | PB " + fmtMod(profBonus) + ")",
        classLine,
        "Species:    " + getRaceName(c.race) + "  |  Background: " + getBackgroundName(c.background),
        "Defense:    " + getArmorName(c.armor) + (c.hasShield ? " + Shield" : ""),
        "Vitals:     HP: " + std::to_string(c.hp) + "  |  AC: " + std::to_string(c.armorClass) +
            "  |  Init: " + fmtMod(c.initiativeBonus) +
            (c.saveBonus > 0 ? "  |  Save Bonus: +" + std::to_string(c.saveBonus) : "")
    };

    for (size_t i = 0; i < art.size(); ++i) {
        printBoxLine(art[i] + " | " + info[i]);
    }

    out << div;
    printBoxLine("ABILITY SCORES                       | SAVING THROWS (* = Proficient)");
    out << div;

    const std::array<std::string, 6> statNames = { "STR", "DEX", "CON", "INT", "WIS", "CHA" };
    const std::array<std::string, 6> fullNames = { "Strength", "Dexterity", "Constitution", "Intelligence", "Wisdom", "Charisma" };

    for (int i = 0; i < ABILITY_COUNT; ++i) {
        int mod = getModifier(c.scores[i]);
        int saveMod = mod + (c.savingThrowProfs[i] ? profBonus : 0) + c.saveBonus;

        std::ostringstream leftCol;
        leftCol << std::left << std::setw(14) << fullNames[i]
            << std::setw(4) << c.scores[i]
            << "(" << fmtMod(mod) << ")";

        std::ostringstream rightCol;
        rightCol << (c.savingThrowProfs[i] ? " * " : "   ")
            << std::left << std::setw(14) << fullNames[i]
            << fmtMod(saveMod);

        std::ostringstream row;
        row << std::left << std::setw(36) << leftCol.str() << " | " << rightCol.str();
        printBoxLine(row.str());
    }

    if (!c.skillProfs.empty()) {
        auto getSkillAbility = [](const std::string& sk) -> int {
            if (sk == "Athletics") return STR;
            if (sk == "Acrobatics" || sk == "Sleight of Hand" || sk == "Stealth") return DEX;
            if (sk == "Arcana" || sk == "History" || sk == "Investigation" || sk == "Nature" || sk == "Religion") return INT;
            if (sk == "Animal Handling" || sk == "Insight" || sk == "Medicine" || sk == "Perception" || sk == "Survival") return WIS;
            return CHA;
            };

        out << div;
        printBoxLine("SKILL PROFICIENCIES (* = Expertise)");
        out << div;

        for (size_t i = 0; i < c.skillProfs.size(); i += 2) {
            auto formatSkill = [&](const std::string& sk) -> std::string {
                int statIdx = getSkillAbility(sk);
                bool hasExp = (std::find(c.skillExpertise.begin(), c.skillExpertise.end(), sk) != c.skillExpertise.end());
                int totalMod = getModifier(c.scores[statIdx]) + profBonus * (hasExp ? 2 : 1);

                std::ostringstream s;
                s << (hasExp ? "*" : " ") << std::left << std::setw(18) << sk
                    << "(" << statNames[statIdx] << ") " << fmtMod(totalMod);
                return s.str();
                };

            std::ostringstream row;
            row << std::left << std::setw(37) << formatSkill(c.skillProfs[i]);
            if (i + 1 < c.skillProfs.size()) {
                row << " | " << formatSkill(c.skillProfs[i + 1]);
            }
            printBoxLine(row.str());
        }
    }

    bool hasSlots = false;
    for (int s : c.spellSlots) {
        if (s > 0) { hasSlots = true; break; }
    }
    if (hasSlots) {
        out << div;
        std::ostringstream slotLine;
        slotLine << "SPELL SLOTS:  ";
        for (int i = 0; i < 9; ++i) {
            if (c.spellSlots[i] > 0) {
                slotLine << "L" << (i + 1) << "[" << c.spellSlots[i] << "]  ";
            }
        }
        printBoxLine(slotLine.str());
    }

    if (!c.originFeats.empty() || !c.raceFeatures.empty()) {
        out << div;
        printBoxLine("SPECIES TRAITS & ORIGIN FEATS");
        out << div;
        for (OriginFeat feat : c.originFeats) {
            printBoxLine(" * [Origin Feat] " + getOriginFeatName(feat));
        }
        for (const auto& trait : c.raceFeatures) {
            printBoxLine(" * [Species]     " + trait);
        }
    }

    if (!c.features.empty()) {
        out << div;
        printBoxLine("CLASS FEATURES, FEATS & INVOCATIONS");
        out << div;
        for (const auto& feat : c.features) {
            printBoxLine(" * " + feat);
        }
    }

    if (!c.inventory.empty()) {
        out << div;
        printBoxLine("INVENTORY & EQUIPMENT");
        out << div;
        for (const auto& item : c.inventory) {
            printBoxLine(" * " + item);
        }
    }

    out << div;
    printBoxLine("COMBAT ACTIONS & SPELLS          | HIT / SAVE     | DAMAGE / EFFECT");
    out << div;
    for (const auto& act : c.actions) {
        std::ostringstream row;
        row << std::left << std::setw(32) << act.name.substr(0, 31)
            << " | " << std::left << std::setw(14) << act.hitOrSaveText.substr(0, 14)
            << " | " << act.damageText;
        printBoxLine(row.str());
        if (!act.notes.empty()) {
            printBoxLine("    -> " + act.notes);
        }
    }
    out << border;
}

void printSheet(const Character& c) {
    writeSheet(std::cout, c);
}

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

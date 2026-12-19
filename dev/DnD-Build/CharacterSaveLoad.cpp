#include "Class.h"
#include "ItemDatabase.h"
#include "SpellDatabase.h"
#include <algorithm>
#include <fstream>
#include <sstream>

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
        if (f.rfind("Feat (", 0) == 0 || f.rfind("Custom Feat:", 0) == 0 || f.rfind("Invocation: ", 0) == 0) {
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

    applySpellSlots(c);
    applyClassFeatures(c);

    for (const auto& ef : savedExtraFeats) {
        c.features.push_back(ef);
    }
    std::sort(c.features.begin(), c.features.end());

    if (!savedSpells.empty()) {
        c.preparedSpells = savedSpells;
    }
    SpellDatabase::applySubclassSpells(c);
    ItemDatabase::applyMagicItemEffects(c);
    c.armorClass = calculateAC(c);

    c.actions = CombatSystem::buildActionList(
        c.level + (c.isMulticlass ? c.secondLevel : 0),
        c.scores, c.spellcastingAbility,
        c.equippedWeapons, c.proficientWeapons, c.masteredWeapons, c.preparedSpells
    );
    return true;
}
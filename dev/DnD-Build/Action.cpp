#include "Action.h"
#include <algorithm>
#include <cmath>

int CombatSystem::getModifier(int score) {
    return static_cast<int>(std::floor((score - 10) / 2.0));
}

int CombatSystem::getProficiencyBonus(int level) {
    return 2 + ((level - 1) / 4);
}

std::string CombatSystem::masteryToString(WeaponMastery m) {
    switch (m) {
    case WeaponMastery::Cleave: return "Cleave (Hit 2nd adjacent target, no mod to dmg)";
    case WeaponMastery::Graze:  return "Graze (Deal ability mod dmg on miss)";
    case WeaponMastery::Nick:   return "Nick (Light extra attack moves to main Action)";
    case WeaponMastery::Push:   return "Push (Push Large or smaller target 10 ft)";
    case WeaponMastery::Sap:    return "Sap (Target has Disadvantage on next attack)";
    case WeaponMastery::Slow:   return "Slow (Reduce target speed by 10 ft)";
    case WeaponMastery::Topple: return "Topple (CON save or fall Prone)";
    case WeaponMastery::Vex:    return "Vex (Gain Advantage on next attack vs target)";
    default:                    return "";
    }
}

std::string CombatSystem::scaleCantripDice(const std::string& dice, int charLevel) {
    if (dice.empty() || charLevel < 5) return dice;

    size_t dPos = dice.find('d');
    if (dPos == std::string::npos || dPos == 0) return dice;

    int multiplier = (charLevel >= 17) ? 4 : (charLevel >= 11) ? 3 : 2;
    int baseCount = std::stoi(dice.substr(0, dPos));

    return std::to_string(baseCount * multiplier) + dice.substr(dPos);
}

std::vector<CombatAction> CombatSystem::buildActionList(
    int charLevel,
    const std::array<int, 6>& abilityScores,
    SpellAbility spellcastingAbility,
    const std::vector<Weapon>& equippedWeapons,
    const std::vector<std::string>& proficientWeapons,
    const std::vector<std::string>& masteredWeapons,
    const std::vector<Spell>& preparedSpells)
{
    std::vector<CombatAction> actions;
    int profBonus = getProficiencyBonus(charLevel);
    int strMod = getModifier(abilityScores[0]);
    int dexMod = getModifier(abilityScores[1]);

    // 1. Process Equipped Weapons
    for (const auto& w : equippedWeapons) {
        int statMod = w.isRanged ? dexMod : strMod;
        if (w.isFinesse) {
            statMod = std::max(strMod, dexMod);
        }

        bool isProf = std::find(proficientWeapons.begin(), proficientWeapons.end(), w.name) != proficientWeapons.end();
        int toHit = statMod + (isProf ? profBonus : 0);

        std::string notes = "";
        bool hasMastery = std::find(masteredWeapons.begin(), masteredWeapons.end(), w.name) != masteredWeapons.end();
        if (hasMastery && w.mastery != WeaponMastery::None) {
            notes = "Mastery: " + masteryToString(w.mastery);
        }

        std::string sign = (toHit >= 0) ? "+" : "";
        std::string dmgSign = (statMod >= 0) ? " + " : " - ";

        actions.push_back({
            w.name,
            ActionEconomy::Action,
            sign + std::to_string(toHit) + " to hit",
            w.damageDice + dmgSign + std::to_string(std::abs(statMod)) + " " + w.damageType,
            notes
            });
    }

    // 2. Process Prepared Spells & Cantrips
    if (spellcastingAbility != SpellAbility::NONE) {
        int spellMod = getModifier(abilityScores[static_cast<int>(spellcastingAbility)]);
        int spellAttack = profBonus + spellMod;
        int spellSaveDC = 8 + profBonus + spellMod;

        for (const auto& s : preparedSpells) {
            std::string hitOrSave;
            if (s.isAttackRoll) {
                hitOrSave = "+" + std::to_string(spellAttack) + " Spell Attack";
            }
            else if (s.saveAbility != SpellAbility::NONE) {
                hitOrSave = "DC " + std::to_string(spellSaveDC) + " Save";
            }
            else {
                hitOrSave = "Auto / Utility";
            }

            std::string cost = (s.level == 0) ? "Cantrip (At Will)" : "Level " + std::to_string(s.level) + " Slot";
            if (s.concentration) cost += " [Concentration]";

            std::string damageDisplay = "Effect";
            if (!s.damageDice.empty()) {
                if (s.level == 0 && s.name == "Eldritch Blast" && charLevel >= 5) {
                    int beams = (charLevel >= 17) ? 4 : (charLevel >= 11) ? 3 : 2;
                    damageDisplay = s.damageDice + " " + s.damageType + " (x" + std::to_string(beams) + " beams)";
                }
                else {
                    std::string finalDice = (s.level == 0)
                        ? scaleCantripDice(s.damageDice, charLevel)
                        : s.damageDice;
                    damageDisplay = finalDice + " " + s.damageType;
                }
            }

            actions.push_back({
                s.name,
                s.economy,
                hitOrSave,
                damageDisplay,
                cost
                });
        }
    }

    return actions;
}

bool CombatSystem::castSpell(int spellLevel, std::array<int, 9>& currentSlots) {
    if (spellLevel == 0) return true; // Cantrips don't consume slots
    if (spellLevel < 1 || spellLevel > 9) return false;

    int idx = spellLevel - 1;
    if (currentSlots[idx] > 0) {
        currentSlots[idx]--;
        return true;
    }
    return false; // Out of slots for this level
}
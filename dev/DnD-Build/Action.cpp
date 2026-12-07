#include "Action.h"
#include <algorithm>
#include <cmath>

// Calculates the standard D&D ability modifier from an ability score (rounding down toward negative infinity)
int CombatSystem::getModifier(int score) {
    return static_cast<int>(std::floor((score - 10) / 2.0));
}

// Calculates Proficiency Bonus based on character level (+2 at L1-4, scaling by +1 every 4 levels up to +6)
int CombatSystem::getProficiencyBonus(int level) {
    return 2 + ((level - 1) / 4);
}

// Converts a 2024 WeaponMastery enum value into its name and brief rules summary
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

// Scales cantrip damage dice count at character levels 5 (2x), 11 (3x), and 17 (4x)
std::string CombatSystem::scaleCantripDice(const std::string& dice, int charLevel) {
    // Return unchanged if there are no damage dice or the character is below Level 5
    if (dice.empty() || charLevel < 5) return dice;

    // Locate the 'd' separator (e.g., in "1d10") to isolate the starting number of dice
    size_t dPos = dice.find('d');
    if (dPos == std::string::npos || dPos == 0) return dice;

    // Determine tier multiplier and multiply the base die count
    int multiplier = (charLevel >= 17) ? 4 : (charLevel >= 11) ? 3 : 2;
    int baseCount = std::stoi(dice.substr(0, dPos));

    return std::to_string(baseCount * multiplier) + dice.substr(dPos);
}

// Builds a unified list of formatted combat actions from equipped weapons and prepared spells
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
    int strMod = getModifier(abilityScores[0]); // Index 0 = STR
    int dexMod = getModifier(abilityScores[1]); // Index 1 = DEX

    // 1. Process Equipped Weapons
    for (const auto& w : equippedWeapons) {
        // Choose DEX for ranged weapons, STR for melee, or the higher of the two for Finesse weapons
        int statMod = w.isRanged ? dexMod : strMod;
        if (w.isFinesse) {
            statMod = std::max(strMod, dexMod);
        }

        // Add Proficiency Bonus to the attack roll if proficient with this weapon
        bool isProf = std::find(proficientWeapons.begin(), proficientWeapons.end(), w.name) != proficientWeapons.end();
        int toHit = statMod + (isProf ? profBonus : 0);

        // Attach Weapon Mastery description if the character has mastered this weapon
        std::string notes = "";
        bool hasMastery = std::find(masteredWeapons.begin(), masteredWeapons.end(), w.name) != masteredWeapons.end();
        if (hasMastery && w.mastery != WeaponMastery::None) {
            notes = "Mastery: " + masteryToString(w.mastery);
        }

        // Format signed attack and damage modifiers cleanly (avoiding "+ -1")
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
        // Compute Spell Attack bonus and Spell Save DC from the governing spellcasting ability
        int spellMod = getModifier(abilityScores[static_cast<int>(spellcastingAbility)]);
        int spellAttack = profBonus + spellMod;
        int spellSaveDC = 8 + profBonus + spellMod;

        for (const auto& s : preparedSpells) {
            // Determine whether the spell uses a Spell Attack roll, Saving Throw DC, or automatic effect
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

            // Format spell slot cost and Concentration tag for the notes field
            std::string cost = (s.level == 0) ? "Cantrip (At Will)" : "Level " + std::to_string(s.level) + " Slot";
            if (s.concentration) cost += " [Concentration]";

            // Format damage output (handling Eldritch Blast's separate beams vs standard cantrip die scaling)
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

// Validates and consumes 1 spell slot of `spellLevel` (returns false if no slots remain)
bool CombatSystem::castSpell(int spellLevel, std::array<int, 9>& currentSlots) {
    if (spellLevel == 0) return true; // Cantrips are cast at will and never consume slots
    if (spellLevel < 1 || spellLevel > 9) return false; // Reject invalid spell levels

    // Convert 1-based spell level (1-9) to 0-based array index (0-8) and decrement if available
    int idx = spellLevel - 1;
    if (currentSlots[idx] > 0) {
        currentSlots[idx]--;
        return true;
    }
    return false; // Out of slots for this level
}
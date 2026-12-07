#pragma once
#include <string>
#include <vector>
#include <array>

enum class SpellAbility { STR = 0, DEX = 1, CON = 2, INT = 3, WIS = 4, CHA = 5, NONE = 6 };
enum class ActionEconomy { Action, BonusAction, Reaction };

enum class WeaponMastery {
    None, Cleave, Graze, Nick, Push, Sap, Slow, Topple, Vex
};

struct Weapon {
    std::string name;
    bool isMartial = false;
    bool isRanged = false;
    bool isFinesse = false;
    bool isLight = false;
    std::string damageDice; // e.g., "1d8"
    std::string damageType; // e.g., "Slashing"
    WeaponMastery mastery = WeaponMastery::None;
};

struct Spell {
    std::string name;
    int level = 0; // 0 = Cantrip
    ActionEconomy economy = ActionEconomy::Action;
    bool isAttackRoll = false;
    SpellAbility saveAbility = SpellAbility::NONE; // Keep ONLY this one!
    std::string damageDice; // e.g., "1d10"
    std::string damageType;
    bool concentration = false;
};

struct CombatAction {
    std::string name;
    ActionEconomy economy;
    std::string hitOrSaveText; // e.g., "+5 to hit" or "DC 13 DEX Save"
    std::string damageText;    // e.g., "1d8 + 3 Slashing"
    std::string notes;         // Mastery effect or spell slot cost
};

class CombatSystem {
public:
    static int getModifier(int score);
    static int getProficiencyBonus(int level);
    static std::string masteryToString(WeaponMastery m);
    static std::string scaleCantripDice(const std::string& dice, int charLevel);

    // Builds the ready-to-display/roll action list from current character stats
    static std::vector<CombatAction> buildActionList(
        int charLevel,
        const std::array<int, 6>& abilityScores, // STR, DEX, CON, INT, WIS, CHA
        SpellAbility spellcastingAbility,
        const std::vector<Weapon>& equippedWeapons,
        const std::vector<std::string>& proficientWeapons,
        const std::vector<std::string>& masteredWeapons,
        const std::vector<Spell>& preparedSpells
    );

    // Spends a spell slot (indices 0..8 correspond to spell levels 1..9)
    static bool castSpell(int spellLevel, std::array<int, 9>& currentSlots);
};
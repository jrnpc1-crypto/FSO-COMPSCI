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
    std::string damageDice; 
    std::string damageType; 
    WeaponMastery mastery = WeaponMastery::None;
};

struct Spell {
    std::string name;
    int level = 0; 
    ActionEconomy economy = ActionEconomy::Action;
    bool isAttackRoll = false;
    SpellAbility saveAbility = SpellAbility::NONE; 
    std::string damageDice; 
    std::string damageType;
    bool concentration = false;
};

struct CombatAction {
    std::string name;
    ActionEconomy economy;
    std::string hitOrSaveText; 
    std::string damageText;    
    std::string notes; 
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

    // Spends a spell slot
    static bool castSpell(int spellLevel, std::array<int, 9>& currentSlots);
};
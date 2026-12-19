#pragma once
#include <string>
#include <vector>
#include <array>

// Maps spellcasting and saving throw abilities directly to 0-based ability score array indices (0..5), plus NONE
enum class SpellAbility { STR = 0, DEX = 1, CON = 2, INT = 3, WIS = 4, CHA = 5, NONE = 6 };

// Represents the type of action required to use a weapon attack or spell in combat
enum class ActionEconomy { Action, BonusAction, Reaction };

// Represents the 2024 PHB Weapon Mastery properties available on weapons
enum class WeaponMastery {
    None, Cleave, Graze, Nick, Push, Sap, Slow, Topple, Vex
};

// Stores weapon attributes, damage profile, and associated Weapon Mastery property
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

// Stores spell metadata, casting timing, attack/save mechanics, and damage/concentration properties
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

// Standardized display model for any weapon attack or spell rendered on the character sheet
struct CombatAction {
    std::string name;
    ActionEconomy economy;
    std::string hitOrSaveText; 
    std::string damageText;    
    std::string notes; 
};

// Stateless utility class providing D&D 2024 combat math, action formatting, and spell slot management
class CombatSystem {
public:
    // Converts a raw ability score (e.g., 14) into its signed modifier (e.g., +2)
    static int getModifier(int score);

    // Returns the Proficiency Bonus (+2 to +6) corresponding to the given character level (1-20)
    static int getProficiencyBonus(int level);

    // Returns a human-readable name and rules summary for a given WeaponMastery enum value
    static std::string masteryToString(WeaponMastery m);

    // Scales a cantrip's base damage dice string at character levels 5, 11, and 17
    static std::string scaleCantripDice(const std::string& dice, int charLevel);

    // Generates a unified list of formatted CombatAction entries from equipped weapons and prepared spells
    static std::vector<CombatAction> buildActionList(
        int charLevel,
        const std::array<int, 6>& abilityScores, // Ordered as STR, DEX, CON, INT, WIS, CHA
        SpellAbility spellcastingAbility,
        const std::vector<Weapon>& equippedWeapons,
        const std::vector<std::string>& proficientWeapons,
        const std::vector<std::string>& masteredWeapons,
        const std::vector<Spell>& preparedSpells
    );

    // Spends a spell slot
    static bool castSpell(int spellLevel, std::array<int, 9>& currentSlots);
};
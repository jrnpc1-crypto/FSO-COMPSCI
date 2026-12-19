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

void applySpellSlots(Character& c) {
    c.spellSlots.fill(0);

    static const std::array<std::array<int, 9>, 20> fullCasterTable = { {
        { 2,0,0,0,0,0,0,0,0 },{ 3,0,0,0,0,0,0,0,0 },{ 4,2,0,0,0,0,0,0,0 },{ 4,3,0,0,0,0,0,0,0 },
        { 4,3,2,0,0,0,0,0,0 },{ 4,3,3,0,0,0,0,0,0 },{ 4,3,3,1,0,0,0,0,0 },{ 4,3,3,2,0,0,0,0,0 },
        { 4,3,3,3,1,0,0,0,0 },{ 4,3,3,3,2,0,0,0,0 },{ 4,3,3,3,2,1,0,0,0 },{ 4,3,3,3,2,1,0,0,0 },
        { 4,3,3,3,2,1,1,0,0 },{ 4,3,3,3,2,1,1,0,0 },{ 4,3,3,3,2,1,1,1,0 },{ 4,3,3,3,2,1,1,1,0 },
        { 4,3,3,3,2,1,1,1,1 },{ 4,3,3,3,3,1,1,1,1 },{ 4,3,3,3,3,2,1,1,1 },{ 4,3,3,3,3,2,2,1,1 }
    } };

    int effCasterLvl = getEffectiveCasterLevels(c.charClass, c.subclass, c.level);
    if (c.isMulticlass) {
        effCasterLvl += getEffectiveCasterLevels(c.secondClass, c.secondSubclass, c.secondLevel);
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

void appendFeaturesForClass(std::vector<std::string>& outFeatures, CharacterClass cls, const std::string& sub, int lvl, const std::string& prefix) {
    if (lvl <= 0) return;

    if (lvl >= 4)  outFeatures.push_back(prefix + "Level 4: Ability Score Improvement / General Feat");
    if (lvl >= 8)  outFeatures.push_back(prefix + "Level 8: Ability Score Improvement / General Feat");
    if (lvl >= 12) outFeatures.push_back(prefix + "Level 12: Ability Score Improvement / General Feat");
    if (lvl >= 16) outFeatures.push_back(prefix + "Level 16: Ability Score Improvement / General Feat");
    if (lvl >= 19) outFeatures.push_back(prefix + "Level 19: Epic Boon Feat");
    switch (cls) {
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
}
void applyClassFeatures(Character& c) {
    c.features.clear();
    std::string primaryPrefix = c.isMulticlass ? ("[" + getClassName(c.charClass) + "] ") : "";
    appendFeaturesForClass(c.features, c.charClass, c.subclass, c.level, primaryPrefix);
    if (c.isMulticlass && c.secondLevel > 0) {
        std::string secondaryPrefix = "[" + getClassName(c.secondClass) + "] ";
        appendFeaturesForClass(c.features, c.secondClass, c.secondSubclass, c.secondLevel, secondaryPrefix);
    }
    std::sort(c.features.begin(), c.features.end());
}
template <typename T>
std::vector<T> pickRandomItems(std::vector<T> pool, size_t count, std::mt19937& rng) {
    if (pool.empty() || count == 0) return {};
    std::shuffle(pool.begin(), pool.end(), rng);
    if (count < pool.size()) pool.resize(count);
    return pool;
}
void applyExpertise(Character& c) {
    c.skillExpertise.clear();
    size_t count = 0;
    if (c.charClass == CharacterClass::Rogue)      count = (c.level >= 6) ? 4 : 2;
    else if (c.charClass == CharacterClass::Bard)  count = (c.level >= 9) ? 4 : (c.level >= 2 ? 2 : 0);
    else if (c.charClass == CharacterClass::Ranger && c.level >= 9) count = 2;
    else if (c.charClass == CharacterClass::Wizard && c.level >= 2) count = 1;
    for (size_t i = 0; i < std::min(count, c.skillProfs.size()); ++i) {
        c.skillExpertise.push_back(c.skillProfs[i]);
    }
}
void applyProficiencies(Character& c, std::mt19937& rng) {
    c.savingThrowProfs.fill(false);
    c.skillProfs.clear();
    std::vector<std::string> classSkillPool;
    size_t skillCount = 2;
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
    case CharacterBackground::Acolyte:     bgSkills = { "Insight", "Religion" }; break;
    case CharacterBackground::Criminal:    bgSkills = { "Sleight of Hand", "Stealth" }; break;
    case CharacterBackground::Guard:       bgSkills = { "Athletics", "Perception" }; break;
    case CharacterBackground::Guide:       bgSkills = { "Stealth", "Survival" }; break;
    case CharacterBackground::Sage:        bgSkills = { "Arcana", "History" }; break;
    case CharacterBackground::Soldier:     bgSkills = { "Athletics", "Intimidation" }; break;
    case CharacterBackground::Artisan:     bgSkills = { "Investigation", "Persuasion" }; break;
    case CharacterBackground::Charlatan:   bgSkills = { "Deception", "Sleight of Hand" }; break;
    case CharacterBackground::Entertainer: bgSkills = { "Acrobatics", "Performance" }; break;
    case CharacterBackground::Farmer:      bgSkills = { "Animal Handling", "Nature" }; break;
    case CharacterBackground::Hermit:      bgSkills = { "Medicine", "Religion" }; break;
    case CharacterBackground::Merchant:    bgSkills = { "Animal Handling", "Persuasion" }; break;
    case CharacterBackground::Noble:       bgSkills = { "History", "Persuasion" }; break;
    case CharacterBackground::Sailor:      bgSkills = { "Acrobatics", "Perception" }; break;
    case CharacterBackground::Scribe:      bgSkills = { "Investigation", "Perception" }; break;
    case CharacterBackground::Wayfarer:    bgSkills = { "Insight", "Stealth" }; break;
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
    case CharacterBackground::Artisan:
        c.scores[STR] = std::min(20, c.scores[STR] + 2);
        c.scores[INT] = std::min(20, c.scores[INT] + 1);
        bgFeat = OriginFeat::Crafter;
        break;
    case CharacterBackground::Charlatan:
        c.scores[DEX] = std::min(20, c.scores[DEX] + 2);
        c.scores[CHA] = std::min(20, c.scores[CHA] + 1);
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
        c.scores[CON] = std::min(20, c.scores[CON] + 2);
        c.scores[CHA] = std::min(20, c.scores[CHA] + 1);
        bgFeat = OriginFeat::Lucky;
        break;
    case CharacterBackground::Noble:
        c.scores[CHA] = std::min(20, c.scores[CHA] + 2);
        c.scores[INT] = std::min(20, c.scores[INT] + 1);
        bgFeat = OriginFeat::Skilled;
        break;
    case CharacterBackground::Sailor:
        c.scores[DEX] = std::min(20, c.scores[DEX] + 2);
        c.scores[WIS] = std::min(20, c.scores[WIS] + 1);
        bgFeat = OriginFeat::TavernBrawler;
        break;
    case CharacterBackground::Scribe:
        c.scores[INT] = std::min(20, c.scores[INT] + 2);
        c.scores[DEX] = std::min(20, c.scores[DEX] + 1);
        bgFeat = OriginFeat::Skilled;
        break;
    case CharacterBackground::Wayfarer:
        c.scores[DEX] = std::min(20, c.scores[DEX] + 2);
        c.scores[WIS] = std::min(20, c.scores[WIS] + 1);
        bgFeat = OriginFeat::Lucky;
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
        { "Produce Flame", 0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d8",  "Fire",   false },
        { "Poison Spray",  0, ActionEconomy::Action,      true,  SpellAbility::NONE, "1d12", "Poison", false },
        { "Shillelagh",    0, ActionEconomy::BonusAction, false, SpellAbility::NONE, "1d8",  "Force",  false }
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
        { "Chromatic Orb",    1, ActionEconomy::Action,   true,  SpellAbility::NONE, "3d8",  "Elemental", false },
        { "Shield",           1, ActionEconomy::Reaction, false, SpellAbility::NONE, "",     "+5 AC",     false },
        { "Scorching Ray",    2, ActionEconomy::Action,   true,  SpellAbility::NONE, "6d6",  "Fire",      false },
        { "Fireball",         3, ActionEconomy::Action,   false, SpellAbility::DEX,  "8d6",  "Fire",      false },
        { "Banishment",       4, ActionEconomy::Action,   false, SpellAbility::CHA,  "",     "Control",   true },
        { "Cone of Cold",     5, ActionEconomy::Action,   false, SpellAbility::CON,  "8d8",  "Cold",      false },
        { "Chain Lightning",  6, ActionEconomy::Action,   false, SpellAbility::DEX,  "10d8", "Lightning", false },
        { "Crown of Stars",   7, ActionEconomy::Action,   true,  SpellAbility::NONE, "4d12", "Radiant",   false },
        { "Dominate Monster", 8, ActionEconomy::Action,   false, SpellAbility::WIS,  "",     "Control",   true },
        { "Meteor Swarm",     9, ActionEconomy::Action,   false, SpellAbility::DEX,  "40d6", "Fire",      false }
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
    std::vector<Spell> unlockedSpells;
    for (const auto& sp : leveledPool) {
        if (sp.level <= maxSlotLevel || (c.charClass == CharacterClass::Warlock && sp.level >= 6)) {
            unlockedSpells.push_back(sp);
        }
    }
    size_t cantripCount = cantripPool.empty() ? 0 : (c.level >= 10 ? 3 : 2);
    size_t spellCount = std::min(unlockedSpells.size(), static_cast<size_t>(2 + (c.level / 3)));
    auto pickedCantrips = pickRandomItems(cantripPool, cantripCount, rng);
    auto pickedSpells = pickRandomItems(unlockedSpells, spellCount, rng);
    std::sort(pickedSpells.begin(), pickedSpells.end(), [](const Spell& a, const Spell& b) {
        return a.level < b.level;
        });
    c.preparedSpells.insert(c.preparedSpells.end(), pickedCantrips.begin(), pickedCantrips.end());
    c.preparedSpells.insert(c.preparedSpells.end(), pickedSpells.begin(), pickedSpells.end());
}
int getClassAvgHpGain(CharacterClass cls) {
    switch (cls) {
    case CharacterClass::Barbarian: return 7;
    case CharacterClass::Fighter:
    case CharacterClass::Paladin:
    case CharacterClass::Ranger:    return 6;
    case CharacterClass::Sorcerer:
    case CharacterClass::Wizard:    return 4;
    default:                        return 5;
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
Character createQuickRandomCharacter(CharacterClass chosenClass, std::mt19937& rng) {
    const std::vector<std::string> randomNames = {
    "Aelar", "Bram", "Caelum", "Darian", "Elara", "Faelan",
    "Garrick", "Kaelen", "Lyra", "Maelis", "Nyx", "Orion",
    "Seraphina", "Thalia", "Thorin", "Valen", "Vesper", "Zephyr"
    };
    std::uniform_int_distribution<size_t> nameDist(0, randomNames.size() - 1);
    std::uniform_int_distribution<int> raceDist(1, 9);
    std::uniform_int_distribution<int> lvlDist(1, 20);
    std::uniform_int_distribution<int> coinFlip(0, 1);
    Character c;
    c.name = randomNames[nameDist(rng)];
    c.race = static_cast<CharacterRace>(raceDist(rng));
    c.charClass = chosenClass;
    c.level = lvlDist(rng);
    c.hasShield = (coinFlip(rng) == 1);
    switch (chosenClass) {
    case CharacterClass::Barbarian:
    case CharacterClass::Fighter:
    case CharacterClass::Paladin:   c.background = (coinFlip(rng) == 0) ? CharacterBackground::Soldier : CharacterBackground::Guard; break;
    case CharacterClass::Monk:
    case CharacterClass::Ranger:
    case CharacterClass::Rogue:     c.background = (coinFlip(rng) == 0) ? CharacterBackground::Criminal : CharacterBackground::Guide; break;
    case CharacterClass::Cleric:
    case CharacterClass::Druid:     c.background = (coinFlip(rng) == 0) ? CharacterBackground::Acolyte : CharacterBackground::Guide; break;
    case CharacterClass::Wizard:    c.background = CharacterBackground::Sage; break;
    case CharacterClass::Bard:
    case CharacterClass::Sorcerer:
    case CharacterClass::Warlock:   c.background = (coinFlip(rng) == 0) ? CharacterBackground::Acolyte : CharacterBackground::Criminal; break;
    }
    auto subclasses = getSubclassesForClass(chosenClass);
    std::uniform_int_distribution<size_t> subDist(0, subclasses.size() - 1);
    c.subclass = subclasses[subDist(rng)];
    if (chosenClass == CharacterClass::Barbarian || chosenClass == CharacterClass::Monk) {
        c.armor = ArmorType::Unarmored;
        c.hasShield = (chosenClass == CharacterClass::Barbarian && coinFlip(rng) == 1);
    }
    else if (chosenClass == CharacterClass::Sorcerer || chosenClass == CharacterClass::Wizard) {
        c.armor = ArmorType::Unarmored;
        c.hasShield = false;
    }
    else if (chosenClass == CharacterClass::Fighter || chosenClass == CharacterClass::Paladin) {
        c.armor = static_cast<ArmorType>(std::uniform_int_distribution<int>(9, 12)(rng));
    }
    else if (chosenClass == CharacterClass::Cleric || chosenClass == CharacterClass::Druid || chosenClass == CharacterClass::Ranger) {
        c.armor = static_cast<ArmorType>(std::uniform_int_distribution<int>(4, 8)(rng));
    }
    else {
        c.armor = static_cast<ArmorType>(std::uniform_int_distribution<int>(2, 3)(rng));
        c.hasShield = false;
    }
    std::array<int, ABILITY_COUNT> rolled{};
    for (int i = 0; i < ABILITY_COUNT; ++i) rolled[i] = roll4d6DropLowest(rng);
    std::sort(rolled.begin(), rolled.end(), std::greater<int>());
    std::array<int, ABILITY_COUNT> priority = { STR, DEX, CON, INT, WIS, CHA };
    switch (chosenClass) {
    case CharacterClass::Barbarian: priority = { STR, CON, DEX, WIS, CHA, INT }; break;
    case CharacterClass::Bard:      priority = { CHA, DEX, CON, WIS, INT, STR }; break;
    case CharacterClass::Cleric:    priority = { WIS, CON, STR, DEX, CHA, INT }; break;
    case CharacterClass::Druid:     priority = { WIS, CON, DEX, INT, CHA, STR }; break;
    case CharacterClass::Fighter:   priority = { STR, CON, DEX, WIS, CHA, INT }; break;
    case CharacterClass::Monk:      priority = { DEX, WIS, CON, STR, INT, CHA }; break;
    case CharacterClass::Paladin:   priority = { STR, CHA, CON, WIS, DEX, INT }; break;
    case CharacterClass::Ranger:    priority = { DEX, WIS, CON, INT, STR, CHA }; break;
    case CharacterClass::Rogue:     priority = { DEX, CON, INT, WIS, CHA, STR }; break;
    case CharacterClass::Sorcerer:  priority = { CHA, CON, DEX, WIS, INT, STR }; break;
    case CharacterClass::Warlock:   priority = { CHA, CON, DEX, WIS, INT, STR }; break;
    case CharacterClass::Wizard:    priority = { INT, CON, DEX, WIS, CHA, STR }; break;
    }
    for (int i = 0; i < ABILITY_COUNT; ++i) c.scores[priority[i]] = rolled[i];
    applyRaceBonuses(c.race, c.scores);
    applyBackgroundAndFeatsImpl(c, false);
    applyClassDetails(c, rng);
    ItemDatabase::applyStartingEquipment(c);
    SpellDatabase::applySubclassSpells(c);
    ItemDatabase::applyMagicItemEffects(c);
    c.armorClass = calculateAC(c);
    return c;
}
static void refreshCharacterProgression(Character& c, CharacterClass classToCheckWarlock) {
    std::vector<std::string> preservedExtras;
    for (const auto& f : c.features) {
        if (f.rfind("Feat (", 0) == 0 || f.rfind("Custom Feat:", 0) == 0 || f.rfind("Invocation: ", 0) == 0) {
            preservedExtras.push_back(f);
        }
    }
    applyRaceFeatures(c);
    applyClassFeatures(c);
    c.features.insert(c.features.end(), preservedExtras.begin(), preservedExtras.end());
    if (classToCheckWarlock == CharacterClass::Warlock) {
        SpellDatabase::openInvocationMenu(c);
    }
    std::sort(c.features.begin(), c.features.end());
    SpellDatabase::applySubclassSpells(c);
    ItemDatabase::applyMagicItemEffects(c);
    c.armorClass = calculateAC(c);
    c.actions = CombatSystem::buildActionList(
        c.level + (c.isMulticlass ? c.secondLevel : 0),
        c.scores, c.spellcastingAbility,
        c.equippedWeapons, c.proficientWeapons, c.masteredWeapons, c.preparedSpells
    );
}
void levelUp(Character& c, std::mt19937& rng) {
    int totalLevel = c.level + (c.isMulticlass ? c.secondLevel : 0);
    if (totalLevel >= 20) {
        std::cout << c.name << " is already at maximum total character level (20)!\n";
        return;
    }
    c.level++;
    int conMod = getModifier(c.scores.at(CON));
    int avgGain = getClassAvgHpGain(c.charClass);
    bool hasTough = (std::find(c.originFeats.begin(), c.originFeats.end(), OriginFeat::Tough) != c.originFeats.end());
    int hpGain = std::max(1, avgGain + conMod + (c.race == CharacterRace::Dwarf ? 1 : 0) + (hasTough ? 2 : 0));
    c.hp += hpGain;
    applySpellSlots(c);
    refreshClassSpells(c, rng);
    int profBonus = CombatSystem::getProficiencyBonus(c.level + (c.isMulticlass ? c.secondLevel : 0));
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
    if (c.charClass == CharacterClass::Monk && c.level >= 14) c.savingThrowProfs.fill(true);
    if (c.charClass == CharacterClass::Rogue && c.level >= 15) {
        c.savingThrowProfs[WIS] = true;
        c.savingThrowProfs[CHA] = true;
    }
    refreshCharacterProgression(c, c.charClass);
    std::cout << "\n*** LEVEL UP! " << c.name << " is now " << getClassName(c.charClass)
        << " Level " << c.level << " (+" << hpGain << " HP) ***\n";
}
void addOrLevelMulticlass(Character& c, std::mt19937& rng) {
    int totalLevel = c.level + c.secondLevel;
    if (totalLevel >= 20) {
        std::cout << c.name << " is already at maximum total character level (20)!\n";
        return;
    }
    if (!c.isMulticlass) {
        std::cout << "\n--- Choose Secondary Class for Multiclassing ---\n";
        CharacterClass picked = chooseClass();
        if (picked == c.charClass) {
            std::cout << "You already have " << getClassName(c.charClass) << " as your primary class!\n";
            return;
        }
        c.isMulticlass = true;
        c.secondClass = picked;
        c.secondLevel = 1;
        c.secondSubclass = "(Unlocks at Class Level 3)";
    }
    else {
        c.secondLevel++;
    }
    if (c.secondLevel == 3) {
        std::cout << "\n" << getClassName(c.secondClass) << " reached Level 3! Choose Subclass:\n";
        c.secondSubclass = chooseSubclass(c.secondClass);
    }
    int conMod = getModifier(c.scores.at(CON));
    int avgGain = getClassAvgHpGain(c.secondClass);
    bool hasTough = (std::find(c.originFeats.begin(), c.originFeats.end(), OriginFeat::Tough) != c.originFeats.end());
    int hpGain = std::max(1, avgGain + conMod + (c.race == CharacterRace::Dwarf ? 1 : 0) + (hasTough ? 2 : 0));
    c.hp += hpGain;
    if (c.spellcastingAbility == SpellAbility::NONE) {
        if (c.secondClass == CharacterClass::Wizard) c.spellcastingAbility = SpellAbility::INT;
        else if (c.secondClass == CharacterClass::Cleric || c.secondClass == CharacterClass::Druid || c.secondClass == CharacterClass::Ranger) c.spellcastingAbility = SpellAbility::WIS;
        else if (c.secondClass == CharacterClass::Bard || c.secondClass == CharacterClass::Paladin || c.secondClass == CharacterClass::Sorcerer || c.secondClass == CharacterClass::Warlock) c.spellcastingAbility = SpellAbility::CHA;
    }
    applySpellSlots(c);
    refreshCharacterProgression(c, c.secondClass);
    std::cout << "\n*** MULTICLASS UPDATE! " << c.name << " is now "
        << getClassName(c.charClass) << " " << c.level << " / "
        << getClassName(c.secondClass) << " " << c.secondLevel
        << " (+" << hpGain << " HP) ***\n";
}
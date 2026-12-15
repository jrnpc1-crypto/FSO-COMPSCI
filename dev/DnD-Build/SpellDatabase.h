#pragma once
#include "Class.h"
#include <string>
#include <vector>

// Dedicated class managing the D&D 2024 Spellbook catalog and custom spell creator
class SpellDatabase {
public:
    // Returns an expanded catalog of D&D 2024 Cantrips and Level 1–9 Spells
    static const std::vector<Spell>& getAllSpells();

    // Opens the interactive Spellbook browser & custom spell creator for a Character
    static void openSpellbookMenu(Character& c);

private:
    static void browseSpellsByLevel(Character& c, int spellLevel);
    static void addCustomSpell(Character& c);
    static void refreshSpellActions(Character& c);
};
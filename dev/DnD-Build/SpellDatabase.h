#pragma once
#include "Class.h"
#include <string>
#include <vector>

//Class managing the DnD 2024 Spellbook catalog and custom spell creator
class SpellDatabase {
public:
    // Returns an expanded catalog of DnD 2024 Cantrips and Level 1–9 Spells
    static const std::vector<Spell>& getAllSpells();

    // Opens the Spellbook menu & custom spell creator for a Character
    static void openSpellbookMenu(Character& c);

    // Opens the DnD 2024 Warlock Eldritch Invocations
    static void openInvocationMenu(Character& c);

    // Automatically adds always-prepared 2024 Subclass Spells
    static void applySubclassSpells(Character& c);

private:
    static void browseSpellsByLevel(Character& c, int spellLevel);
    static void addCustomSpell(Character& c);
    static void refreshSpellActions(Character& c);
};
#pragma once
#include "Class.h"
#include <string>
#include <vector>

// Represents a non-weapon item entry in the D&D 2024 catalog or character inventory
struct GearItem {
    std::string name;
    std::string category; // e.g., "Pack", "Tool", "Gear", "Consumable", "Magic Item"
    std::string cost;     // Price in GP/SP (e.g., "10 GP") or Rarity (e.g., "Rare", "Legendary")
    std::string notes;    // Mechanical effect or pack contents
    int quantity = 1;
};

// Dedicated class managing the full D&D 2024 PHB & DMG item catalogs and manual item entry menus
class ItemDatabase {
public:
    // Returns all 38 official D&D 2024 PHB Simple & Martial weapons with Weapon Masteries
    static const std::vector<Weapon>& getAllWeapons();

    // Returns high-tier D&D 2024 DMG Magic Weapons (Rare, Very Rare, Legendary, and Artifact)
    static const std::vector<Weapon>& getMagicWeapons();

    // Returns all D&D 2024 Equipment Packs, Tools, Adventuring Gear, Consumables, and Magic Items
    static const std::vector<GearItem>& getAllGear();

    // Launches the interactive equipment browser and manual item creator for a Character
    static void openEquipmentMenu(Character& c);

    // Scans c.inventory for magic items and applies automatic stat overrides, AC, save, and HP bonuses
    static void applyMagicItemEffects(Character& c);

    // Pre-populates c.inventory with official 2024 PHB Class & Background starting gear and starting Gold
    static void applyStartingEquipment(Character& c);

private:
    // Helper sub-menus for browsing categories or typing custom items manually
    static void addCatalogWeapon(Character& c);
    static void addMagicWeapon(Character& c);
    static void addCatalogGearByCategory(Character& c, const std::string& categoryFilter);
    static void addManualWeapon(Character& c);
    static void addManualGear(Character& c);
};

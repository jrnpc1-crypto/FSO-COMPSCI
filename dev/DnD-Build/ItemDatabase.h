#pragma once
#include "Class.h"
#include <string>
#include <vector>

// Presents a non-weapon item entry in the DnD 2024 catalog or character inventory
struct GearItem {
    std::string name;
    std::string category; 
    std::string cost;   
    std::string notes;    
    int quantity = 1;
};

// Dedicated class managing the full DnD 2024 PHB & DMG item catalogs and manual item entry menus
class ItemDatabase {
public:
    // Returns all 38 official DnD 2024 PHB Simple & Martial weapons with Weapon Masteries
    static const std::vector<Weapon>& getAllWeapons();

    // Returns high-tier DnD 2024 DMG Magic Weapons (Rare, Very Rare, Legendary, and Artifact)
    static const std::vector<Weapon>& getMagicWeapons();

    // Returns all DnD 2024 Equipment Packs, Tools, Adventuring Gear, Consumables, and Magic Items
    static const std::vector<GearItem>& getAllGear();

    // Launches the equipment menu
    static void openEquipmentMenu(Character& c);

    // Scans inventory for magic items and applies automatic stat, AC, save, and HP bonuses
    static void applyMagicItemEffects(Character& c);

    // Populates inventory with official 2024 PHB Class & Background starting gear and starting Gold
    static void applyStartingEquipment(Character& c);

private:
    static void addCatalogWeapon(Character& c);
    static void addMagicWeapon(Character& c);
    static void addCatalogGearByCategory(Character& c, const std::string& categoryFilter);
    static void addManualWeapon(Character& c);
    static void addManualGear(Character& c);
};

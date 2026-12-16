#pragma once
#include "Class.h"
#include <string>
#include <vector>

// Represents a selectable DnD PHB 2024 Feat or Epic Boon
struct FeatEntry {
    std::string name;
    std::string category;   
    std::string prerequisite; 
    std::string summary;   
    int maxScoreCap = 20;    
    bool grantsAsi = false; 
};

//All PHB 2024 Origin, General, Fighting Style, and Epic Boon Feats
class FeatDatabase {
public:
    // Returns all 10 official PHB 2024 Origin Feats
    static const std::vector<FeatEntry>& getOriginFeats();

    // Returns all PHB 2024 Fighting Style Feats
    static const std::vector<FeatEntry>& getFightingStyleFeats();

    // Returns all 42 official PHB 2024 General Feats (Level 4+)
    static const std::vector<FeatEntry>& getGeneralFeats();

    // Returns all 12 official PHB 2024 Epic Boon Feats (Level 19+)
    static const std::vector<FeatEntry>& getEpicBoons();

    // Opens a menu to select Feats/Epic Boons (or type a custom feat) 
    static void openFeatMenu(Character& c);

private:
    static void browseAndPickFeat(Character& c, const std::vector<FeatEntry>& pool, const std::string& title);
    static void addCustomFeat(Character& c);
    static void applyFeatAsi(Character& c, int maxCap);
};

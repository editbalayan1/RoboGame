#pragma once
#include "LevelData.h"
#include <vector>
#include <string>
#include <fstream>

class FixedLevels{
    private:
        std::vector<LevelData> levels;
        LevelData ReadLevel(std::ifstream& file) const;
    public:
        FixedLevels(const std::string& filename);
        bool HasLevel(int index) const;
        LevelData GetLevel(int index) const;
};
#pragma once
#include "Field.h"
#include "KnownCells.h"
#include <fstream>
#include "RobotData.h"
#include <vector>
#include "LevelData.h"
#include "Factory.h"

class SaveManager{
    private:
        bool SaveField(std::ofstream& file, Field& field, const KnownCells& knownCells) const;
        bool SaveRobots(std::ofstream& file, const std::vector<RobotData>& robots) const;
        bool SaveLevelInfo(std::ofstream& file, const LevelData& level, const Factory& factory) const;
        LevelData LoadLevelInfo(std::ifstream& file, int& moveCounter) const;
        KnownCells LoadField(std::ifstream& file, Field& field) const;
        std::vector<RobotData> LoadRobots(std::ifstream& file, Field& field) const;
    public:
        bool SaveGame(LevelData& level, const Factory& factory, const KnownCells& knownCells, const std::vector<RobotData>& robots) const; 
        LevelData LoadGame(KnownCells& knownCells, std::vector<RobotData>& robots, int& moveCounter) const;  
};
#pragma once
#include "Field.h"
#include "Robot.h"
#include <string>
#include <vector>
#include "KnownCells.h"
#include "CommandRelations.h"
#include "DisplaySettings.h"

class Visualizer{
    private:
        static constexpr const char* highlightColor = "\033[45m";
        static constexpr const char* resetColor = "\033[0m";
        DisplayMode mode = DisplayMode::Standard;
        std::string GetModeName() const;
        std::string GetHighlight(const Cell& cell, const std::string& type, bool isVisible) const;
        std::string CellType(const Field& field, Cell& cell, int x, int y, Robot* Robo, bool knowCell, int factoryX, int factoryY);        
        bool IsVisible(const Field& field, int x, int y, Robot* robo) const;
        void DrawAbilityNames(const std::vector<std::string>& names) const;
        const CommandRelations& keys;
        std::string GetChoiceKey(int index) const;
        DisplaySettings<true> settings;
    public:
        Visualizer(const CommandRelations& keys);
        void SwitchDisplayMode();
        void Draw(Field& field, Robot* Robo, const KnownCells& knownCells, int factory_x, int factory_y);
        void DrawAbilityMenu(const Robot& robot) const;
        void DrawStartAbilityMenu(const std::vector<std::string>& names) const;
        void ShowAbilityResult(bool success) const;
        void DrawCoordinatePrompt(char axis, int digits) const;
        void ShowGameResult(bool victory) const;
        void DrawRewardMenu(bool canLearnNew) const;
        void DrawRankAbilityMenu(const std::vector<std::string>& names, bool learnNew) const;
        void ShowRankUp(int rank, const std::string& name, bool learnNew) const;
        void ShowDefaultControls() const;
        void DrawMainMenu() const;
        void DrawGameModeMenu() const;
        void ShowSaveResult(bool saved) const;
        void ShowError(const std::string& message) const;
    };
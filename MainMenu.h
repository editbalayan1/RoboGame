#pragma once
#include "Visualizer.h"
#include "InputHandler.h"
#include "GameLoop.h"
#include <memory>

class MainMenu{
    private:
        Visualizer& visualizer;
        const InputHandler& inputHandler;
        void StartNewGame();
        std::unique_ptr<GameLoop> current;
        void StartGame(GameMode mode);
        bool LoadGame();
    public:
        MainMenu(Visualizer& visualizer, const InputHandler& inputHandler);
        void Run();
};
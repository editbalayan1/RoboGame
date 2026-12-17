#include "MainMenu.h"
#include "Game.h"
#include "FixedLevels.h"
#include "RandomLevels.h"
#include "SaveManager.h"
#include <exception>
#include <utility>
#include <stdexcept>

MainMenu::MainMenu(Visualizer& visualizer, const InputHandler& inputHandler)
    :visualizer(visualizer),
     inputHandler(inputHandler){
}

void MainMenu::Run(){
    visualizer.DrawMainMenu();
    bool exitGame = false;

    while (not exitGame){
        Command command = inputHandler.ReadCommand();
        if (command == Command::SelectFirst){
            StartNewGame();
            visualizer.DrawMainMenu();
        }
        else if (command == Command::SelectSecond){
            if (LoadGame()) 
                StartGame(current->getLevel().mode);
            visualizer.DrawMainMenu();
        }
        else if (command == Command::SelectThird){
            exitGame = true;
        }
    }
}

void MainMenu::StartNewGame(){
    visualizer.DrawGameModeMenu();
    Command command = inputHandler.ReadCommand();

    while (command != Command::OpenMenu){
        if (command == Command::SelectFirst){
            StartGame(GameMode::Fixed);
            return;
        }
        if (command == Command::SelectSecond){
            StartGame(GameMode::Random);
            return;
        }
        if (command == Command::SelectThird){
            StartGame(GameMode::Endless);
            return;
        }
        command = inputHandler.ReadCommand();
    }
}

void MainMenu::StartGame(GameMode mode){
    GameResult result;

    try{
        do{
            if (mode == GameMode::Fixed){
                FixedLevels levels("levels.txt");
                Game<FixedLevels> game(levels, visualizer, inputHandler);
                result = game.Run(current);
            } else if (mode == GameMode::Random){
                RandomLevels<5> levels;
                Game<RandomLevels<5>> game(levels, visualizer, inputHandler);
                result = game.Run(current);
            } else{
                RandomLevels<unlimitedLevels> levels;
                Game<RandomLevels<unlimitedLevels>> game(levels, visualizer, inputHandler);
                result = game.Run(current);
            }
            if (result == GameResult::Load and LoadGame())
                mode = current->getLevel().mode;
        } while (result == GameResult::Load);
    } catch (const std::exception& error){
        visualizer.ShowError(error.what());
    }
    current.reset();
}

bool MainMenu::LoadGame(){
    try{
        SaveManager manager;
        KnownCells knownCells(0, 0);
        std::vector<RobotData> robots;
        int counter;
        LevelData level = manager.LoadGame(knownCells, robots, counter);

        if (level.mode == GameMode::Fixed and
            not FixedLevels("levels.txt").HasLevel(level.levelIndex))
            throw std::runtime_error("Такого уровня нет");
        if (level.mode == GameMode::Random and
            not RandomLevels<5>().HasLevel(level.levelIndex))
            throw std::runtime_error("Такого уровня нет");

        auto loaded = std::make_unique<GameLoop>(level, visualizer, inputHandler);
        loaded->Restore(robots, knownCells, counter);
        current = std::move(loaded);
        return true;
    } catch (const std::exception& error){
        visualizer.ShowError(error.what());
        return false;
    }
}
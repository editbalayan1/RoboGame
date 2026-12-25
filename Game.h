#pragma once
#include "Visualizer.h"
#include "InputHandler.h"
#include "GameLoop.h"
#include <stdexcept>
#include <memory>

template <typename Levels>
class Game{
    private:
        Levels& levels;
        Visualizer& visualizer;
        const InputHandler& inputHandler;
    public:
        Game(Levels& levels, Visualizer& visualizer, const InputHandler& inputHandler)
            :levels(levels),
             visualizer(visualizer),
             inputHandler(inputHandler){
        }
        GameResult Run(std::unique_ptr<GameLoop>& current){
            int index = 0;
            if (current) index = current->getLevel().levelIndex;
            RobotData data;

            while (levels.HasLevel(index)){
                if (not current){
                    current = std::make_unique<GameLoop>(
                        levels.GetLevel(index), visualizer, inputHandler);
                }
                bool lastLevel = not levels.HasLevel(index + 1);
                GameResult result = current->Run(data, lastLevel);
                if (result != GameResult::Victory) return result;
                current.reset();
                ++index;
            }
            return GameResult::Victory;
        }
};
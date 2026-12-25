#pragma once
#include "LevelData.h"
#include "RandomGenerator.h"
#include <vector>
#include <stdexcept>
#include "CellStatusManager.h"

constexpr int unlimitedLevels = 0;

template <int levelCount>
class RandomLevels{
    private:
        RandomGenerator randomGenerator;
        Position TakePosition(std::vector<Position>& freeCells){
            int index = randomGenerator.GetInt(0, static_cast<int>(freeCells.size())-1);
            Position pos = freeCells[index];
            freeCells.erase(freeCells.begin() + index);
            return pos;
        }
    public:
        bool HasLevel(int index) const{
            if (index < 0) return false;
            return levelCount == unlimitedLevels or index < levelCount;
        }
        LevelData GetLevel(int index){
            if (not HasLevel(index))
                throw std::out_of_range("Такого уровня нету");

            const int width = 9;
            const int length = 7;

            std::vector<std::vector<bool>> grid(length, std::vector<bool>(width, true));
            for (int x = 1; x < width; x += 2){
                int y = randomGenerator.GetInt(3, length - 1);
                grid[y][x] = false;
            }
            Field field(grid);
            Position factory{randomGenerator.GetInt(0, width - 2), 0};
            std::vector<Position> freeCells;

            for (int y = 0; y < length; ++y){
                for (int x = 0; x < width; ++x){
                    if (y < 2 and (x == factory.x or x == factory.x + 1)) continue;
                    if (y == 2 and x == factory.x) continue;
                    if (not grid[y][x]) continue;
                    freeCells.push_back({x, y});
                }
            }
            Position player = TakePosition(freeCells);
            std::vector<Position> enemies;
            std::vector<Position> allies;
            for (int i = 0; i < 2; ++i){
                enemies.push_back(TakePosition(freeCells));
                allies.push_back(TakePosition(freeCells));
            }

            CellStatusManager statuses(randomGenerator);
            for (int i = 0; i <= index and not freeCells.empty(); ++i){
                Position pos = TakePosition(freeCells);
                Cell& cell = field.getCell(pos.x, pos.y);
                int count = randomGenerator.GetInt(1, 2);
                for (int j = 0; j < count; ++j){
                    cell.AddStatus(statuses.RollStatusType());
                }
            }
            int enemyRank = index + 1;
            GameMode mode = GameMode::Random;
            if (levelCount == unlimitedLevels) mode = GameMode::Endless;
            return {field, player, enemies, allies, factory, 8, enemyRank, mode, index};
        }
};
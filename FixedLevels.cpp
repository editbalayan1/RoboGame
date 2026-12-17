#include "FixedLevels.h"
#include <map>
#include <stdexcept>

LevelData FixedLevels::ReadLevel(std::ifstream& file) const{
    int width, length, factoryPeriod, enemyRank;

    if (not (file >> width >> length >> factoryPeriod >> enemyRank))
        throw std::runtime_error("Не удалось прочитать параметры уровня");
    if (width < 3 or width > 15 or length < 3 or length > 15)
        throw std::runtime_error("Неверные размеры поля");
    if (factoryPeriod < 1 or enemyRank < 1)
        throw std::runtime_error("Период фабрики и ранг врага должны быть >0");

    std::vector<std::vector<bool>> grid(length, std::vector<bool>(width, true));
    Field field(grid);
    std::vector<std::vector<std::string>> rows(length, std::vector<std::string>(width));    
    std::map<char, Position> positions;
    std::vector<Position> enemyStarts;
    std::vector<Position> allyStarts;

    for (int y = 0; y < length; ++y){
        for (int x = 0; x < width; ++x){
            if (not (file >> rows[y][x]))
                throw std::runtime_error("Не удалось считать клетку");
            Cell& cell = field.getCell(x, y);
            const std::string& symbol = rows[y][x];

            if (symbol == ".") continue;
            else if (symbol == "#") cell.MakeImpassable();
            else if (symbol == "E") enemyStarts.push_back({x, y});
            else if (symbol == "A") allyStarts.push_back({x, y});
            else if (symbol == "P" or symbol == "F"){
                if (positions.find(symbol[0]) != positions.end())
                    throw std::runtime_error("Игрок или фабрика повторяется");
                positions[symbol[0]] = {x, y};
            } else{
                if (symbol.size() > 2)
                    throw std::runtime_error("На клетке не может быть больше двух статусов");
                for (char status : symbol){
                    switch (status){
                        case '+': cell.AddStatus(StatusType::Shield); break;
                        case '!': cell.AddStatus(StatusType::Burning); break;
                        case 'S': cell.AddStatus(StatusType::Slowdown); break;
                        case 'O': cell.AddStatus(StatusType::Overload); break;
                        default:
                            throw std::runtime_error("Неизвестный статус");
                    }
                }
            }
        }
        }
            if (enemyStarts.empty())
               throw std::runtime_error("На уровне должен быть хотя бы один враг");
            if (positions.size() != 2)
                throw std::runtime_error("На карте обязаны быть игрок и фабрика");
            int x = positions['F'].x;
            int y = positions['F'].y;
            if (not field.IsInside(x + 1, y + 2))
                throw std::runtime_error("Фабрика выходит за пределы поля");
            if (rows[y][x + 1] != "." or rows[y + 1][x] != "." or
                rows[y + 1][x + 1] != ".")
                throw std::runtime_error("Недостаточно места для фабрики");
            if (rows[y + 2][x] != ".")
                throw std::runtime_error("Нет места для появления врага");

            return {field, positions['P'], enemyStarts, allyStarts, positions['F'], factoryPeriod, enemyRank};
        }

FixedLevels::FixedLevels(const std::string& filename){
    std::ifstream file(filename);
    if (not file)
        throw std::runtime_error("Не удалось открыть файл уровней");
    int count;
    if (not (file >> count) or count < 1)
        throw std::runtime_error("Количество уровней должно быть >0");
    for (int i = 0; i < count; ++i){
        levels.push_back(ReadLevel(file));
        levels[i].levelIndex = i;
    }
    std::string extra;
    if (file >> extra)
        throw std::runtime_error("Лишние данные в файле");
}

bool FixedLevels::HasLevel(int index) const{
    return index >= 0 and index < static_cast<int>(levels.size());
}

LevelData FixedLevels::GetLevel(int index) const{
    if (not HasLevel(index))
        throw std::out_of_range("Такого уровня не существует");

    return levels[index];
}
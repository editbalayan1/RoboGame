#include "SaveManager.h"
#include <stdexcept>
#include "StatusFactory.h"
#include "AbilityFactory.h"

bool SaveManager::SaveField(std::ofstream& file, Field& field, const KnownCells& knownCells) const{
    file << field.getWidth() << ' ' << field.getLength() << '\n';

    for (int y = 0; y < field.getLength(); ++y){
        for (int x = 0; x < field.getWidth(); ++x){
            const Cell& cell = field.getCell(x, y);
            const auto& statuses = cell.getStatuses();
            file << cell.getIsPassable() << ' ' << knownCells.IsKnown(x, y) << ' ' << statuses.size();
            for (StatusType type : statuses){
                file << ' ' << static_cast<int>(type);
            }
            file << '\n';
        }
    }
    return file.good();
}

bool SaveManager::SaveRobots(std::ofstream& file, const std::vector<RobotData>& robots) const{
    file << robots.size() << '\n';

    for (const RobotData& robot : robots){
        file << static_cast<int>(robot.type) << ' '
             << robot.position.x << ' ' << robot.position.y << ' '
             << robot.rank << ' ' << robot.health << ' '
             << robot.energy << ' ' << robot.experience << '\n';
        file << robot.abilities.size();
        for (const AbilityData& ability : robot.abilities){
            file << ' ' << static_cast<int>(ability.type) << ' ' << ability.upgrades;
        }
        file << '\n';
        file << robot.statuses.size();
        for (const StatusData& status : robot.statuses){
            file << ' ' << static_cast<int>(status.type) << ' ' << status.power << ' ' << status.blocksMovement;
        }
        file << '\n';
    }
    return file.good();
}

bool SaveManager::SaveLevelInfo(std::ofstream& file, const LevelData& level, const Factory& factory) const{
    file << static_cast<int>(level.mode) << ' ' << level.levelIndex << ' ' << level.enemyRank << '\n';
    file << factory.getX() << ' ' << factory.getY() << ' ' << level.factoryPeriod << ' ' << factory.getMoveCounter() << '\n';

    return file.good();
}

bool SaveManager::SaveGame(LevelData& level, const Factory& factory, const KnownCells& knownCells, const std::vector<RobotData>& robots) const{
    std::ofstream file("save.txt");
    if (not file) return false;
    if (not SaveLevelInfo(file, level, factory)) return false;
    if (not SaveField(file, level.field, knownCells)) return false;
    if (not SaveRobots(file, robots)) return false;
    file.close();
    return file.good();
}

LevelData SaveManager::LoadLevelInfo(std::ifstream& file, int& moveCounter) const{
    int mode, index, enemyRank;
    Position factory;
    int period, counter;
    int width, length;

    if (not (file >> mode >> index >> enemyRank >> factory.x >> factory.y >> period >> counter >> width >> length))
        throw std::runtime_error("Не удалось прочитать данные уровня");
    if (mode < 1 or mode > 3 or index < 0 or enemyRank < 1)
        throw std::runtime_error("Неверные параметры уровня");
    if (period < 1 or counter < 1 or counter > period)
        throw std::runtime_error("Неверные параметры фабрики");
    if (width < 3 or width > 15 or length < 3 or length > 15)
        throw std::runtime_error("Неверные размеры поля");
    if (factory.x < 0 or factory.x > width - 2 or factory.y < 0 or factory.y > length - 3)
        throw std::runtime_error("Фабрика выходит за пределы поля");

    std::vector<std::vector<bool>> grid(length, std::vector<bool>(width, true));
    moveCounter = counter;

    return {Field(grid), {}, {}, {}, factory, period, enemyRank, static_cast<GameMode>(mode), index};
}

KnownCells SaveManager::LoadField(std::ifstream& file, Field& field) const{
    KnownCells knownCells(field.getWidth(), field.getLength());

    for (int y = 0; y < field.getLength(); ++y){
        for (int x = 0; x < field.getWidth(); ++x){
            bool passable, known;
            int count;
            if (not (file >> passable >> known >> count))
                throw std::runtime_error("Не удалось прочитать клетку");
            if (known and passable)
                throw std::runtime_error("Ошибка. Проходимая клетка отмечена как препятствие");
            if (count < 0 or count > 2 or (not passable and count != 0))
                throw std::runtime_error("Неверное количество статусов клетки");
            Cell& cell = field.getCell(x, y);
            if (not passable) cell.MakeImpassable();
            if (known) knownCells.MakeKnown(x, y);
            for (int i = 0; i < count; ++i){
                int type;
                if (not (file >> type) or type < 0 or type >= StatusFactory::statusTypeCount)
                    throw std::runtime_error("Неизвестный статус клетки");
                cell.AddStatus(static_cast<StatusType>(type));
            }
        }
    }
    return knownCells;
}

std::vector<RobotData> SaveManager::LoadRobots(std::ifstream& file, Field& field) const{
    int count;
    if (not (file >> count) or count < 1 or count > field.getWidth() * field.getLength())
        throw std::runtime_error("Неверное количество роботов");

    std::vector<RobotData> robots(count);
    std::vector<std::vector<bool>> occupied(field.getLength(), std::vector<bool>(field.getWidth(), false));
    int players = 0;
    bool hasEnemy = false;

    for (RobotData& robot : robots){
        int type, x, y;
        if (not (file >> type >> x >> y >> robot.rank >> robot.health >> robot.energy >> robot.experience))
            throw std::runtime_error("Не удалось прочитать робота");
        if (type < 0 or type > 2 or robot.rank < 1 or robot.health < 1 or
            robot.energy < 0 or robot.experience < 0)
            throw std::runtime_error("Неверные данные робота");
        if (not field.IsInside(x, y) or not field.getCell(x, y).getIsPassable() or occupied[y][x])
            throw std::runtime_error("Неверная позиция робота");

        occupied[y][x] = true;
        robot.position = {x, y};
        robot.type = static_cast<RobotType>(type);

        if (robot.type == RobotType::player) ++players;
        if (robot.type == RobotType::enemy) hasEnemy = true;
                int abilityCount;

        if (not (file >> abilityCount) or abilityCount < 0 or
            abilityCount > AbilityFactory::abilityTypeCount or
            abilityCount > robot.rank)
            throw std::runtime_error("Неверное количество способностей");

        bool learned[AbilityFactory::abilityTypeCount] = {};
        int upgradesLeft = robot.rank - abilityCount;
        for (int i = 0; i < abilityCount; ++i){
            int ability, upgrades;
            if (not (file >> ability >> upgrades) or ability < 0 or
                ability >= AbilityFactory::abilityTypeCount 
                or learned[ability] 
                or upgrades < 0 or upgrades > upgradesLeft)
                throw std::runtime_error("Неверные данные способности");

            learned[ability] = true;
            upgradesLeft -= upgrades;
            robot.abilities.push_back({static_cast<AbilityType>(ability), upgrades});
        }
        if (robot.type == RobotType::player and upgradesLeft != 0)
            throw std::runtime_error("Способности не соответствуют рангу игрока");
        int statusCount;
        if (not (file >> statusCount) or statusCount < 0 or
            statusCount > StatusFactory::statusTypeCount)
            throw std::runtime_error("Неверное количество статусов");
        bool active[StatusFactory::statusTypeCount] = {};

        for (int i = 0; i < statusCount; ++i){
            int status, power;
            bool blocksMovement;
            if (not (file >> status >> power >> blocksMovement) 
                or status < 0 or status >= StatusFactory::statusTypeCount 
                or active[status] or power < 1)
                throw std::runtime_error("Неверные данные статуса");

            StatusType statusType = static_cast<StatusType>(status);
            if (blocksMovement and statusType != StatusType::Slowdown)
                throw std::runtime_error("Неверная блокировка движения");
            active[status] = true;
            robot.statuses.push_back({statusType, power, blocksMovement});
        }
    }

    if (players != 1 or not hasEnemy)
        throw std::runtime_error("В сохранении должен быть один игрок и хотя бы один враг");
    return robots;
}

LevelData SaveManager::LoadGame(KnownCells& knownCells, std::vector<RobotData>& robots, int& moveCounter) const{
    std::ifstream file("save.txt");

    if (not file)
        throw std::runtime_error("Не удалось открыть файл");
    int counter;
    LevelData level = LoadLevelInfo(file, counter);
    KnownCells cells = LoadField(file, level.field);
    std::vector<RobotData> data = LoadRobots(file, level.field);
    char extra;
    if (file >> extra or file.bad())
        throw std::runtime_error("Ошибка в файле сохранения");
    knownCells = cells;
    robots = data;
    moveCounter = counter;
    return level;
}
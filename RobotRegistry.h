#pragma once
#include <vector>
#include "Field.h"
#include "Robot.h"
#include "RobotData.h"

class RobotRegistry{
    private:
        Field& field;
        Robot* player;
        std::vector<Robot*> enemies;
        std::vector<Robot*> allies;
        void RemoveDeadFrom(std::vector<Robot*>& robots);
    public:
        RobotRegistry(Field& field);
        ~RobotRegistry();
        void SetPlayer(Robot* newPlayer);
        void AddEnemy(Robot* enemy);
        void AddAlly(Robot* ally);
        void RemoveDead();
        Robot* getPlayer() const;
        const std::vector<Robot*>& getEnemies() const;
        const std::vector<Robot*>& getAllies() const;
        bool HasEnemies() const;
        std::vector<RobotData> getAllRobotData() const;
};
#include "RobotRegistry.h"

RobotRegistry::RobotRegistry(Field& field)
    :field(field),
     player(nullptr){
}

RobotRegistry::~RobotRegistry(){
    delete player;
    for (Robot* enemy : enemies)
        delete enemy;
    for (Robot* ally : allies)
        delete ally;
}

void RobotRegistry::SetPlayer(Robot* newPlayer){
    player = newPlayer;
}

void RobotRegistry::AddEnemy(Robot* enemy){
    enemies.push_back(enemy);
}

void RobotRegistry::AddAlly(Robot* ally){
    allies.push_back(ally);
}

void RobotRegistry::RemoveDead(){
    RemoveDeadFrom(enemies);
    RemoveDeadFrom(allies);
}

void RobotRegistry::RemoveDeadFrom(std::vector<Robot*>& robots){
    for (std::vector<Robot*>::iterator object = robots.begin(); object != robots.end(); ) {
        Robot* robot = *object;
        if (robot->getHealth() == 0) {
            Cell& cell = field.getCell(robot->getX(), robot->getY());
            cell.RemoveRobot();
            object = robots.erase(object);
            delete robot;
        } else {
            ++object;
        }
    }
}

Robot* RobotRegistry::getPlayer() const{
    return player;
}

const std::vector<Robot*>& RobotRegistry::getEnemies() const{
    return enemies;
}

const std::vector<Robot*>& RobotRegistry::getAllies() const{
    return allies;
}

bool RobotRegistry::HasEnemies() const{
    return not enemies.empty();
}

std::vector<RobotData> RobotRegistry::getAllRobotData() const{
    std::vector<RobotData> data;
    if (player != nullptr)
        data.push_back(player->getRobotData());

    for (const Robot* enemy : enemies){
        data.push_back(enemy->getRobotData());
    }
    for (const Robot* ally : allies){
        data.push_back(ally->getRobotData());
    }
    return data;
}
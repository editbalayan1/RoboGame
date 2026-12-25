#include "CellStatusManager.h"

int CellStatusManager::RollStatusCount(){
    int roll = randomGenerator.GetInt(0, percentTotal - 1);
    if (roll < twoStatusChance) return 2;
    else if (roll < twoStatusChance + oneStatusChance) return 1;
    return 0;
}

StatusType CellStatusManager::RollStatusType(){
    return static_cast<StatusType>(randomGenerator.GetInt(0, StatusFactory::statusTypeCount - 1));
}

CellStatusManager::CellStatusManager(RandomGenerator& randomGenerator)
    : randomGenerator(randomGenerator) {}

void CellStatusManager::FillField(Field& field){
    for(int y = 0; y < field.getLength(); ++y){
        for(int x = 0; x < field.getWidth(); ++x){
            Cell& cell = field.getCell(x, y);
            if(not cell.getIsPassable()) continue;
            int count = RollStatusCount();
            for(int i = 0; i < count; ++i)
                cell.AddStatus(RollStatusType()); 
        }
    }
}

void CellStatusManager::ActivateStatuses(Robot& robot, Cell& cell){
    const std::vector<StatusType> types = cell.getStatuses();
    if (types.empty()) return;
    for(StatusType type : types)
        robot.AddStatus(factory.Create(type));

    cell.RemoveStatusAt(randomGenerator.GetInt(0, static_cast<int>(types.size()) - 1));
}
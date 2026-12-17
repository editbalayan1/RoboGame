#include "Transfer.h"
#include "Cell.h"
#include <cmath>

Transfer::Transfer(Field& field, CellStatusManager& cellStatuses)
    :field(field),
     cellStatuses(cellStatuses){
}

bool Transfer::PreMovementCheck(int newX, int newY){
    return (field.IsInside(newX, newY) and field.getCell(newX, newY).getIsPassable());
}
bool Transfer::MakeMove(Robot& A, int newX, int newY){
    if (PreMovementCheck(newX, newY)){
        Cell& cell = (field.getCell(newX, newY));
        Cell& oldCell = field.getCell(A.getX(), A.getY());
        if (cell.IsFree()){
            oldCell.RemoveRobot();
            cell.InstallRobot(A);
            A.EstablishPosition(newX, newY);
            cellStatuses.ActivateStatuses(A, cell);
        } else{
            A.AttackAnother(*cell.getHereRobot());
        }
        return true;
    }
    return false;
}

bool Transfer::PlaceRobot(Robot& robot, int x, int y){
    Cell& cell = field.getCell(x, y);
    bool result = cell.InstallRobot(robot);
    if (result) robot.EstablishPosition(x, y);
    return result;
}

bool Transfer::MovementPermitted(Robot& robot, int newX, int newY){
    if (std::abs(newX - robot.getX()) == 1 and std::abs(newY - robot.getY()) == 0) return true;
    else if (std::abs(newY - robot.getY()) == 1 and std::abs(newX - robot.getX()) == 0) return true;
    else return false;
}

bool Transfer::MakeStep(Robot& robot, Command way){
    int x = robot.getX();
    int y = robot.getY();

    switch (way){
        case Command::Up:    --y; break;
        case Command::Down:  ++y; break;
        case Command::Left:  --x; break;
        case Command::Right: ++x; break;
        default: return false;
    }

    return MakeMove(robot, x, y);
}
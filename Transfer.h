#pragma once
#include "Robot.h"
#include "Field.h"
#include "CellStatusManager.h"
#include "Command.h"

class Transfer{
    private:
        Field& field;
        CellStatusManager& cellStatuses;
    public:
        Transfer(Field& field, CellStatusManager& cellStatuses);
        bool PreMovementCheck(int newX, int newY);
        bool MakeMove(Robot& B, int newX, int newY);
        bool PlaceRobot(Robot& robot, int x, int y);
        bool MovementPermitted(Robot& robot, int newX, int newY);
        bool MakeStep(Robot& robot, Command way);
};
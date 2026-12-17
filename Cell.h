#pragma once
#include "Robot.h"
#include "IStatus.h"

class Cell{
    private:
        bool isPassable;
        Robot* hereRobot;

        std::vector<StatusType> statuses;  
    public:
        Cell(bool isPassable);
        bool InstallRobot(Robot& B);
        void RemoveRobot();
        bool getIsPassable() const;
        Robot* getHereRobot() const;
        bool IsFree() const;
        void MakeImpassable();
        
        void AddStatus(StatusType type);
        const std::vector<StatusType>& getStatuses() const;
        void RemoveStatusAt(int index);
};
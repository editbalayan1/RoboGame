#pragma once
#include <vector>
#include <memory>
#include "IStatus.h"
#include "StatusData.h"

class Robot;

class StatusSet {
private:
    std::vector<std::unique_ptr<IStatus>> statuses;
    void RemoveExpired();
public:
    void Add(std::unique_ptr<IStatus> status);
    void StartTurn(Robot& owner);
    void EndTurn();
    bool CanMove() const;
    int AbsorbDamage(int damage);
    bool BlockAbilities();

    int Count() const;
    std::string GetName(int index) const;
    int GetPower(int index) const;
    std::vector<StatusData> GetData() const;
};

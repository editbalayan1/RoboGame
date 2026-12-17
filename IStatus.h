#pragma once
#include <string>

enum class StatusType { Slowdown, Overload, Burning, Shield};
constexpr int noPower = 0;

class IStatus {
public:
    virtual ~IStatus() = 0;
    virtual StatusType GetType() const = 0;
    virtual std::string GetName() const = 0;
    virtual void AddPower(int power) = 0;
    virtual int GetPower() const = 0;
    virtual int OnTurnStart() = 0;
    virtual void OnTurnEnd() = 0;
    virtual bool BlocksMovement() const = 0;
    virtual bool BlocksAbilities() const = 0;
    virtual void OnAbilityAttempt() = 0;
    virtual bool IsExpired() const = 0;
    virtual int AbsorbDamage(int damage) = 0;
};
inline IStatus::~IStatus() = default;

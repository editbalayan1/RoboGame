#include "ComputerController.h"

ComputerController::ComputerController(Transfer& transfer, RandomGenerator& randomGenerator)
    :randomGenerator(randomGenerator),
     transfer(transfer){
}

void ComputerController::RandomMove(Robot& robot){
    const Command ways[] = {Command::Up, Command::Down, Command::Left,Command::Right};

    int index = randomGenerator.GetInt(0, 3);
    transfer.MakeStep(robot, ways[index]);
}

void ComputerController::UseAbilities(Robot& robot){
    for (int i = 0; i < robot.getAbilityCount(); ++i){
        robot.UseAbility(i);
    }
}
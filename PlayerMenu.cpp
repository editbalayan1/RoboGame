#include "PlayerMenu.h"
#include <string>
#include <vector>
#include "SaveManager.h"

PlayerMenu::PlayerMenu(Field& field, Visualizer& visualizer,Factory& factory, Transfer& transfer,RandomGenerator& randomGenerator,const InputHandler& inputHandler)
    : field(field),
      visualizer(visualizer),
      factory(factory),
      inputHandler(inputHandler),
      knownCells(field.getWidth(), field.getLength()),
      abilityFactory(field, transfer, randomGenerator),
      rankUpMenu(abilityFactory, inputHandler, visualizer){
}

void PlayerMenu::DrawField(Robot& player){
    knownCells.UpdateKnownCells(field, player);
    visualizer.Draw(field, &player, knownCells, factory.getX(), factory.getY());
}

bool PlayerMenu::ChooseStartAbility(AbilityType& chosen){
    const AbilityType types[] = {
        AbilityType::Heal,
        AbilityType::StrikeAround,
        AbilityType::LongRangeStrike,
        AbilityType::Teleportation
    };
    std::vector<std::string> names;
    for (AbilityType type : types){
        names.push_back(abilityFactory.Create(type)->GetName());
    }
    visualizer.DrawStartAbilityMenu(names);
    bool abilityChosen = false;

    while (!abilityChosen){
        Command command = inputHandler.ReadCommand();
        switch (command){
            case Command::SelectFirst:
                chosen = types[0];
                break;
            case Command::SelectSecond:
                chosen = types[1];
                break;
            case Command::SelectThird:
                chosen = types[2];
                break;
            case Command::SelectFourth:
                chosen = types[3];
                break;
            case Command::OpenMenu:
                return false;
            default:
                continue;
        }
        abilityChosen = true;
    }
    return true;
}

Command PlayerMenu::PlayTurn(PlayerController& controller, Robot& player, LevelData& level, const RobotRegistry& registry){
    Command command = Command::Invalid;
    bool turnFinished = false;
    while (!turnFinished){
        DrawField(player);
        visualizer.DrawAbilityMenu(player);
        command = inputHandler.ReadCommand();

        while (command == Command::Save){
            SaveManager saveManager;
            bool saved = saveManager.SaveGame(level, factory, knownCells,
                                              registry.getAllRobotData());
            visualizer.ShowSaveResult(saved);
            command = inputHandler.ReadCommand();
        }

        if (command == Command::OpenMenu or command == Command::Load)
            return command;
        if (command == Command::SwitchDisplayMode){
            visualizer.SwitchDisplayMode();
            continue;
        }
        if (command == Command::Invalid) continue;
        int index;
        bool ability = controller.GetAbilityIndex(command, index);

        Position target;
        const Position* selected = nullptr;

        if (ability && player.AbilityNeedsTarget(index)){
            if (!ChooseTarget(target)) return Command::OpenMenu;;
            selected = &target;
        }

        turnFinished = controller.TakeTurn(command, selected);

        if (ability)
            visualizer.ShowAbilityResult(controller.LastActionSucceeded());

        if (not rankUpMenu.HandleRankUps(player, controller)) return Command::OpenMenu;;
    }
    return command;
}

bool PlayerMenu::ChooseTarget(Position& target){
    int xDigits = 1;
    int yDigits = 1;

    if (field.getWidth() > 10) xDigits = 2;
    if (field.getLength() > 10) yDigits = 2;

    visualizer.DrawCoordinatePrompt('X', xDigits);
    if (not inputHandler.ReadCoordinate(target.x, xDigits))
        return false;
    visualizer.DrawCoordinatePrompt('Y', yDigits);
    if (not inputHandler.ReadCoordinate(target.y, yDigits))
        return false;

    return true;
}

void PlayerMenu::ShowResult(Robot& player, bool victory){
    DrawField(player);
    visualizer.ShowGameResult(victory);
}

void PlayerMenu::RestoreKnownCells(const KnownCells& savedCells){
    knownCells = savedCells;
}
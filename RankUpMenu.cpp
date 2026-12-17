#include "RankUpMenu.h"
#include <string>

RankUpMenu::RankUpMenu(const AbilityFactory& abilityFactory,const InputHandler& inputHandler, const Visualizer& visualizer)
    : abilityFactory(abilityFactory),
      inputHandler(inputHandler),
      visualizer(visualizer){
}

bool RankUpMenu::HandleRankUps(const Robot& robot, PlayerController& controller){
    while (controller.CanRankUp()){
        if (not ChooseReward(robot, controller)) return false;
    }
    return true;
}

std::vector<AbilityType> RankUpMenu::GetNotLearnedAbilities(const Robot& robot) const{
    std::vector<AbilityType> notLearned;
    for (int i = 0; i < AbilityFactory::abilityTypeCount; ++i){
        AbilityType type = static_cast<AbilityType>(i);
        if (not robot.HasAbilityNamed(abilityFactory.Create(type)->GetName()))
            notLearned.push_back(type);
    }
    return notLearned;
}

bool RankUpMenu::ReadChoice(const PlayerController& controller, int count, int& index) const{
    bool chosen = false;
    while (not chosen){
        Command command = inputHandler.ReadCommand();

        if (command == Command::OpenMenu) return false;
        if (controller.GetAbilityIndex(command, index) and index < count)
            chosen = true;
    }
    return true;
}

bool RankUpMenu::ChooseReward(const Robot& robot, PlayerController& controller){    std::vector<AbilityType> available = GetNotLearnedAbilities(robot);
    bool canLearnNew = not available.empty();
    visualizer.DrawRewardMenu(canLearnNew);
    int count = 1;
    if (canLearnNew) count = 2;
    int reward;
    if (not ReadChoice(controller, count, reward)) return false;
    bool learnNew = reward == 1;
    std::vector<std::string> names;

    if (learnNew){
        for (AbilityType type : available)
            names.push_back(abilityFactory.Create(type)->GetName());
    } else{
        for (int i = 0; i < robot.getAbilityCount(); ++i)
            names.push_back(robot.getAbilityName(i));
    }

    visualizer.DrawRankAbilityMenu(names, learnNew);
    int index;
    if (not ReadChoice(controller, static_cast<int>(names.size()), index))
        return false;
    if (not controller.ApplyReward(learnNew, index, available, abilityFactory))
        return false;
    visualizer.ShowRankUp(robot.getRank(), names[index], learnNew);

    return true;
}
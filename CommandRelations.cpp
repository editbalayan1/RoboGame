#include "CommandRelations.h"
#include <set>
#include <fstream>

// массив клавиша-команда
void CommandRelations::SetDefault(){
    relations.clear();

    relations['w'] = Command::Up;
    relations['s'] = Command::Down;
    relations['a'] = Command::Left;
    relations['d'] = Command::Right;

    relations['1'] = Command::SelectFirst;
    relations['2'] = Command::SelectSecond;
    relations['3'] = Command::SelectThird;
    relations['4'] = Command::SelectFourth;

    relations['v'] = Command::SwitchDisplayMode;
    relations['k'] = Command::Save;
    relations['l'] = Command::Load;
    relations['q'] = Command::OpenMenu;
}

CommandRelations::CommandRelations(){
    SetDefault();
}

Command CommandRelations::GetCommand(char key) const{
    auto it = relations.find(key);
    if (it == relations.end()) return Command::Invalid;
    return it->second;
}

// название - команда
Command CommandRelations::ParseCommand(const std::string& name) const{
    static const std::map<std::string, Command> commandNames = {
        {"Up", Command::Up},
        {"Down", Command::Down},
        {"Left", Command::Left},
        {"Right", Command::Right},
        {"SelectFirst", Command::SelectFirst},
        {"SelectSecond", Command::SelectSecond},
        {"SelectThird", Command::SelectThird},
        {"SelectFourth", Command::SelectFourth},
        {"SwitchDisplayMode", Command::SwitchDisplayMode},
        {"Save", Command::Save},
        {"Load", Command::Load},
        {"OpenMenu", Command::OpenMenu}
    };
    auto it = commandNames.find(name);
    if (it == commandNames.end()) return Command::Invalid;
    return it->second;
}

bool CommandRelations::ValidateRelations() const{
    if (relations.size() != commandCount) return false;

    std::set<Command> usedCommands;

    for (const auto& relation :relations){
        if (relation.second == Command::Invalid) return false;
        usedCommands.insert(relation.second);
    }
    return usedCommands.size() == relations.size();
}

bool CommandRelations::LoadFromFile(const std::string& filename){
    std::ifstream file(filename);
    relations.clear();

    for (std::size_t i = 0; i < commandCount; ++i){
        std::string name, keyName;
        char key;
        if (!(file >> name >> keyName)) break;
        if (keyName == "ESC") key = '\x1b';
        else if (keyName.size() == 1 && keyName[0] >= '!' && keyName[0] <= '~'){
            key = keyName[0];
        } else break;

        if (relations.find(key) != relations.end()) break;
        relations[key] = ParseCommand(name);
    }

    std::string extra;
    if (!ValidateRelations() || (file >> extra) || file.bad()){
        SetDefault();
        return false;
    }
    return true;
}

std::string CommandRelations::GetKeyName(Command command) const{
    for (const auto& relation : relations){
        if (relation.second == command){
            if (relation.first == '\x1b') return "Esc";
            return std::string(1, relation.first);
        }
    }
    return "?";
}
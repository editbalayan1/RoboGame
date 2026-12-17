#pragma once
#include <map>
#include "Command.h"
#include <string>

class CommandRelations{
    private:
        static constexpr std::size_t commandCount = 12;
        std::map<char, Command> relations;
        void SetDefault();
        Command ParseCommand(const std::string& name) const;
        bool ValidateRelations() const;
    public:
        CommandRelations();
        Command GetCommand(char key) const;
        bool LoadFromFile(const std::string& filename);
        std::string GetKeyName(Command command) const;
};
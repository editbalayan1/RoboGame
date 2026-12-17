#pragma once
#include "CommandRelations.h"
#include <termios.h>

class InputHandler{
    private:
        const CommandRelations& commandRelations;
        void SetTerminalMode(const termios& mode) const;
        char ReadKey() const;

    public:
        InputHandler(const CommandRelations& relations);
        Command ReadCommand() const;
        bool ReadCoordinate(int& value, int digits) const;
};
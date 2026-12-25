#include "InputHandler.h"
#include <stdexcept>
#include <unistd.h>

InputHandler::InputHandler(const CommandRelations& relations)
    :commandRelations(relations){
}

void InputHandler::SetTerminalMode(const termios& mode) const{
    if (tcsetattr(STDIN_FILENO, TCSANOW, &mode) == -1)
        throw std::runtime_error("Не удалось изменить режим терминала");
}

char InputHandler::ReadKey() const{
    termios normal;
    if (tcgetattr(STDIN_FILENO, &normal) == -1)
        throw std::runtime_error("Не удалось получить настройки терминала");

    termios game = normal;
    game.c_lflag &= ~ICANON;
    game.c_lflag &= ~ECHO;
    game.c_cc[VMIN] = 1;
    game.c_cc[VTIME] = 0;
    char key;
    SetTerminalMode(game);
    bool success = read(STDIN_FILENO, &key, 1) == 1;
    SetTerminalMode(normal);

    if (not success) throw std::runtime_error("Ошибка ввода");
    return key;
}

Command InputHandler::ReadCommand() const{
    char key = ReadKey();
    return commandRelations.GetCommand(key);
}

bool InputHandler::ReadCoordinate(int& value, int digits) const{
    value = 0;
    while (digits > 0){
        char key = ReadKey();
        if (key >= '0' and key <= '9'){
            value = value * 10 + (key - '0');
            --digits;
        } else if (commandRelations.GetCommand(key) == Command::OpenMenu){
            return false;
        }
    }

    return true;
}
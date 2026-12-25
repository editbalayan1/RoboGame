#include "Visualizer.h"
#include <iomanip>
#include <iostream>


Visualizer::Visualizer(const CommandRelations& keys)
    :keys(keys){
    if (not settings.IsLoaded())
        ShowError("Ошибка загрузки visual.txt. Установлены стандартные настройки");
}

std::string Visualizer::CellType(const Field& field, Cell& cell, int x, int y, Robot* Robo, bool knowCell, int factoryX, int factoryY){
    if (not IsVisible(field, x, y, Robo)){
        if (knowCell) return "wall";
        return "unknown";
    }
    if (factoryX <= x and x <= factoryX + 1 and
        factoryY <= y and y <= factoryY + 1)
        return "factory";
    if (not cell.getIsPassable()) return "wall";
    if (cell.getHereRobot() == nullptr){
        if (mode == DisplayMode::StatusCells and
            not cell.getStatuses().empty())
            return "status";

        return "empty";
    }
    if (cell.getHereRobot()->getType() == RobotType::player)
        return "player";
    if (cell.getHereRobot()->getType() == RobotType::ally)
        return "ally";
    return "enemy";
}

bool Visualizer::IsVisible(const Field& field, int x, int y, Robot* robo) const{
    return field.IsInRadius(robo->getX(), robo->getY(), x, y, robo->getVisibility());
}


void Visualizer::Draw(Field& field, Robot* Robo,const KnownCells& knownCells, int factoryX, int factoryY){
    for(int i = 0; i < field.getWidth(); ++i)
        std::cout << std::setw(7) << i;

    std::cout << '\n';
    for (int y = 0; y < field.getLength(); ++y){
        std::cout << std::setw(2) << y << '|';
        for (int x = 0; x < field.getWidth(); ++x){
            Cell& cell = field.getCell(x, y);
            std::string type = CellType(field, cell, x, y, Robo,knownCells.IsKnown(x, y), factoryX, factoryY);
            const CellStyle& style = settings.GetStyle(mode, type);
            std::cout << GetHighlight(cell, type, IsVisible(field, x, y, Robo)) << style.color << std::setw(6) << style.symbol << resetColor << "|";
        }
        std::cout << "\n";
        std::cout << std::string(field.getWidth() * 7, '-') << "\n";
    }
    std::cout << "Здоровье " << Robo->getHealth() << "/" << Robo->getMaxHealth() << "\n";
    std::cout << "Энергия " << Robo->getEnergy() << "/" << Robo->getMaxEnergy() << "\n";
    std::cout << "Опыт " << Robo->getExperience() << "\n";
    std::cout << "Ранг " << Robo->getRank() << "\n";

    std::cout << "Статусы: ";
    if (Robo->getStatusCount() == 0) std::cout << "нет";
    for (int i = 0; i < Robo->getStatusCount(); ++i){
        if (i > 0) std::cout << ", ";
        std::cout << Robo->getStatusName(i) << " (" << Robo->getStatusPower(i) << ")";
    }
    std::cout << "\n";
}

void Visualizer::DrawAbilityMenu(const Robot& robot) const{
    std::cout << "\nСпособности:\n";
    for (int i = 0; i < robot.getAbilityCount(); ++i){
        std::cout << GetChoiceKey(i) << ". " << robot.getAbilityName(i)
                  << " (" << robot.getAbilityEnergyCost(i) << " энергии нужно)\n";
    }
    std::cout << "\nРежим отображения — " << GetModeName() << "\n";
    std::cout << "\nУправление\n";
    std::cout << keys.GetKeyName(Command::Up) << " — вверх, "
              << keys.GetKeyName(Command::Down) << " — вниз, "
              << keys.GetKeyName(Command::Left) << " — влево, "
              << keys.GetKeyName(Command::Right) << " — вправо\n";
    std::cout << keys.GetKeyName(Command::SwitchDisplayMode) << " — сменить режим отображения\n";
    std::cout << keys.GetKeyName(Command::Save) << " — сохранить игру\n";
    std::cout << keys.GetKeyName(Command::Load) << " — загрузить игру\n";
    std::cout << keys.GetKeyName(Command::OpenMenu) << " — выйти в главное меню\n\n";
}

void Visualizer::DrawStartAbilityMenu(const std::vector<std::string>& names) const{
    std::cout << "Выберите стартовую способность\n";
    DrawAbilityNames(names);
}

void Visualizer::SwitchDisplayMode(){
    mode = static_cast<DisplayMode>((static_cast<int>(mode) + 1) % displayModeCount);
}

std::string Visualizer::GetModeName() const{
    switch (mode){
        case DisplayMode::Standard: return "стандартный";
        case DisplayMode::Enemies: return "подсветка врагов";
        case DisplayMode::Impassable: return "подсветка непроходимых клеток";
        case DisplayMode::StatusCells: return "подсветка клеток со статусами";
    }
    return "";
}

std::string Visualizer::GetHighlight(const Cell& cell, const std::string& type, bool isVisible) const{
    if (mode == DisplayMode::Enemies and type == "enemy")
        return highlightColor;
    if (mode == DisplayMode::Impassable and type == "wall")
        return highlightColor;
    if (mode == DisplayMode::StatusCells and isVisible and not cell.getStatuses().empty())
        return highlightColor;
    return "";
}

void Visualizer::DrawCoordinatePrompt(char axis, int digits) const{
    std::cout << "Введите координату " << axis;
    if (digits == 2) std::cout << " (однозначное число вводите в виде '04')";
    std::cout << "\n" << std::flush;
}

void Visualizer::ShowAbilityResult(bool success) const{
    if (success) std::cout << "Способность применена\n";
    else std::cout << "Способность не сработала\n";
}

void Visualizer::ShowGameResult(bool victory) const{
    if (victory) std::cout << "ПОБЕДА!\n";
    else std::cout << "Поражение.\n";
}

void Visualizer::DrawAbilityNames(const std::vector<std::string>& names) const{
    for (int i = 0; i < static_cast<int>(names.size()); ++i){
        std::cout << GetChoiceKey(i) << ". " << names[i] << "\n";
    }
}

void Visualizer::DrawRewardMenu(bool canLearnNew) const{
    std::cout << "Выберите награду за повышение ранга\n";
    std::cout << GetChoiceKey(0) << " Улучшить способность\n";
    if (canLearnNew)
        std::cout << GetChoiceKey(1) << " Изучить новую способность\n";
}

void Visualizer::DrawRankAbilityMenu(const std::vector<std::string>& names, bool learnNew) const{
    if (learnNew) std::cout << "Выберите какую способность изучить\n";
    else std::cout << "Выберите какую способность улучшить\n";
    DrawAbilityNames(names);
}

void Visualizer::ShowRankUp(int rank, const std::string& name, bool learnNew) const{
    std::cout << "У вас повышение ранга!! РАНГ — " << rank << "\n";

    if (learnNew) std::cout << "Изучена способность " << name << "\n";
    else std::cout << "Улучшена способность " << name << "\n";
}

void Visualizer::ShowDefaultControls() const{
    std::cout << "Ошибка загрузки настроек управления. Установлено стандартное управление.\n";
}

void Visualizer::DrawMainMenu() const{
    std::cout << "\nГлавное меню\n";
    std::cout << GetChoiceKey(0) << " Новая игра\n";
    std::cout << GetChoiceKey(1) << " Загрузить игру\n";
    std::cout << GetChoiceKey(2) << " Выход\n";
}

void Visualizer::DrawGameModeMenu() const{
    std::cout << "\nВыберите режим игры\n";
    std::cout << GetChoiceKey(0) << " Фиксированные уровни\n";
    std::cout << GetChoiceKey(1) << " Случайные уровни\n";
    std::cout << GetChoiceKey(2) << " Бесконечный режим\n";
    std::cout << keys.GetKeyName(Command::OpenMenu) << " — вернуться в главное меню\n";
}

void Visualizer::ShowSaveResult(bool saved) const{
    if (saved) std::cout << "Игра сохранена\n";
    else std::cout << "Не удалось сохранить игру\n";
}

void Visualizer::ShowError(const std::string& message) const{
    std::cout << "Ошибка " << message << "\n";
}

std::string Visualizer::GetChoiceKey(int index) const{
    const Command choices[] = {
        Command::SelectFirst,
        Command::SelectSecond,
        Command::SelectThird,
        Command::SelectFourth
    };

    if (index < 0 or index >= 4) return "?";
    return keys.GetKeyName(choices[index]);
}
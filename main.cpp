#include "MainMenu.h"
#include "Visualizer.h"
#include "CommandRelations.h"
#include "InputHandler.h"

int main(){
    CommandRelations relations;
    Visualizer visualizer(relations);

    if (not relations.LoadFromFile("controls.txt"))
        visualizer.ShowDefaultControls();

    InputHandler inputHandler(relations);
    MainMenu menu(visualizer, inputHandler);
    menu.Run();
    return 0;
}
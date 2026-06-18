#include <windows.h>
#include "GameWorld.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    GameWorld game;
    game.run();

    return 0;
}

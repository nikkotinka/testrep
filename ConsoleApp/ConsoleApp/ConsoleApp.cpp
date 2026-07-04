#include <iostream>
#include "GameManager.h"

unsigned int UI::score = 0;

int main()
{
    GameManager tetris;
    tetris.GameLoop();
    return 0;
}


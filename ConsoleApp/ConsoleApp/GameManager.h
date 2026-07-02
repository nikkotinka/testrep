#pragma once
#include "UI.h"
#include "gamefield.h"
class GameManager
{
private:
	GameField gamefield;
public:

	void GameLoop()
	{
		while (1)
		{
			gamefield.FallingBlock();
			gamefield.DeleteLastRow();
		}
	}

};


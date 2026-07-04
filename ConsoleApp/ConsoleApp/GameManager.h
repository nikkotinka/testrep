#pragma once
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


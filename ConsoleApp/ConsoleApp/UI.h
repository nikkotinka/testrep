#pragma once
#include <iostream>
#include <conio.h>
#include "Utilites.h"
class UI
{
private:
	static unsigned int score;
public:
	static void ShowScore()
	{
		std::cout << std::endl
			<< "Score: " << score << std::endl;
	}
	static void AddScore(int deletedRows)
	{
		switch (deletedRows)
		{
		case 1:
			score += 40;
			break;
		case 2:
			score += 100;
			break;
		case 3:
			score += 300;
			break;
		case 4:
			score += 1200;
			break;
		default:
			break;
		}

	}
	static Key InPut()
	{
		char inp;
		inp = _getch();
		switch (inp)
		{
		case 'w':
			return up;
		case 'a':
			return left;
		case 's':
			return down;
		case 'd':
			return right;
		case 'q':
			return turn;
		default:
			return err;

		}
	}
};
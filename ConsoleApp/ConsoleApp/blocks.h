#pragma once
#include <vector>
#include <iostream>
#include <random>
class Blocks
{
private:
	std::vector <std::vector <int>> square;
	std::vector <std::vector <int>> stick;
	std::vector <std::vector <int>> corner;
	std::vector <std::vector <int>> snake;
	const int higthSquare = 2;
	const int weidthSquare = 2;
	const int higthStick = 4;
	const int weidthStick = 1;
	const int higthCorner = 3;
	const int weidthCorner = 2;
	const int higthSnake = 2;
	const int weidthSnake = 3;
public:
	std::vector <std::vector< int >> nowBlock;
	int higthNowBlock;
	int weidthNowBlock;
	Blocks()
	{
		for (int i = 0; i < higthSquare; ++i)
		{
			square.push_back(std::vector <int>());
			for (int j = 0; j < weidthSquare; ++j)
			{
				square[i].push_back(1);
			}
		}

		for (int i = 0; i < higthStick; ++i)
		{
			stick.push_back(std::vector <int>());
			for (int j = 0; j < weidthStick; ++j)
			{
				stick[i].push_back(1);
			}
		}
		for (int i = 0; i < higthCorner; ++i)
		{
			corner.push_back(std::vector <int>());
			if (i < 2)
			{
				corner[i].push_back(1);
				corner[i].push_back(0);

			}
			else
			{
				corner[i].push_back(1);
				corner[i].push_back(1);
			}
		}
		for (int i = 0; i < higthSnake; ++i)
		{
			snake.push_back(std::vector <int>());
			if (i < 1)
			{
				snake[i].push_back(1);
				snake[i].push_back(1);
				snake[i].push_back(0);

			}
			else
			{
				snake[i].push_back(0);
				snake[i].push_back(1);
				snake[i].push_back(1);
			}
		}
		
	}
	void Show()
	{
		for (int i = 0; i < higthSquare; ++i)
		{
			for (int j = 0; j < weidthSquare; ++j)
			{
				std::cout << square[i][j];
			}
			std::cout << std::endl;
		}
		std::cout << std::endl;
		for (int i = 0; i < higthStick; ++i)
		{
			for (int j = 0; j < weidthStick; ++j)
			{
				std::cout << stick[i][j];
			}
			std::cout << std::endl;
		}
		std::cout << std::endl;
		for (int i = 0; i < higthCorner; ++i)
		{
			for (int j = 0; j < weidthCorner; ++j)
			{
				std::cout << corner[i][j];
			}
			std::cout << std::endl;
		}
		std::cout << std::endl;
		for (int i = 0; i < higthSnake; ++i)
		{
			for (int j = 0; j < weidthSnake; ++j)
			{
				std::cout << snake[i][j];
			}
			std::cout << std::endl;
		}
		std::cout << std::endl;
	}
	void ChoiseNowBlock()
	{
		std::random_device rd;
		std::mt19937 gen(rd());

		std::uniform_int_distribution<> dist(1, 4);

		int choisBlock = dist(gen);
		nowBlock.clear();
		switch (choisBlock)
		{
		case 1:
			higthNowBlock = higthSquare;
			weidthNowBlock = weidthSquare;
			nowBlock = square;
			return;
		case 2:
			higthNowBlock = higthStick;
			weidthNowBlock = weidthStick;
			nowBlock = stick;
			return;
		case 3:
			higthNowBlock = higthCorner;
			weidthNowBlock = weidthCorner;
			nowBlock = corner;
			return;
		case 4:
			higthNowBlock = higthSnake;
			weidthNowBlock = weidthSnake;
			nowBlock = snake;
			return;
		default:
			higthNowBlock = higthSquare;
			weidthNowBlock = weidthSquare;
			nowBlock = square;
			return;
		}
	}
	std::vector <std::vector <int>> TurnBlock()
	{
		int tempHigthNowBlock = weidthNowBlock;
		int tempWeidthNowBlock = higthNowBlock;

		std::vector <std::vector <int>> result;
		int iBlock = 0;
		for (int i = 0; i < tempHigthNowBlock; ++i, iBlock++)
		{
			int jBlock = 0;
			result.push_back(std::vector <int>());
			for (int j = 0; j < tempWeidthNowBlock; j++, jBlock++)
			{
				result[i].push_back(nowBlock[jBlock][iBlock]);
			}
		}

		return result;
	}
};


#pragma once
#include <vector>
#include <utility>
#include <iostream>
#include <random>
class Blocks
{
private:
	std::vector <std::vector <int>> square;
	std::vector <std::vector <int>> stick;
	std::vector <std::vector <int>> corner;
	std::vector <std::vector <int>> snake;
	std::pair <const int, const int> sizeSquare = {2, 2};
	std::pair <const int, const int> sizeStick= {4, 1};
	const int higthCorner = 3;
	const int higthSnake = 2;
public:
	std::vector <std::vector< int >> nowBlock;
	Blocks()
	{
		for (int i = 0; i < sizeSquare.first; ++i)
		{
			square.push_back(std::vector <int>());
			for (int j = 0; j < sizeSquare.second; ++j)
			{
				square[i].push_back(1);
			}
		}

		for (int i = 0; i < sizeStick.first; ++i)
		{
			stick.push_back(std::vector <int>());
			for (int j = 0; j < sizeStick.second; ++j)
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
			nowBlock = square;
			return;
		case 2:
			nowBlock = stick;
			return;
		case 3:
			nowBlock = corner;
			return;
		case 4:
			nowBlock = snake;
			return;
		default:
			nowBlock = square;
			return;
		}
	}
	int GetHigthNowBlock()
	{
		return nowBlock.size();
	}
	int GetWeidthNowBlock()
	{
		return nowBlock[0].size();
	}
	std::vector <std::vector <int>> TurnBlock()
	{
		std::pair <int, int> tempSizeNowBlock = { GetWeidthNowBlock(), GetHigthNowBlock() };

		std::vector <std::vector <int>> result;
		int jBlock = 0;

		for (int i = 0; i < tempSizeNowBlock.first; ++i, jBlock++)
		{
			int iBlock = GetHigthNowBlock() - 1;
			result.push_back(std::vector <int>());
			for (int j = 0; j < tempSizeNowBlock.second; j++, iBlock--)
			{
				result[i].push_back(nowBlock[iBlock][jBlock]);
			}
		}

		return result;
	}
};


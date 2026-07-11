#pragma once
#include <vector>
#include <iostream>
#include "UI.h"
#include "blocks.h"
#include "Utilites.h"
class GameField
{
private:
	std::vector <std::vector <int>> field;
	std::pair <const int, const int> sizeField = { 20, 15 };

	Blocks block;
public :
	void Show(std::pair <int, int> nowBlockPozition)
	{
		int i = 0;
		int iBlock = 0;
		for (i; i < sizeField.first; ++i)
		{
			int j = 0;
			int jBlock = 0;
			if (i >= nowBlockPozition.first && i < nowBlockPozition.first + block.GetHigthNowBlock())
			{
				
					for (j; j < nowBlockPozition.second; ++j)
					{
						std::cout << field[i][j];
					}
					for (j; j < nowBlockPozition.second + block.GetWeidthNowBlock(); ++j,++jBlock)
					{
						if (block.nowBlock[iBlock][jBlock] == 1)
						{
							std::cout << block.nowBlock[iBlock][jBlock];
						}
						else
						{
							std::cout << field[i][j];
						}
					}
					for (j; j < sizeField.second; ++j)
					{
						std::cout << field[i][j];
					}
					iBlock++;

				
			}
			else
			{
				for (j; j < sizeField.second; ++j)
				{
					std::cout << field[i][j];
				}

			}
			std::cout << std::endl;

		}
	}
	GameField()
	{
		for(int i = 0; i < sizeField.first; ++i)
		{
			field.push_back(std::vector <int>());
			for (int j = 0; j < sizeField.second; ++j)
			{
				field[i].push_back(0);
			}
		}
	}
	void FallingBlock()
	{
		block.ChoiseNowBlock();
		std::pair <int, int> nowBlockPozition = { 0, 6 };
		do
		{
			system("cls");
			Show(nowBlockPozition);
			UI::ShowScore();
			Key ink = UI::InPut();
			//std::cout << ink << std::endl;
			switch (ink)
			{
			case turn:
			{
				TryTurn(nowBlockPozition);
				break;
			}
			case down:
			{
				nowBlockPozition.first++;
				break;
			}
			case left:
			{
				TryGoLeft(nowBlockPozition);
				break;
			}
			case right:
			{
				TryGoRight(nowBlockPozition);
				break;
			}
			default:
				break;
			}
		} while (Validate(nowBlockPozition.first + 1, nowBlockPozition.second, block.nowBlock ));
		SaveField(nowBlockPozition);
	}
	void TryGoRight(std::pair <int, int>& nowBlockPozition)
	{
		if (Validate(nowBlockPozition.first, nowBlockPozition.second + 1, block.nowBlock))
		{
			nowBlockPozition.second += 1;
		}
	}
	void TryGoLeft(std::pair <int, int>& nowBlockPozition)
	{
		if (Validate(nowBlockPozition.first, nowBlockPozition.second - 1, block.nowBlock))
		{
			nowBlockPozition.second -= 1;
		}
	}
	void TryTurn(std::pair <int, int>& nowBlockPozition)
	{
		auto res = block.TurnBlock();
		if (Validate(nowBlockPozition.first, nowBlockPozition.second, res))
		{
			block.nowBlock.clear();
			block.nowBlock = res;
		}
	}
	bool Validate(int nowBlockStartI, int nowBlockStartJ, std::vector <std::vector<int>> thatBlock)
	{
		if (nowBlockStartI + thatBlock.size() > sizeField.first)
			return false;
		if (nowBlockStartJ + thatBlock[0].size() > sizeField.second)
			return false;
		if (nowBlockStartJ < 0)
			return false;
		if (nowBlockStartI < 0)
			return false;
		for (int i = 0; i < thatBlock.size(); ++i)
		{
			for (int j = 0; j < thatBlock[0].size(); j++)
			{
				if (thatBlock[i][j] == 1 && field[nowBlockStartI + i][nowBlockStartJ + j] == 1)
				{
					return false;
				}
			}
		}
		return true;
	}
	void SaveField(std::pair <int, int>& nowBlockPozition)
	{
		for (int i = 0; i < block.GetHigthNowBlock(); ++i)
		{
			for (int j = 0; j < block.GetWeidthNowBlock(); ++j)
			{
				if (block.nowBlock[i][j] == 1)
				{
					field[nowBlockPozition.first + i][nowBlockPozition.second + j] = block.nowBlock[i][j];
				}
			}
		}
	}
	void DeleteLastRow()
	{
		int countDeleteRow = 0;
		for (int i = sizeField.first - 1; i >= 0; i--)
		{
			bool allOne = true;
			for (int j = 0; j < sizeField.second; j++)
			{
				if (field[i][j] == 0)
				{
					allOne = false;
					break;
				}
			}
			if (allOne)
			{
				countDeleteRow++;
				for (int k = i; k >= 1; k--)
				{
					for (int j = 0; j < sizeField.second; j++)
					{
						field[k][j] = field[k - 1][j];
					}

				}
				for (int j = 0; j < sizeField.second; j++)
				{
					field[0][j] = 0;
				}
				i++;
			}
		}
		UI::AddScore(countDeleteRow);
	}
};	


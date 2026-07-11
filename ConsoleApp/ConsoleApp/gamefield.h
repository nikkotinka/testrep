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
	const int higth = 20;
	const int weidth = 15;

	Blocks block;
public :
	void Show(int nowBlockStartI, int nowBlockStartJ)
	{
		int i = 0;
		int iBlock = 0;
		for (i; i < higth; ++i)
		{
			int j = 0;
			int jBlock = 0;
			if (i >= nowBlockStartI && i < nowBlockStartI + block.GetHigthNowBlock())
			{
				
					for (j; j < nowBlockStartJ; ++j)
					{
						std::cout << field[i][j];
					}
					for (j; j < nowBlockStartJ + block.GetWeidthNowBlock(); ++j,++jBlock)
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
					for (j; j < weidth; ++j)
					{
						std::cout << field[i][j];
					}
					iBlock++;

				
			}
			else
			{
				for (j; j < weidth; ++j)
				{
					std::cout << field[i][j];
				}

			}
			std::cout << std::endl;

		}
	}
	GameField()
	{
		for(int i = 0; i < higth; ++i)
		{
			field.push_back(std::vector <int>());
			for (int j = 0; j < weidth; ++j)
			{
				field[i].push_back(0);
			}
		}
	}
	void FallingBlock()
	{
		block.ChoiseNowBlock();
		int nowBlockStartI = 0;
		int nowBlockStartJ = 4;
		do
		{
			system("cls");
			Show(nowBlockStartI, nowBlockStartJ);
			UI::ShowScore();
			Key ink = UI::InPut();
			//std::cout << ink << std::endl;
			switch (ink)
			{
			case turn:
			{
				TryTurn(nowBlockStartI, nowBlockStartJ);
				break;
			}
			case down:
			{
				nowBlockStartI++;
				break;
			}
			case left:
			{
				TryGoLeft(nowBlockStartI, nowBlockStartJ);
				break;
			}
			case right:
			{
				TryGoRight(nowBlockStartI, nowBlockStartJ);
				break;
			}
			default:
				break;
			}
		} while (IsNowFalling(nowBlockStartI, nowBlockStartJ));
		SaveField(nowBlockStartI, nowBlockStartJ);
	}
	void TryGoRight(int& nowBlockStartI, int& nowBlockStartJ)
	{
		if (Validate(nowBlockStartI, nowBlockStartJ + 1, block.nowBlock))
		{
			nowBlockStartJ += 1;
		}
	}
	void TryGoLeft(int& nowBlockStartI, int& nowBlockStartJ)
	{
		if (Validate(nowBlockStartI, nowBlockStartJ - 1, block.nowBlock))
		{
			nowBlockStartJ -= 1;
		}
	}
	bool IsNowFalling(int nowBlockStartI, int nowBlockStartJ)
	{
		if ((nowBlockStartI + block.GetHigthNowBlock()) == higth)
			return false;
		for (int j = 0; j < block.GetWeidthNowBlock(); ++j)
		{
			int i = 0;
			bool findFirstOne = false;
			for (i; i < block.GetHigthNowBlock(); ++i)
			{
				if (block.nowBlock[i][j] == 1)
				{
					findFirstOne = true;
				}
				if (block.nowBlock[i][j] == 0 && findFirstOne)
				{
					break;
				}
			}

			if (field[nowBlockStartI + i][nowBlockStartJ + j] == 1)
			{
				return false;
			}

		}

		return true;
	}
	void TryTurn(int nowBlockStartI, int nowBlockStartJ)
	{
		auto res = block.TurnBlock();
		if (Validate(nowBlockStartI, nowBlockStartJ, res))
		{
			block.nowBlock.clear();
			block.nowBlock = res;
		}
	}
	bool Validate(int nowBlockStartI, int nowBlockStartJ, std::vector <std::vector<int>> thatBlock)
	{
		if (nowBlockStartI + thatBlock.size() > higth)
			return false;
		if (nowBlockStartJ + thatBlock[0].size() > weidth)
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
	void SaveField(int nowBlockStartI, int nowBlockStartJ)
	{
		for (int i = 0; i < block.GetHigthNowBlock(); ++i)
		{
			for (int j = 0; j < block.GetWeidthNowBlock(); ++j)
			{
				if (block.nowBlock[i][j] == 1)
				{
					field[nowBlockStartI + i][nowBlockStartJ + j] = block.nowBlock[i][j];
				}
			}
		}
	}
	void DeleteLastRow()
	{
		int countDeleteRow = 0;
		for (int i = higth - 1; i >= 0; i--)
		{
			bool allOne = true;
			for (int j = 0; j < weidth; j++)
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
					for (int j = 0; j < weidth; j++)
					{
						field[k][j] = field[k - 1][j];
					}

				}
				for (int j = 0; j < weidth; j++)
				{
					field[0][j] = 0;
				}
				i++;
			}
		}
		UI::AddScore(countDeleteRow);
	}
};	


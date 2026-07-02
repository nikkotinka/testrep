#pragma once
#include <iostream>
#include <conio.h>
#include "Utilites.h"
class UI
{
public:
	static void OutPut()
	{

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
		default:
			return err;

		}
	}
};


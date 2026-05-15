#include <iostream>
#include <stdio.h>
#include "graphics.h"
#pragma comment(lib,"graphics.lib")
using namespace std;

int x = 540;
int y = 540;

void error(int r) 
{
	if (x > (1080 + r))
		x = -r;
	if (x < (- r))
		x = 1080 + r;
	if (y > (1080 + r))
		y = -r;
	if (y < (-r))
		y = 1080 + r;
}

void pomicanje(char str) 
{
	if (str == 'd')
		x += 5;
	else if (str == 'w')
		y -= 5;
	else if (str == 'a')
		x -= 5;
	else if (str == 's')
		y += 5;
}

char animacija(int sangle, int eangle, char str)
{
	int r = 1080 / 18;
	bool promjena = false;
	cleardevice();
	while (!promjena) 
	{
		for (int i = 0; i < 45; i++)
		{
			error(r);
			cleardevice();
			pomicanje(str);
			setfillstyle(SOLID_FILL, YELLOW);
			pieslice((x), (y), sangle, eangle, r);
			sangle--;
			eangle++;
			delay(1);
			if (kbhit()) {
				promjena = true;
				break;
			}
		}
		if (promjena)
			break;
		for (int i = 0; i < 45; i++)
		{
			error(r);
			cleardevice();
			pomicanje(str);
			setbkcolor(BLACK);
			cleardevice();
			setfillstyle(SOLID_FILL, YELLOW);
			pieslice((x), (y), sangle, eangle, r);
			sangle++;
			eangle--;
			delay(1);
			if (kbhit()){
				promjena = true;
				break;
			}
		}
	}
	return getch();
}

int main()
{
	int sangle = 45;
	int eangle = -45;
	char str = 'd';

	initwindow(1080, 1080, "Pacman");

	while (1) {
		char s = animacija(sangle, eangle, str);
		if (s=='w')
		{
			sangle = 135;
			eangle = 45;
			str = 'w';
		}
		if (s == 'a')
		{
			sangle = 225;
			eangle = 135;
			str = 'a';
		}
		if (s == 's')
		{
			sangle = 315;
			eangle = 225;
			str = 's';
		}
		if (s == 'd')
		{
			sangle = 45;
			eangle = 315;
			str = 'd';
		}
	}



	getch();
	closegraph();
}

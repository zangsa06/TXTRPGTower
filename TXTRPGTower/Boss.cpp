#include "Boss.h"
#include <cstdio>
#include <cstdlib>

Boss::Boss(std::string name, int floor, MonsterType type)
	: Monster(name, floor, type)
{
	MaxHP *= 2;
	HP = MaxHP;
	Attack += 10;
	Defense += 5;
	DropExp *= 3;
	DropSoul *= 3;
}

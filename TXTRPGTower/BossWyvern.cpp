#include "BossWyvern.h"
#include <iostream>
#include <cstdlib>
#include <time.h>

BossWyvern::BossWyvern()
	: Monster("비룡", 400, 20, 8), Skill(false)
{
	srand((unsigned int)time(0));
}

void BossWyvern::TakeTurn(Player& p)
{
	if (HP < MaxHP / 2 && !Skill)
	{
		std::cout << Name << "의 다음 공격이 강력한 피해를 입힙니다.\n";
		Skill = true;
		p.TakeDamage(p.GetHP());
	}
	else
	{
		std::cout << Name << "이 공격합니다\n";
		p.TakeDamage(Attack);
	}
}

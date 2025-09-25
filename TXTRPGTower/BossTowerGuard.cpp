#include "BossTowerGuard.h"
#include <iostream>

BossTowerGuard::BossTowerGuard()
	: Monster("타워가드", 300, 15, 10), Skill(false)
{
}

void BossTowerGuard::TakeTurn(Player& p)
{
	if (HP < MaxHP / 2 && !Skill)
	{ 
		Defense += 10;
		Skill = true;
		std::cout << Name << "가 방어력을 강화했습니다\n";
	}
	std::cout << Name << "가 공격합니다\n";
	p.TakeDamage(Attack);
}

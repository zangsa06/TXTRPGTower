#include "BossFireGiant.h"
#include <iostream>

BossFireGiant::BossFireGiant()
	: Monster("불의 거인", 500, 25, 15)
{
}

void BossFireGiant::TakeTurn(Player& p)
{
	std::cout << Name << "이 공격합니다.\n";
	p.TakeDamage(Attack);
}

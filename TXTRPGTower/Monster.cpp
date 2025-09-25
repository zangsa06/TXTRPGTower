#include "Monster.h"
#include "Player.h"
#include "BossDarkSword.h"
#include "BossFireGiant.h"
#include "BossTowerGuard.h"
#include "BossTowerLord.h"
#include "BossWyvern.h"
#include <iostream>

Monster::Monster(std::string name, int hp, int attack, int defense)
	: Name(name), MaxHP(hp), HP(hp), Attack(attack), Defense(defense), HealBan(false)
{
}

void Monster::TakeTurn(Player& p)
{
	std::cout << Name << "(이)가 공격합니다.\n";
	p.TakeDamage(Attack);
}

void Monster::TakeDamage(int Damage)
{
	int final = Damage - Defense;
	if (final < 0)
	{
		final = 0;
	}
	HP -= final;
	if (HP < 0)
	{
		HP = 0;
	}
	std::cout << Name << "(이)가 " << final << "의 피해를 입었습니다.(현재 체력 : " << HP << ")\n";
}

void Monster::SetHealBan(bool state)
{
	HealBan = state;
}



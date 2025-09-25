#include "BossTowerLord.h"
#include <iostream>
#include <cstdlib>
#include <time.h>

BossTowerLord::BossTowerLord()
	: Monster("타워로드", 600, 25, 15), Recover(false)
{
	srand((unsigned int)time(0));
}

void BossTowerLord::TakeTurn(Player& p)
{
	int Possib = rand() % 100;
	if (Possib < 30 && !Recover)
	{
		int Heal = static_cast<int>((MaxHP * 15) / 100);
		if (HealBan)
		{
			static_cast<int>(Heal /= 2);
		}
		HP += Heal;
		if (HP > MaxHP)
		{
			HP = MaxHP;
		}
		std::cout << Name << "이 회복 패턴을 사용합니다.\n체력 " << Heal << "회복\n";
		Recover = true;
	}
	else
	{
		Recover = false;
		std::cout << Name << "이 공격합니다.\n";
		p.TakeDamage(Attack);
	}
}

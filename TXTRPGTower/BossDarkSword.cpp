#include "BossDarkSword.h"
#include <iostream>

BossDarkSword::BossDarkSword()
	: Monster("흑검", 450, 18, 12), DotDamage(5)
{
}

void BossDarkSword::TakeTurn(Player& p)
{
	std::cout << Name << "이 공격합니다.(지속 데미지 적용)\n";
	p.TakeDamage(Attack + DotDamage);
}

#pragma once
#include "Monster.h"
#include "Player.h"

class BossDarkSword : public Monster
{
public:
	BossDarkSword();
	void TakeTurn(Player& p) override;
	bool IsBoss()
	{
		return true;
	}
private:
	int DotDamage;
};


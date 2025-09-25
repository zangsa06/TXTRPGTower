#pragma once
#include "Monster.h"
#include "Player.h"

class BossFireGiant : public Monster
{
public:
	BossFireGiant();
	void TakeTurn(Player& p) override;
	bool IsBoss()
	{
		return true;
	}
};


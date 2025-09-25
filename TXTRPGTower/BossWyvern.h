#pragma once
#include "Monster.h"
#include "Player.h"

class BossWyvern : public Monster
{
public:
	BossWyvern();
	void TakeTurn(Player& p) override;
	bool IsBoss()
	{
		return true;
	}

private:
	bool Skill;
};


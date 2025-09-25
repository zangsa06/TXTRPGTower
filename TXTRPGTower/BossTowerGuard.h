#pragma once
#include "Monster.h"
#include "Player.h"

class BossTowerGuard : public Monster
{
public:
	BossTowerGuard();
	void TakeTurn(Player& p) override;
	bool IsBoss()
	{
		return true;
	}

private:
	bool Skill;
};


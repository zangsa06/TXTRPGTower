#pragma once
#include "Monster.h"
#include "Player.h"

class BossTowerLord : public Monster
{
public:
	BossTowerLord();
	void TakeTurn(Player& p) override;
	bool IsBoss()
	{
		return true;
	}

private:
	bool Recover;
};


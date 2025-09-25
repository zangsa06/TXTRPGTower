#pragma once
#include "Player.h"
#include "Monster.h"
#include "TXTRPG.h"
#include "Wolf.h"
#include "Giant.h"
#include "Knight.h"
#include <vector>

class GameManager
{
public:
	GameManager();
	void Run();
	std::string AccessoryName(AccessoryType a);


private:
	Player player;
	int floor;

	Monster* CreateMonster(int floor);
	void BossEnter(Monster* Boss);
	void ChooseWeapon(Monster* m);
	bool Battle(Monster* m);
	void ChooseAccessory();
};

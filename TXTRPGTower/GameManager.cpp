#include "GameManager.h"
#include "Player.h"
#include <iostream>
#include <cstdlib>
#include <time.h>
#include "BossTowerGuard.h"
#include "BossWyvern.h"
#include "BossFireGiant.h"
#include "BossDarkSword.h"
#include "BossTowerLord.h"

GameManager::GameManager() : floor(1)
{
	srand((unsigned)time(0));
}



Monster* GameManager::CreateMonster(int floor)
{
	if (floor == 10)
	{
		return new BossTowerGuard();
	}
	else if (floor == 20)
	{
		return new BossWyvern();
	}
	else if (floor == 30)
	{
		return new BossFireGiant();
	}
	else if (floor == 40)
	{
		return new BossDarkSword();
	}
	else if (floor == 50)
	{
		return new BossTowerLord();
	}

	int type = rand() % 3;
	if (type == 0)
	{
		return new Wolf(floor);
	}
	else if (type == 1)
	{
		return new Giant(floor);
	}
	else
	{
		return new Knight(floor);
	}
}

void GameManager::BossEnter(Monster* Boss)
{
	std::cout << "=====보스가 등장합니다.=====\n" << Boss->GetName() << "\n[체력 : " << Boss->GetHP() << " | 공격 : " << Boss->GetAttack() << " | 방어 : " << Boss->GetDefense() << "]\n전투를 준비하세요\n";
}

void GameManager::Run()
{
	while (floor <= 50 && player.IsAlive())
	{
		std::cout << "\n----- " << floor << "층 -----\n";
		Monster* m = CreateMonster(floor);

		if (floor % 10 == 0)
		{
			BossEnter(m);
		}

		bool clear = Battle(m);
		delete m;

		if (clear)
		{
			floor++;
		}
		else if (!player.IsAlive())
			break;

		if (floor == 10)
		{
			player.GetAccessory(Guard);
		}
		else if (floor == 20)
		{
			player.GetAccessory(Flame);
		}
		else if (floor == 30)
		{
			player.GetAccessory(Heart);
		}
		else if (floor == 40)
		{
			player.GetAccessory(Claw);
		}
	}
	if (player.IsAlive())
	{
		printf("타워를 정복했습니다\n");
	}
	else
	{
		printf("게임 오버\n");
	}
}

void GameManager::ChooseWeapon(Monster* m)
{
	while (true)
	{
		printf("무기를 선택하세요.\n[ 1.검 | 2.창 | 3.활 | 4.장신구선택 ]\n");
		int Choice;
		std::cin >> Choice;
		if (Choice >= 1 && Choice <= 3)
		{
			player.GetWeapon();
			break;
		}
		else if (Choice == 4)
		{
			ChooseAccessory();
		}
		else
		{
			printf("잘못된 입력입니다.\n");
		}
	}
}

bool GameManager::Battle(Monster* m)
{
	player.ShowStatus();
	player.OnNewBattleReset();
	std::cout << m->GetName() << "\n체력 : " << m->GetHP() << "\n";
	ChooseWeapon(m);
	while (m->IsAlive() && player.IsAlive())
	{
		std::cout << m->GetName() << "\n체력 : " << m->GetHP() << "\n[ 1. 공격 2. 차징 3. 회복 4. 도망 ]\n";
		int Choice;
		std::cin >> Choice;
		player.ChooseSkill(Choice, m, floor);

		if (m->IsAlive())
		{
			m->TakeTurn(player);
		}
	}
	if (player.IsAlive())
	{
		std::cout << m->GetName() << "(을)를 처치하였습니다.\n";
		player.WeaponReset();
		player.AddSoul(10);
		player.AddExp(20);
		return true;
	}
	return false;
}

void GameManager::ChooseAccessory()
{
	const auto& a = player.GetOwn();
	if (a.empty())
	{
		printf("보유한 장신구가 없습니다.\n");
		return;
	}
	printf("장착할 장신구를 선택하세요 : \n");
	for (int i = 0; i < a.size(); i++)
	{
		std::cout << (i + 1) << ". " << AccessoryName(a[i]) << "\n";
	}
	int Choice;
	std::cin >> Choice;
	if (Choice >= 1 && Choice <= (int)a.size())
	{
		player.EquipAccessory(a[Choice - 1]);
		std::cout << AccessoryName(a[Choice - 1]) << " 장착\n";
	}
}

std::string GameManager::AccessoryName(AccessoryType a)
{
	switch (a)
	{
	case Guard:
		return "타워가드의 방패";
	case Flame:
		return "비룡의 불꽃";
	case Heart:
		return "거인의 심장";
	case Claw:
		return "모독의 손톱";
	}
}

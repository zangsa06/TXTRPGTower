#include "Player.h"
#include <cstdio>
#include <iostream>
#include <time.h>

Player::Player()
	: MaxHP(100), HP(100), Attack(30), Agility(5), Level(1), Exp(0), Soul(0), Lethality(0), Charge(false), Shield(false), weapon(Hand), equip(None)
{
	srand((unsigned int)time(0));
}

int Player::GetCritPercent() const
{
	int Base = Agility / 2;
	if (Charge)
	{
		Base += 50;
	}
	return Base;
}

void Player::TakeDamage(int Damage)
{
	int final = Damage;
	if (equip == Guard)
	{
		final = Damage * 7 / 10;
		if (Shield)
		{
			final /= 2;
			Shield = false;
			printf("방어력 증가로 피해 절반 감소\n");
			if (equip == Heart)
			{
				final = 0;
			}
		}
	
	}
	HP -= final;
	if (HP < 0)
	{
		HP = 0;
	}
	printf("플레이어가 %d의 피해를 입었습니다.(현재 체력 : %d)\n", final, HP);
}

void Player::Heal(int Amount)
{
	Soul -= 10;
	HP += Amount;
	if (HP > MaxHP)
	{
		HP = MaxHP;
	}
	printf("플레이어가 %d의 체력을 회복했습니다.(현재 체력 : %d)\n", Amount, HP);
}

void Player::AttackMonster(Monster* m)
{
	if (weapon == Sword)
	{
		Attack += 10 * Level;
	}
	else if (weapon == Spear)
	{
		Lethality += 5 * Level;
	}
	else if (weapon == Bow)
	{
		Agility += 5 * Level;
	}

	int Damage = Attack - m->GetDefense();
	if (Damage < 0)
	{
		Damage = 0;
	}

	int Critical = rand() % 100;
	int CritPercent = GetCritPercent();

	if (equip == Flame)
	{
		Damage += m->GetMaxHP() / 20;
	}
	if (equip == Claw)
	{
		Damage += m->GetHP() / 10;
		m->SetHealBan(true);
	}

	if (Critical < CritPercent)
	{
		Damage = int(Damage + ((Damage * CritPercent) / 100));
		printf("치명타가 발생합니다. 데미지가 증가합니다.\n");
	}

	if (Charge)
	{
		Charge = false;
	}

	static_cast<int>(Damage);
	m->TakeDamage(Damage);
}

void Player::ShowStatus() const
{
	std::cout << "[ 체력 : " << HP << "/" << MaxHP << " 공격력 : " << Attack << " 민첩 : " << Agility << " 관통력 : " << Lethality <<" ]\n";
	std::cout << "[ 레벨 : " << Exp << " 경험치 : " << Exp << "/" << 50 * Level << " 영혼량 : " << Soul << " 장신구 : " << equip << " ]\n";
}

void Player::ChooseSkill(int Choice, Monster* m, int floor)
{
	switch (Choice)
	{
	case 1:
		printf("일반 공격을 합니다.\n");
		AttackMonster(m);
		break;
	case 2:
		Charge = true;
		printf("다음 공격을 강화합니다.(치명타 확률 +50%\n");
		break;
	case 3:
		Heal(30 + (equip == Heart ? 10 : 0));
		Shield = true;
		printf("체력을 회복하고 다음 공격에 대한 피해가 감소됩니다.\n");
		break;
	case 4:
		if (floor == 1)
		{
			printf("1층에서는 도망칠 수 없습니다.\n");
		}
		else
		{
			printf("아래층으로 도망칩니다.\n");
			floor--;
			printf("현재 층수 : %d", floor); 
		}
		break;
		delete m;
	}
}

void Player::AddSoul(int soul)
{
	Soul += soul;
	printf("현재 영혼량 : %d\n", Soul);
}

void Player::AddExp(int exp)
{
	Exp += exp;
	int Require = 50 * Level;
	printf("현재 경험치 : %d\n", Exp);
	if (Exp < Require)
	{
		printf("레벨업까지 남은 경험치 : % d\n", Require - Exp);
	}
	else if (Exp >= Require)
	{
		Level++;
		Exp -= Require;
		printf("레벨업\n현재 레벨 : %d\n잔여 경험치 : %d\n", Level, Exp);
		int Point = Level - 1;
		while (Point > 0)
		{
			printf("포인트를 사용하세요\n현재 포인트 : %d\n1. 체력\n2. 공격\n3. 민첩\n", Point);
			int Choice = 0;
			std::cin >> Choice;
			if (Choice == 1)
			{
				MaxHP += 10;
				HP += 10;
			}
			else if (Choice == 2)
			{
				Attack += 2;
			}
			else if (Choice == 3)
			{
				Agility += 2;
			}
			Point--;
		}
		HP = MaxHP;
		printf("현재 체력\t: %d\n", MaxHP);
		printf("현재 공격력\t: %d\n", Attack);
		printf("현재 민첩\t: %d\n", Agility);
	}
}

void Player::OnNewBattleReset()
{
	Shield = false;
	Charge = false;
}

void Player::GetAccessory(AccessoryType a)
{
	own.push_back(a);
	std::cout << "장신구 [" << a << "](을)를 획득합니다.\n";
}

void Player::EquipAccessory(AccessoryType a)
{
	equip = a;
	std::cout << "현재 장신구 : " << a << "\n";
}

void Player::WeaponReset()
{
	Player p;
	if (weapon == Sword)
	{
		Attack -= 10 * Level;
	}
	else if (weapon == Spear)
	{
		Lethality -= 5 * Level;
	}
	else if (weapon == Bow)
	{
		Agility -= 5 * Level;
	}
}

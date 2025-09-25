#pragma once
#include <string>
#include "TXTRPG.h"

class Monster
{
public:
	std::string GetName() const { return Name; }
	int GetHP() const { return HP; }
	int GetMaxHP() const { return MaxHP; }
	int GetAttack() const { return Attack; }
	int GetDefense() const { return Defense; }

	Monster(std::string name, int hp, int attakc, int defense);
	virtual ~Monster()
	{
	}
	virtual void TakeTurn(class Player& p);
	void TakeDamage(int Damage);
	bool IsAlive() const { return HP > 0; }
	bool HealBan;
	void SetHealBan(bool state);
	
protected:
	std::string Name;
	int MaxHP;
	int HP;
	int Attack;
	int Defense;
};


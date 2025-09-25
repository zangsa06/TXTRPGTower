#pragma once
#include <vector>
#include <string>
#include "TXTRPG.h"
#include "Monster.h"

class Player
{
public:
	Player();
	int GetDefense() const { return Agility / 5; }
	int GetHP() const { return HP; }
	int GetMaxHP() const { return MaxHP; }

	void TakeDamage(int Damage);
	void Heal(int Amount);
	void AddExp(int exp);
	void AttackMonster(Monster* m);
	bool IsAlive() const { return HP > 0; }
	void ShowStatus() const;
	void ChooseSkill(int Choice, Monster* m, int floor);
	void AddSoul(int soul);
	void OnNewBattleReset();
	void GetAccessory(AccessoryType a);
	void EquipAccessory(AccessoryType a);
	void WeaponReset();

	AccessoryType GetEquip() const { return equip; }
	const std::vector<AccessoryType>& GetOwn() const { return own; }
	WeaponType GetWeapon() const { return weapon; }
private:
	int Level;
	int HP;
	int MaxHP;
	int Attack;
	int Exp;
	int Soul;
	bool Shield;
	int Agility;
	bool Charge;
	int Lethality;

	std::vector<AccessoryType> own;
	AccessoryType equip;
	int GetCritPercent() const;
	WeaponType weapon;
};


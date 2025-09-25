#pragma once
#include "Monster.h"

class Wolf : public Monster
{
public:
	Wolf(int floor);
	int GetCritResist() const { return CritResist; }
private:
	int CritResist;
};


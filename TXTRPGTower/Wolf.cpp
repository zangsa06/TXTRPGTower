#include "Wolf.h"

Wolf::Wolf(int floor)
	: Monster("늑대", 1 + floor * 5, 1 + floor * 1, 1 + floor / 2), CritResist(10)
{
}
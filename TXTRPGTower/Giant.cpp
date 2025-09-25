#include "Giant.h"

Giant::Giant(int floor)
	: Monster("거인", 1 + floor * 1, 1 + floor * 1, 5 + floor / 2)
{
}

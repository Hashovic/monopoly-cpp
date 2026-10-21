#include "Railroad.h"

Railroad::Railroad(std::string name, int price):
	RentableCard(name, price),
	rent {25, 50, 100, 200}
{}

#include "Utility.h"
#include <array>

Utility::Utility(
	std::string name,
	int price,
	std::array<int, NUM_UTIL> multiplier
):
	Card(name),
	price(price),
	multiplier(multiplier)
{}

void Utility::resolve(Player *player){
	return;
}

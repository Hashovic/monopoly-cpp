#include "Utility.h"
#include <array>

Utility::Utility(
	std::string name,
	int price,
	int mortgageValue,
	std::array<int, NUM_UTIL> multiplier
):
	Card(name),
	price(price),
	mortgageValue(mortgageValue),
	multiplier(multiplier)
{}

#include "Utility.h"
#include <array>

Utility::Utility(
	std::string name,
	int boardLocation,
	int price,
	int mortgageValue,
	std::array<int, NUM_UTIL> multiplier
):
	Card(name, boardLocation),
	price(price),
	mortgageValue(mortgageValue),
	multiplier(multiplier)
{}

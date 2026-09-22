#include "Railroad.h"
#include <array>

Railroad::Railroad(
	std::string name,
	int price,
	std::array<int, NUM_RAILROADS> rent
):
	Card(name),
	price(price),
	mortgageValue(price / 2),
	unmortgageValue()
	rent(rent)
{}

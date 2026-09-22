#include "Railroad.h"
#include <array>

Railroad::Railroad(
	std::string name,
	int boardLocation,
	int price,
	int mortgageValue,
	std::array<int, NUM_RAILROADS> rent
):
	Card(name, boardLocation),
	boardLocation(boardLocation),
	price(price),
	mortgageValue(mortgageValue),
	rent(rent)
{}

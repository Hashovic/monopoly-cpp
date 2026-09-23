#include "Railroad.h"
#include <array>

Railroad::Railroad(
	std::string name,
	int price,
	std::array<int, NUM_RAILROADS> rent
):
	Card(name),
	price(price),
	rent(rent)
{}

void Railroad::resolve(Player *player){
	return;
}

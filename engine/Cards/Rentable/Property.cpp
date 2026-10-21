#include "Property.h"

Property::Property(
	std::string name,
	int price,
	int colorSetId,
	int pricePerHouse,
	std::array<int, MAX_HOUSES+1> rent
):
	RentableCard(name, price),
	colorSetId(colorSetId),
	pricePerHouse(pricePerHouse),
	rent(rent)
{}

int Property::getColorSetId(){
	return colorSetId;
}

int Property::getNumHouses(){
	return numHouses;
}

int Property::getPricePerHouse(){
	return pricePerHouse;
}

#pragma once
#include <string>
#include <array>

#include "RentableCard.h"

class Player;

class Property: public RentableCard {
public:
	Property(
		std::string name,
		int price,
		int colorSetId,
		int pricePerHouse,
		std::array<int, MAX_HOUSES> rent
	);

	int colorSetId;
	int pricePerHouse; // sell house value is half pricePerHouse

	std::array<int, MAX_HOUSES> rent; // index 0 = 0 house, 1 = 1 house,...
	
	void addHouse();
	void removeHouse();

	bool checkIsColorSet();
	void updateColorSetStatus(Game &game);

	void resolve(Player* player, Game* game) override;

private:
	int numHouses = 0;
	bool isColorSet = false;
};


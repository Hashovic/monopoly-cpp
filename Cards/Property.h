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

	int pricePerHouse; // sell house value is half pricePerHouse

	std::array<int, MAX_HOUSES> rent; // index 0 = 0 house, 1 = 1 house,...
	
	void addHouse();
	void sellHouse();
	int getNumHouses();

	int getColorSetId();
	void setColorSetStatus(bool status);
	bool checkIsColorSet();
	void updateColorSetStatus(Game &game);

	void resolve(Player* player, Game* game) override;

private:
	int colorSetId;
	int numHouses = 0;
	bool isColorSet = false;
};


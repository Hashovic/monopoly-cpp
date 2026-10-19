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
		std::array<int, MAX_HOUSES+1> rent
	);


	std::array<int, MAX_HOUSES+1> rent; // index 0 = 0 house, 1 = 1 house,...
	
	void addHouse();
	void sellHouse();
	int getNumHouses();
	int getPricePerHouse();

	int getColorSetId();
	void setColorSetStatus(bool status);
	bool checkIsColorSet();
	void updateColorSetStatus(Game &game);

	int getRentAmount(Game&) override;
	void display() override;
	void resolve(Player* player, Game* game) override;

private:
	int pricePerHouse; // sell house value is half pricePerHouse
	int colorSetId;
	int numHouses = 0;
	bool isColorSet = false;
};


#pragma once
#include <string>
#include <array>
#include "../../Constants.h"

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

	int getNumHouses();
	int getPricePerHouse();
	int getColorSetId();

	std::array<int, MAX_HOUSES+1> getRawRent();

	void addHouse();
	void sellHouse();
	
	void setColorSetStatus(bool status);
	bool checkIsColorSet();
	void updateColorSetStatus(Board &board);
//
	int getRentAmount(Game&) override;
	std::vector<ActionResult> resolve(Player& player, Game& game) override;

	void changeOwnershipTo(Player* player, Board& board) override;
//
private:
	std::array<int, MAX_HOUSES+1> rent;
	int pricePerHouse; // sell house value is half pricePerHouse
	int colorSetId;
	int numHouses = 0;
	bool isColorSet = false;
};

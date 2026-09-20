#pragma once

class Player;

class Card {
public:
	Player *owner = nullptr;
	bool isMortgaged = false;

	int colorSetId;
	int boardLocation;
	int price; // price to purchase
	int pricePerHouse; // sell house value is half pricePerHouse
	int mortgage; // unmortgage value is just 1.1 * mortage

	int rent[5]; // index 0 = 0 house, 1 = 1 house,...
	
	void addHouse();
	void removeHouse();

	void mortage();
	void unmortage();

	void changeOwnershipTo(Player *player);

private:
	int numHouses;

};


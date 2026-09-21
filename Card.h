#pragma once
#import <string>
#import <array>

#define MAX_HOUSES 5

class Player;

class Card {
public:
	Card(std::string name, int boardLocation, int colorSetId, int price, int pricePerHouse, int mortgage, std::array<int, 5> rent);

	std::string name;
	int colorSetId;
	int boardLocation;
	int price; // price to purchase
	int pricePerHouse; // sell house value is half pricePerHouse
	int mortgageValue; // unmortgage value is just 1.1 * mortage

	std::array<int, MAX_HOUSES> rent; // index 0 = 0 house, 1 = 1 house,...
	
	void addHouse();
	void removeHouse();

	void mortgage();
	void unmortgage();

	void changeOwnershipTo(Player *player);

private:
	Player *owner = nullptr;
	int numHouses;
	bool isMortgaged = false;
};


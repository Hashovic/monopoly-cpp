#pragma once
#include "Cards/Property.h"
#include <string>
#include <vector>
#include "Board.h"

class Game;

class Player {
public:
	Player(std::string name, int bal=1500, int loc=0);

	std::string name;
	void moveTo(int space);
	int getLocation();

	void trade(Game& game);
	void transferCards(std::vector<RentableCard*> cards, Player *otherPlayer);
	void giveMoneyTo(int amount, Player &otherPlayer);

	int getNet(Board& board); // balance with all sellable assets (for bankruptcy check)

	bool isBankrupt();
	void makeBankrupt();
	bool checkIfBankrupt(Board& board);

	void goToJail(Board& board);
	bool isInJail();
	void leaveJail();
	int getRoundsInJail();
	void incRoundsInJail();

	int getBalance();
	void addMoney(int amount);
	void removeMoney(int amount);

	void displayAssets(Game& game);
	void buildHouse(Board& board);
	void sellHouse(Board& board);

	void mortgage(Board& board);
	void unmortgage(Board& board);

	void incGetOutOfJailFree();
	void decGetOutOfJailFree();
	int getGetOutOfJailFree();
	void transferGOJF(int amount, Player& otherPlayer);


	void setCommunityMulti();
	void resetCommunityMulti();
	int getCommunityMulti();

private:
	int balance;
	int location;
	bool inJail = false;
	int roundsInJail = 0;
	bool bankrupt = false;
	int numGetOutOfJailFree = 0;
	int communityMulti = 1;
};

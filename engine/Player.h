#pragma once

#include <string>
class Player {
public:
	Player(std::string name, int bal=1500, int loc=0);

	int getLocation();
	std::string getName();
	int getBalance();

	// void moveTo(int space);
	

	// void trade(Game& game);
	// void transferCards(std::vector<RentableCard*> cards, Player *otherPlayer);
	// void giveMoneyTo(int amount, Player &otherPlayer);
	//
	// int getNet(Board& board);
	//
	// bool isBankrupt();
	// void makeBankrupt();
	// bool checkIfBankrupt(Board& board);
	//
	// void goToJail(Board& board);
	// bool isInJail();
	// void leaveJail();
	// int getRoundsInJail();
	// void incRoundsInJail();
	//
	// void addMoney(int amount);
	// void removeMoney(int amount);
	//
	// void displayAssets(Game& game);
	// void buildHouse(Board& board);
	// void sellHouse(Board& board);
	//
	// void mortgage(Board& board);
	// void unmortgage(Board& board);
	//
	// void incGOJF();
	// void decGOJF();
	// int getGOJF();
	// void transferGOJF(int amount, Player& otherPlayer);
	//
	//
	// void setCommunityMulti();
	// void resetCommunityMulti();
	// int getCommunityMulti();
private:
	std::string name;
	int balance;
	int location;
	// bool inJail = false;
	// int roundsInJail = 0;
	// bool bankrupt = false;
	// int numGetOutOfJailFree = 0;
	// int communityMulti = 1;
};

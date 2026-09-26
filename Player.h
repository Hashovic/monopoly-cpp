#pragma once
#include "Cards/Property.h"
#include <string>
#include <vector>

class Player {
public:
	Player(std::string name, int bal=1500, int loc=0);

	std::string name;
	void moveTo(int space);
	int getLocation();

	void transferCard(std::vector<Property*> cards, Player *otherPlayer);
	void giveMoneyTo(int amount, Player &otherPlayer);

	int getNet(); // balance with all sellable assets (for bankruptcy check)

	bool isBankrupt();
	void makeBankrupt();

	void goToJail();
	bool isInJail();
	void leaveJail();

	int getBalance();
	void addMoney(int amount);
	void removeMoney(int amount);


private:
	int balance;
	int location;
	bool inJail = false;
	bool bankrupt = false;
};

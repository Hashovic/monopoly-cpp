#pragma once
#include "Cards/Property.h"
#include <vector>
#define TOTAL_SPACES 36

class Player {
public:
	Player(int bal=1500, int loc=0);

	void move(int spaces);
	int getLocation();

	void transferCard(std::vector<Property*> cards, Player *otherPlayer);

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

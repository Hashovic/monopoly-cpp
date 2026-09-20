#pragma once
#include "Card.h"
#include <vector>

class Player {
public:
	Player(int bal=1500, int loc=0);

	void move(int spaces);
	int getLocation();

	void transferCard(std::vector<Card*> cards, Player *otherPlayer);

	int getNet(); // balance with all sellable assets (for bankruptcy)

	int getBalance();
	void addMoney(int amount);
	void removeMoney(int amount);

private:
	int balance;
	int location;
};

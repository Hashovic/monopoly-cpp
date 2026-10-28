#pragma once

#include <string>
#include <vector>
#include "Cards/Rentable/Property.h"

class Board;
struct TradeOffer;

class Player {
public:
	Player(std::string name, int bal=1500, int loc=0);

	// ========== GETTERS ========
	int getLocation();
	std::string getName();
	int getBalance();

	// ======== MOVEMENT =======
	void moveTo(int space);

	
	// ======= END GAME ==========
	int getNet(Board& board);
	bool isBankrupt();
	void makeBankrupt();
	bool checkIfBankrupt(Board& board);
	
	// ========= JAIL ==========
	void goToJail(Board& board);
	bool isInJail();
	void leaveJail();
	int getRoundsInJail();
	void incRoundsInJail();
	
	// ====== Money + Assets =======
	void addMoney(int amount);
	void removeMoney(int amount);
	void giveMoneyTo(int amount, Player &otherPlayer);
	void buildHouse(Property* prop, Board& board);
	void sellHouse(Property* prop, Board& board);
	
	//======== Mortgaging ========
	void mortgage(RentableCard* card, Board& board);
	void unmortgage(RentableCard* card, Board& board);

	//======== Cards ============
	void purchase(RentableCard* card, Board& board);
	
	// ======== Get Out of Jail Free =======
	void incGOJF();
	void decGOJF();
	int getGOJF();

	// ========== Trade =============
	void acceptTrade(TradeOffer offer, Board& board);
	void transferCards(std::vector<RentableCard*> cards, Player* otherPlayer, Board& board);
	void transferGOJF(int amount, Player& otherPlayer);

	// ======== Community Multiplier ========
	void setCommunityMulti();
	void resetCommunityMulti();
	int getCommunityMulti();
private:
	std::string name;
	int balance;
	int location;
	bool inJail = false;
	int roundsInJail = 0;
	bool bankrupt = false;
	int numGOJF = 0;
	int communityMulti = 1;
};

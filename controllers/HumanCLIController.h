#pragma once

#include "PlayerController.h"

struct PropSelection {
	RentableCard* card = nullptr;
	bool isBuying = false;
};

class HumanCLIController: public PlayerController {
public:
	HumanCLIController(Game& game);
	Action decide(Player* actor) override;
	
private:
	// ======== Helpers ========
	Action acceptTrade(Player* player);
	Action getOutOfBankruptcy(Player* player, std::vector<Action> legal);
	Action mortgage(Player* player, std::vector<Action> legal);
	Action unmortgage(Player* player, std::vector<Action> legal);
	Action buildHouse(Player* player, std::vector<Action> legal);
	Action sellHouse(Player* player, std::vector<Action> legal);
	Action buyProp(Player* player, std::vector<Action> legal);
	Action proposeTrade(Player* proposer, std::vector<Action> legal);
	int bid(Player* player, Auction* auction);
	Action auctionTurn(Player* player);

	// ======== Display State ========
	void displayCard(RentableCard* card);
	void displayAssets(Player& player);
	void chooseDisplay(Player* player);
	void display();
};

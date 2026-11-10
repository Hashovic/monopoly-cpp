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
	Action getOutOfBankruptcy(Player* player, const std::vector<ActionType> legalActions);
	RentableCard* mortgage(Player* player);
	RentableCard* unmortgage(Player* player);
	Property* buildHouse(Player* player);
	Property* sellHouse(Player* player);
	Action buyProp(Player* player);
	std::optional<TradeOffer> proposeTrade(Player* proposer);
	int bid(Player* player, Auction* auction);
	Action auctionTurn(Player* player);

	// ======== Display State ========
	void displayCard(RentableCard* card);
	void displayAssets(Player& player);
	void chooseDisplay(Player* player);
	void display();
};

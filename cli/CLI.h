#include "Game.h"
#include <optional>

struct PropSelection {
	RentableCard* card = nullptr;
	bool isBuying = false;
};

class CLI {
public:
	CLI(Game& game);

	void update();
	void playTurn(Player* player);
	void displayAssets(Player& player);
	void displayCard(RentableCard* card);
	void chooseDisplay(Player* player);
	void display();

	// ======== End Game ========
	void getStandings();

	// ======== Player Actions =======
	Property* buildHouse(Player* curPlayer);
	Property* sellHouse(Player* curPlayer);
	RentableCard* mortgage(Player* curPlayer);
	RentableCard* unmortgage(Player* curPlayer);
	std::optional<TradeOffer> proposeTrade(Player* proposer);
	void getOutOfBankruptcy(Player* player);

	// ======== CLI -> Engine ===========
	bool acceptTrade(Player* player);
	int bid(Player* player, Auction* auction);
	PropSelection buyProp(Player* player);
	void runAuction();
	Player* getNextBidder(Player* player, Auction* auction);

	// ======== Action Results ==========
	void outputPlayerAR(PlayerActionResult pAR, bool startOfTurn);

private:
	Game& game;
};

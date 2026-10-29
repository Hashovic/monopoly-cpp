#pragma once

#include <optional>
#include <string>
#include <variant>
#include <vector>
#include <random>
#include <memory>

#include "Constants.h"
#include "Player.h"
#include "Board.h"

enum class ActionType {
	RollDice,

	BuyProp,
	Auction,

	Bid,
	Fold,

	UseGOJF,
	PayJailFine,

	BuildHouse,
	SellHouse,
	Mortgage,
	Unmortgage,

	ProposeTrade,
	AcceptTrade,
	RejectTrade,

	EndTurn,
};


struct ActionResult {
	bool success;
	std::string message;
};

// FROM PERSPECTIVE OF THE ONE OFFERING
// (would be opposite for recepient)
struct TradeOffer {
	Player* proposer;
	Player* recepient;
	std::vector<RentableCard*> give;
	std::vector<RentableCard*> receive;
	int cash; // -ve -> giving; +ve -> receiving
	int gojf; // -ve -> giving; +ve -> receiving
};

struct Auction {
	Auction(RentableCard* card): card(card){}

	RentableCard* card;
	int highestBid = MIN_BID_AMOUNT;
	Player* highestBidder;
	std::vector<Player*> biddingPlayers;
};

struct Action {
	ActionType type;
	Player* player;

	std::variant<Property*, RentableCard*, Player*, TradeOffer, int> target;
};

class Game {
public:
	Game();

	ActionResult step(const Action& action);
	std::vector<ActionType> getLegalActions(Player* player);
	void endGame();
	bool isOver();
	
	// void getStandings();
	void checkBankrupt();
	
	Board& getBoard();
	std::vector<Player>& getPlayers();

	int getTurn();
	int getLatestDiceRoll();
	void setLatestDiceRoll(int roll);
	
	void rollDice(Player& player);
	int getRandomInt(int min, int max);

	std::optional<TradeOffer>& getActiveTrade();
	Player* getActivePlayer();
	Auction* getActiveAuction();

private:
	std::vector<Player> players;
	std::mt19937 gen;
	Board board;
	Player* activePlayer;
	bool rolled = false;
	bool returnedToBank = false;
	std::optional<TradeOffer> activeTrade = std::nullopt;
	std::unique_ptr<Auction> activeAuction = nullptr;
	bool gameEnd = false;
	int turn = 0;
	int numRolledDoubles = 0;
	int latestDiceRoll = 0;
};

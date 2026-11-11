#pragma once

#include <optional>
#include <variant>
#include <vector>
#include <random>
#include <memory>

#include "ActionResult.h"
#include "Constants.h"
#include "Player.h"
#include "Board.h"

enum class ActionType {
	None,
	GiveUp,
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

	FixNegBalance,
	EndTurn,
};

// FROM PERSPECTIVE OF THE ONE OFFERING
// i.e. give = what the proposer is giving
// (would be opposite for recepient)
struct TradeOffer {
	Player* proposer;
	Player* recepient;
	std::vector<RentableCard*> give;
	std::vector<RentableCard*> receive;
	int cash; // -ve -> giving; +ve -> receiving
	int gojf; // -ve -> giving; +ve -> receiving
};

struct TradePossibility {
	TradePossibility();
	TradePossibility(Player* player, std::vector<RentableCard*> cards, int cash, int gojf);
	Player* player;
	std::vector<RentableCard*> giveable;
	int cashGiveable;
	int gojfGiveable;
};

struct Auction {
	Auction(RentableCard* card): card(card){}

	RentableCard* card;
	int highestBid = MIN_BID_AMOUNT;
	Player* highestBidder;
	std::vector<Player*> biddingPlayers;
};

struct Action {
	Action();
	Action(Player* player);
	Action(Player* player, ActionType type);
	Action(Player* player, ActionType type, std::variant<Property*,RentableCard*, Player*, TradeOffer, int, TradePossibility> target);

	ActionType type;
	Player* player;

	std::variant<Property*,RentableCard*, Player*, TradeOffer, int, TradePossibility> target;
};

class Game {
public:
	Game();
	Game(unsigned int seed);

	// ======== ACTIONS ======== 
	PlayerActionResult step(const Action& action);

	// ======== END GAME ======== 
	void checkBankrupt();
	void endGame();
	bool isOver();
	
	// ======== DICE ========
	void setLatestDiceRoll(int roll);
	std::vector<ActionResult> rollDice(Player& player);

	// ======== GETTERS ========
	Board& getBoard();
	std::vector<Player>& getPlayers();
	std::optional<TradeOffer>& getActiveTrade();
	std::vector<Action> getLegalActions(Player* player);
	Player* getActivePlayer();
	Player* getAuxPlayer();
	Player* getNextBidder();
	Auction* getActiveAuction();
	int getTurn();
	int getLatestDiceRoll();
	int getRandomInt(int min, int max);
	std::vector<Player*> getStandings();
	unsigned int getSeed();
	std::vector<TradePossibility> getTradePossibilities(Player* player);

private:
	std::vector<Player> players;
	unsigned int seed;
	std::mt19937 gen;
	Board board;
	Player* activePlayer;
	Player* auxPlayer = nullptr;
	bool rolled = false;
	bool returnedToBank = false;
	std::optional<TradeOffer> activeTrade = std::nullopt;
	std::unique_ptr<Auction> activeAuction = nullptr;
	bool gameEnd = false;
	int turn = 0;
	int numRolledDoubles = 0;
	int latestDiceRoll = 0;
};

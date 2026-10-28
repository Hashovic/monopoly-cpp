#pragma once

#include <optional>
#include <string>
#include <variant>
#include <vector>
#include <random>
#include <memory>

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


struct PlayerState {
    int id;
    int money;
    int position;
    bool inJail;
};

struct PropertyState {
    int id;
    int ownerId;  // -1 means unowned
    int houses; // -1 for N/A
    bool mortgaged;
};

struct GameState {
    std::vector<PlayerState> players;
    std::vector<PropertyState> properties;
    int currentPlayerId;
    int turn;
	int latestDiceRoll;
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
	int highestBid = 1;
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
	GameState getState();
	std::vector<ActionType> getLegalActions(Player* player);
	void endGame();
	bool isOver();
	
	// void getStandings();
	void checkBankrupt(Player& player);
	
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
	int rolled = false;
	std::optional<TradeOffer> activeTrade = std::nullopt;
	std::unique_ptr<Auction> activeAuction = nullptr;
	bool gameEnd = false;
	int turn = 0;
	int numRolledDoubles = 0;
	int latestDiceRoll = 0;
};

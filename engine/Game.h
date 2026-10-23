#pragma once

#include <string>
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
	std::vector<int> give;
	std::vector<int> receive;
	int cash; // -ve -> giving; +ve -> receiving
	int gojf; // -ve -> giving; +ve -> receiving
};

struct Auction {
	Auction(int cardId): cardId(cardId){}

	int cardId;
	int highestBid = 1;
	int highestBidderId;
	std::vector<int> biddingPlayers;
};

struct Action {
	ActionType type;
	int playerId;
	int targetId = -1;

	// params only sometimes used
	TradeOffer* offer;
	int amount;
};

class Game {
public:
	Game();

	ActionResult step(const Action& action);
	GameState getState();
	std::vector<ActionType> getLegalActions(Player* player);
	// void endGame();
	// bool isFinished();
	
	// void getStandings();
	// void checkBankrupt();
	
	Board& getBoard();
	std::vector<Player>& getPlayers();

	int getTurn();
	int getLatestDiceRoll();
	void setLatestDiceRoll(int roll);
	
	void rollDice(Player& player);
	int getRandomInt(int min, int max);

	void acceptTrade();

private:
	std::vector<Player> players;
	Board board;
	Player* activePlayer;
	int rolled = false;
	TradeOffer* activeTrade = nullptr;
	std::unique_ptr<Auction> activeAuction = nullptr;
	// bool gameEnd = false;
	int turn = 0;
	int numRolledDoubles = 0;
	int latestDiceRoll = 0;
	std::mt19937 gen;
};

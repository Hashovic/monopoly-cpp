#pragma once

#include <string>
#include <vector>

// #include "Player.h"
// #include "Board.h"

class Player;
class Board{
	Board();
};

enum class ActionType {
	RollDice,
	BuyProp,
	Auction,
	DeclinePurchase,
	PayRent,
	UseGOJF,
	PayJailFine,
	RollForDoubles,
	EndTurn,


	ProposeTrade,
	AcceptTrade,
	RejectTrade,
	CancelTrade
};

struct Action {
	ActionType type;
	int playerId;
	int targetId = -1;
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

struct TradeOffer {
	std::vector<int> give;
	std::vector<int> recieve;
	int cash;
	int gojf;
};


class Game {
public:
	Game();

	void setup();
	ActionResult step(const Action& action);
	GameState getState();
	// void endGame();
	// bool isFinished();
	
	// void getStandings();
	// void checkBankrupt();
	//
	// Board& getBoard();
	// void display();
	// void displayAssets();
	//
	// int getTurn();
	// int getLatestDiceRoll();
	// void setLatestDiceRoll(int roll);
	//
	// void runAuction(RentableCard& card);
	//
	// void rollDice(Player& player);
	// void playTurn(Player& player, bool finalDecision);
	// int getRandomInt(int min, int max);


	// std::vector<Player>& getPlayers();

private:
	std::vector<Player> players;
	// Board board;
	// TradeOffer activeTrade;
	// bool gameEnd = false;
	// int turn;
	// int numRolledDoubles;
	// int latestDiceRoll;
};

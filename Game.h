#pragma once

#include "Board.h"
#include "Player.h"
#include "Cards/RentableCard.h"


class Game {
public:
	Game();

	void setup();
	void update();
	bool isOver();
	void endGame();

	std::vector<Player> players;
	void getStandings();
	void checkBankrupt();

	Board& getBoard();
	void display();
	void displayAssets();

	int getTurn();
	int getLatestDiceRoll();
	void setLatestDiceRoll(int roll);

	void runAuction(RentableCard& card);

	void rollDice(Player& player);
	void playTurn(Player& player, bool finalDecision);
	int getRandomInt(int min, int max);

private:
	Board board;
	bool gameEnd = false;
	int turn = 0;
	int numRolledDoubles = 0;
	int latestDiceRoll = 0;
	int leaveJailAmount = 50;
};

#pragma once
#include <array>

#include "Board.h"
#include "Player.h"
#include "Cards/RentableCard.h"

#include "Constants.h"

class Game {
public:
	Game();

	void setup();
	void update();
	bool isOver();
	std::array<Player, NUM_PLAYERS> players;

	Board& getBoard();
	void display();
	void displayAssets();

	int getTurn();
	int getLatestDiceRoll();

	void runAuction(RentableCard& card);

private:
	Board board;
	int turn = 0;
	int latestDiceRoll = 0;
	int leaveJailAmount = 50;
};

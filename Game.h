#pragma once
#include "Board.h"
#include "Player.h"
#include <array>
#include "Constants.h"

class Game {
public:
	Game();

	void setup();
	void update();
	bool isOver();
	std::array<Player, NUM_PLAYERS> players;

	Board& getBoard();

	int getTurn();

private:
	Board board;
	int turn = 0;
	int latestDiceRoll;
};

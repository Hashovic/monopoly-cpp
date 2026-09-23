#pragma once
#include "Board.h"
#include "Player.h"
#include <array>

#define NUM_PLAYERS 4

class Game {
public:
	Game();

	void setup();
	void update();
	bool isOver();

private:
	Board board;
	std::array<Player, NUM_PLAYERS> players;
	int turn = 0;
};

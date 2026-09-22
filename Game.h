#pragma once
#include "Board.h"
#include "Player.h"

class Game {
public:
	Game();

	void setup();
	void update();
	bool isOver();

private:
	Board board;
	Player player1;
	Player player2;
};

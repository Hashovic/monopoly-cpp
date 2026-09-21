#pragma once
#import "Board.h"
#import "Player.h"

class Game {
public:
	Game();

	void update();
	bool isOver();

private:
	Board board;
	Player player1;
	Player player2;
};

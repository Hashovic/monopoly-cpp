#include "Game.h"

class CLI {
public:
	CLI(Game& game);

	void update();
	void playTurn(Player* player);

	// ======== End Game ========
	void getStandings();

	// ======== Action Results ==========
	void outputPlayerAR(PlayerActionResult pAR, bool startOfTurn);

private:
	Game& game;
	bool startOfTurn = true;
};

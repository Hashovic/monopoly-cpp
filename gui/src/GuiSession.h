#pragma once
#include "Game.h"

class GuiSession {
public:
	GuiSession(Game& game);
	void tick();
	bool waitingForHuman();
	Player* currentActor;
	void submit(Action action);
private:
	bool waiting;
	Game& game;
};

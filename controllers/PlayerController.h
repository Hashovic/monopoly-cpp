#pragma once

#include "Game.h"

class PlayerController {
public:
	PlayerController(Game& game);

	virtual Action decide(Player* actor) = 0;
	virtual ~PlayerController() = default;

	Game& game;
};

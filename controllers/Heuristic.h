#pragma once

#include "PlayerController.h"

class Heuristic: public PlayerController {
public:
	Heuristic(Game& game);
	Action decide(Player *actor) override;
};

#pragma once

#include "Player.h"
#include <string>

struct ActionResult {
	ActionResult();
	ActionResult(std::string message);
	ActionResult(bool success, std::string message);
	ActionResult(bool success, std::string message, bool playerIndependent);

	bool success;
	std::string message;
	bool playerIndependent;
};

ActionResult operator+(const ActionResult& ar1, const ActionResult& ar2);
ActionResult& operator+=(ActionResult& ar1, const ActionResult& ar2);

struct PlayerActionResult {
	PlayerActionResult();
	PlayerActionResult(Player* player);
	PlayerActionResult(Player* player, std::vector<ActionResult> ar);

	Player* player = nullptr;
	std::vector<ActionResult> ar;
};

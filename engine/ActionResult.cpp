#include "ActionResult.h"

ActionResult::ActionResult(bool success, std::string message): success(success), message(message){}
ActionResult::ActionResult(std::string message): success(true), message(message){}
ActionResult::ActionResult(): success(false), message(""){}

ActionResult operator+(const ActionResult& a, const ActionResult& b) {
	return {
		a.success && b.success,
		a.message + "\n" + b.message
	};
}

ActionResult& operator+=(ActionResult& a, const ActionResult& b) {
	a.success = a.success && b.success;
	a.message += "\n" + b.message;
	
	return a;
}


PlayerActionResult::PlayerActionResult(){}
PlayerActionResult::PlayerActionResult(Player* player): player(player){}
PlayerActionResult::PlayerActionResult(Player* player, std::vector<ActionResult> ar):
	player(player), ar(ar)
{}



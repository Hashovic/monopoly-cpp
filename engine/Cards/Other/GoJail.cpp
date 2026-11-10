#include "GoJail.h"
#include "../../Game.h"
#include <format>

GoJail::GoJail(std::string name):
	Card(name){}

std::vector<ActionResult> GoJail::resolve(Player& player, Game& game){
	player.goToJail(game.getBoard());
	return {{
		true, std::format("GO TO JAIL. DO NOT PASS GO. DO NOT COLLECT ${}", GO_MONEY), true
	}};
}

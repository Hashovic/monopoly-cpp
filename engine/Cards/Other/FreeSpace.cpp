#include "FreeSpace.h"
#include "../../ActionResult.h"

FreeSpace::FreeSpace(std::string name):
	Card(name){}

std::vector<ActionResult> FreeSpace::resolve(Player& player, Game& game){
	return {};
}

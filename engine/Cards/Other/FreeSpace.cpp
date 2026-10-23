#include "FreeSpace.h"

FreeSpace::FreeSpace(std::string name):
	Card(name){}

void FreeSpace::resolve(Player& player, Game& game){
	// it's a free space...that's it tbh
	return;
}

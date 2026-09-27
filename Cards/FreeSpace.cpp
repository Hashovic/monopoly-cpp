#include "FreeSpace.h"
#include <iostream>

FreeSpace::FreeSpace(std::string name):
	Card(name){}


void FreeSpace::resolve(Player *player, Game *game){
	std::cout << "You landed on: " << getName() << "\n";
	std::cout << "That's it tbh\n";
	return;
}

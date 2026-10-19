#include "GoJail.h"
#include <iostream>
#include "../Player.h"
#include "../Game.h"

GoJail::GoJail(std::string name):
	Card(name){}


void GoJail::resolve(Player *player, Game *game){
	std::cout << "GO TO JAIL!\n";

	player->goToJail(game->getBoard());

	return;
}

void GoJail::setJailSpace(int position){
	jailSpace = position;
}

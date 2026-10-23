#include "GoJail.h"
#include "../../Game.h"

GoJail::GoJail(std::string name):
	Card(name){}

void GoJail::resolve(Player& player, Game& game){
	player.goToJail(game.getBoard());
}

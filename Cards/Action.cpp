#include "Action.h"

Action::Action(std::string name, int boardLocation):
	Card(name, boardLocation)
{}

void Action::resolve(Player *player){
	return;
}


#include "CommunityGoJail.h"
#include "../Player.h"
#include "../Game.h"

CommunityGoJail::CommunityGoJail(std::string desc):
	CommunityItem(desc){}


void CommunityGoJail::resolve(Player &player, Game &game){
	player.goToJail(game.getBoard());
}


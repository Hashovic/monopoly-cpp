#include "CommunityPerHouseHotel.h"
#include "../Player.h"

CommunityPerHouseHotel::CommunityPerHouseHotel(std::string title, int amountHouse, int amountHotel):
	CommunityItem(title), amountHouse(amountHouse), amountHotel(amountHotel){}


void CommunityPerHouseHotel::resolve(Player *player, Game *game){
	return;
}

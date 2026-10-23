#include "Taxes.h"
#include "../../Player.h"

Taxes::Taxes(std::string name, int taxAmount):
	Card(name), taxAmount(taxAmount){}

void Taxes::resolve(Player &player, Game &game){
	player.removeMoney(taxAmount);
}

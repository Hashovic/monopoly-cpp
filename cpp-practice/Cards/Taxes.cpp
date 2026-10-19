#include "Taxes.h"
#include "../Player.h"
#include <iostream>

Taxes::Taxes(std::string name, int taxAmount):
	Card(name), taxAmount(taxAmount){}

void Taxes::resolve(Player *player, Game *game){
	std::cout << "Hahahahahaha you must pay " << taxAmount << " in taxes now!\n";

	player->removeMoney(taxAmount);

	return;
}

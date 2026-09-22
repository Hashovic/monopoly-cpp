#include "Taxes.h"
#include "../Player.h"

Taxes::Taxes(std::string name, int boardLocation, int taxAmount):
	Card(name, boardLocation), taxAmount(taxAmount){}

void Taxes::resolve(Player *player){
	return;
}

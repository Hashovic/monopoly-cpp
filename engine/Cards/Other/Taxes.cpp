#include "Taxes.h"
#include "../../Player.h"
#include <format>
#include "../../ActionResult.h"

Taxes::Taxes(std::string name, int taxAmount):
	Card(name), taxAmount(taxAmount){}

std::vector<ActionResult> Taxes::resolve(Player &player, Game &game){
	player.removeMoney(taxAmount);
	return {{
		true, std::format("Hahahaha you have to pay ${} in taxes.", taxAmount), true
	}};
}

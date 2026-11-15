#include "Property.h"
#include "../../Player.h"
#include "../../Board.h"
#include "RentableCard.h"
#include "../../Game.h"

Property::Property(
	std::string name,
	int price,
	int colorSetId,
	int pricePerHouse,
	std::array<int, MAX_HOUSES+1> rent
):
	RentableCard(name, price),
	colorSetId(colorSetId),
	pricePerHouse(pricePerHouse),
	rent(rent)
{}

int Property::getColorSetId(){
	return colorSetId;
}

int Property::getNumHouses(){
	return numHouses;
}

int Property::getPricePerHouse(){
	return pricePerHouse;
}

void Property::addHouse(){
	if(isColorSet && numHouses < MAX_HOUSES){
		whoOwnsMe()->removeMoney(pricePerHouse);
		numHouses+=1;
	}
}

void Property::sellHouse(){
	if(numHouses > 0){
		whoOwnsMe()->addMoney(pricePerHouse/2);
		numHouses-=1;
	}
}

void Property::setColorSetStatus(bool status){
	isColorSet = status;
}

bool Property::checkIsColorSet(){
	return isColorSet;
}


void Property::updateColorSetStatus(Board &board){
	std::vector<Property*> colorSet = board.getColorSetCombo(colorSetId);
	Player* cardOwner = whoOwnsMe();

	bool hasEntireSet = (cardOwner != nullptr);

	// Does the current property owner own all the properties in set?
	for(Property* prop: colorSet){
		if (prop->whoOwnsMe() != cardOwner) {
			hasEntireSet = false;
		}
	}

	// update color set status for set
	for(Property* prop: colorSet) prop->setColorSetStatus(hasEntireSet);

}

std::array<int, MAX_HOUSES+1> Property::getRawRent(){
	return rent;
}

int Property::getRentAmount(Game&){
	if(isColorSet && numHouses == 0) return rent[0]*2;
	else return rent[numHouses];
}

void Property::changeOwnershipTo(Player* player, Board& board){
	RentableCard::changeOwnershipTo(player, board);
	updateColorSetStatus(board);
}


std::vector<ActionResult> Property::resolve(Player& player, Game& game){
	Player* owner = whoOwnsMe();
	bool isMortgaged = getMortgageStatus();

	if(
		owner != nullptr &&
		owner != &player &&
		!isMortgaged
	) return { player.giveMoneyTo(getRentAmount(game), *owner) };
	else if(owner == &player){
		return {{ true, getName() + " is owned by " + player.getName(), true }};
	}

	return {{
		true, getName() + " is available for purchase", true
	}};
}

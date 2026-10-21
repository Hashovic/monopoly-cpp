#include "Card.h"

Card::Card(std::string name):
	name(name)
{}

std::string Card::getName(){
	return name;
}

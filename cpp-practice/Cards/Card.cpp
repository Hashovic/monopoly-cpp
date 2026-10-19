#include "Card.h"
#include <string>


Card::Card(std::string name):
	name(name){}

std::string Card::getName() {
	return name;
}

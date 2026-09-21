#include <iostream>
#include "Game.h"

int main(){
	Game game;
	
	while (!game.isOver()){
		game.update();
	}

	std::cout << "Game Over!";

	return 0;
}

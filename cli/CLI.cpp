#include "CLI.h"
#include "Game.h"
#include <format>
#include <iostream>
#include <vector>
#include <print>
#include "HumanCLIController.h"
#include "Heuristic.h"

CLI::CLI(Game& game): game(game) {}

void CLI::update(){
	Player* curPlayer;

	if(game.getAuxPlayer() != nullptr){
		curPlayer = game.getAuxPlayer();
	}
	else curPlayer = game.getActivePlayer();

	if(startOfTurn) {
		std::cout << "\n^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^^\n";
		std::cout << curPlayer->getName() << ": ($" << curPlayer->getBalance() << ")\n";
	}

	playTurn(curPlayer);
}

void CLI::playTurn(Player* player){
	HumanCLIController human(game);
	Heuristic heuristic(game);

	bool finished = false;
	PlayerActionResult pAR;
	Action chosenAction;
	int count = 0;
	
	do {
		if(player->getName() == "Player 01") chosenAction = human.decide(player);
		else chosenAction = heuristic.decide(player);
	} while (chosenAction.type == ActionType::None);


	outputPlayerAR(game.step(chosenAction), startOfTurn);
	startOfTurn = false;
	if(chosenAction.type == ActionType::EndTurn) startOfTurn = true;
}

void CLI::outputPlayerAR(PlayerActionResult pAR, bool startOfTurn){
	Player* player = pAR.player;
	std::vector<ActionResult>& actionResults = pAR.ar;

	std::string name = player->getName();
	if(startOfTurn) std::print("{}'s turn\n", name);
	for(ActionResult ar: actionResults){
		if(!ar.message.empty()){
			if(ar.playerIndependent) std::cout << ar.message << "\n";
			else std::print("{} {}\n", name, ar.message);
		}
	}
}

void CLI::getStandings(){
	std::vector<Player*> standings = game.getStandings();
	for(int i = 0; i < standings.size(); i++){
		std::string name = standings[i]->getName();

		if(i == 0) std::print("\nYOUR CHAMPION IS {}. CONGRATS!\n", name);
		else if(i == 1) std::print("2nd place: {}.\n", name);
		else if(i == 2) std::print("3rd place: {}.\n", name);
		else std::print("{}th place: {}.\n", i+1, name);
	}
}


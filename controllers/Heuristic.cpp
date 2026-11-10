#include "Heuristic.h"
#include "Game.h"
#include <iostream>

Heuristic::Heuristic(Game& game): PlayerController(game) {}

Action Heuristic::decide(Player *actor){
	Action chosenAction(actor);
	const std::vector<ActionType> legalActions = game.getLegalActions(actor);

	for(ActionType a: legalActions){
		switch (a){
			case ActionType::AcceptTrade:
			case ActionType::RejectTrade:
				chosenAction.type = ActionType::RejectTrade;
				return chosenAction;

			case ActionType::FixNegBalance: {
				for(ActionType legal: legalActions){
					if(legal == ActionType::Mortgage){
						std::vector<RentableCard*> mortgageable = game.getBoard().getPersonalMortgageable(actor);
						chosenAction.type = ActionType::Mortgage;
						chosenAction.target = mortgageable[0];
						return chosenAction;
					}
				}
				chosenAction.type = ActionType::GiveUp;
				return chosenAction;
			}

			case ActionType::BuyProp:
			case ActionType::Auction: {
				RentableCard* landedOn = dynamic_cast<RentableCard*>(game.getBoard().cards[actor->getLocation()].get());
				if(landedOn != nullptr){
					chosenAction.target = landedOn;
					if(actor->getBalance() > landedOn->getPrice()) chosenAction.type = ActionType::BuyProp;
					else chosenAction.type = ActionType::Auction;
				}
				return chosenAction;
			}

			case ActionType::Bid:
			case ActionType::Fold:
				chosenAction.type = ActionType::Fold;
				return chosenAction;
			
			case ActionType::RollDice:
				chosenAction.type = ActionType::RollDice;
				return chosenAction;
			
			case ActionType::EndTurn:
				chosenAction.type = ActionType::EndTurn;
				return chosenAction;

			default:
				break;
		}
	}

	// shouldn't get here though...
	return chosenAction;
};

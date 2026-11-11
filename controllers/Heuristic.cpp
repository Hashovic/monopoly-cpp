#include "Heuristic.h"
#include "Game.h"

Heuristic::Heuristic(Game& game): PlayerController(game) {}

Action Heuristic::decide(Player *actor){
	Action chosenAction(actor);
	const std::vector<Action> legalActions = game.getLegalActions(actor);

	for(Action a: legalActions){
		switch (a.type){
			case ActionType::AcceptTrade:
			case ActionType::RejectTrade:
				chosenAction.type = ActionType::AcceptTrade;
				return chosenAction;

			case ActionType::FixNegBalance: {
				for(Action legal: legalActions){
					if(legal.type == ActionType::Mortgage){
						return legal;
					}
				}
				chosenAction.type = ActionType::GiveUp;
				return chosenAction;
			}

			case ActionType::BuyProp:
			case ActionType::Auction: {
				RentableCard* landedOn = std::get<RentableCard*>(a.target);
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

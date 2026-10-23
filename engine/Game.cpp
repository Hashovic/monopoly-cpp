#include "Game.h"
#include "Player.h"
#include "Constants.h"
#include "Cards/Rentable/RentableCard.h"
#include <vector>

Game::Game():
	players {
		Player("Player 01"),
		Player("Player 02"),
		Player("Player 03"),
		Player("Player 04"),
	},
	gen(std::random_device{}()),
	activePlayer(&players[0])
{}


ActionResult Game::step(const Action& action){
	ActionResult ar;
	Player& curPlayer = players[action.playerId];

	switch (action.type) {
		case ActionType::RollDice:
			if(!rolled) rollDice(curPlayer);
			break;

		case ActionType::BuildHouse: {
			Property* targetProp = dynamic_cast<Property*>(board.cards[action.targetId].get());
			if(targetProp != nullptr) curPlayer.buildHouse(targetProp, board);
			break;
		}

		case ActionType::SellHouse:{
			Property* targetProp = dynamic_cast<Property*>(board.cards[action.targetId].get());
			if(targetProp != nullptr) curPlayer.sellHouse(targetProp, board);
			break;
		}

		case ActionType::Mortgage: {
			RentableCard* target = dynamic_cast<RentableCard*>(board.cards[action.targetId].get());
			if(target != nullptr) curPlayer.mortgage(target, board);
			break;
		}
		case ActionType::Unmortgage: {
			RentableCard* target = dynamic_cast<RentableCard*>(board.cards[action.targetId].get());
			if(target != nullptr) curPlayer.unmortgage(target, board);
			break;
		}

		case ActionType::ProposeTrade:
			if(action.offer != nullptr) activeTrade = action.offer;
			break;
		case ActionType::AcceptTrade:
			curPlayer.acceptTrade(players[action.targetId], *activeTrade, board);
			activeTrade = nullptr;
			break;
		case ActionType::RejectTrade:
			activeTrade = nullptr;
			break;

		case ActionType::BuyProp: {
			RentableCard* target = dynamic_cast<RentableCard*>(board.cards[action.targetId].get());
			if(target != nullptr) curPlayer.purchase(target, board);
			break;
		}

		case ActionType::Auction: {
			RentableCard* target = dynamic_cast<RentableCard*>(board.cards[action.targetId].get());
			if(target != nullptr){
				activeAuction = std::make_unique<Auction>(action.targetId);
				for(int i = 0; i < players.size(); i++) activeAuction->biddingPlayers.push_back(i);
			}
			break;
		}
		case ActionType::Bid: {
			if(
				activeAuction != nullptr &&
				(action.amount > activeAuction->highestBid) && 
				action.playerId != activeAuction->highestBidderId
			){
				activeAuction->highestBid = action.amount;
				activeAuction->highestBidderId = action.playerId;
			}
			break;
		}
		case ActionType::Fold:
			if(activeAuction != nullptr){
				std::vector<int>& bidders = activeAuction->biddingPlayers;
				for(int i = 0; i < bidders.size(); i++){
					if(bidders[i] == action.playerId){
						bidders.erase(bidders.begin()+i);
						if(bidders.size() == 1){
							RentableCard* card = dynamic_cast<RentableCard*>(board.cards[activeAuction->cardId].get());
							if(card != nullptr) players[bidders[i]].purchase(card, board);
						}
					}
				}
			}
			break;

		case ActionType::UseGOJF:
			if(curPlayer.isInJail() && curPlayer.getGOJF() > 0){
				curPlayer.decGOJF();
				curPlayer.leaveJail();
				rollDice(curPlayer);
			}
			break;
		case ActionType::PayJailFine:
			if(curPlayer.isInJail()){
				curPlayer.removeMoney(JAIL_LEAVE_FEE);
				curPlayer.leaveJail();
				rollDice(curPlayer);
			}
			break;
		case ActionType::EndTurn: {
			if(rolled){
				turn += 1;
				activePlayer = &players[turn % NUM_PLAYERS];
				rolled = false;
			}
			break;
		}
		default:
			break;
	}
	return ar;
}

void Game::rollDice(Player& player){
	int dice1, dice2;
	int loc;

	dice1 = getRandomInt(1, 6);
	dice2 = getRandomInt(1, 6);

	latestDiceRoll = dice1 + dice2;
	rolled = true;

	if(!player.isInJail()){
		if(dice1 == dice2) numRolledDoubles+=1;
		else numRolledDoubles = 0;

		if(numRolledDoubles >= 3){
			player.goToJail(board);
			numRolledDoubles = 0;
		}
		else{
			board.move(latestDiceRoll, player, *this);
		}
	}
	else {
		if(dice1 == dice2){
			player.leaveJail();
			board.move(latestDiceRoll, player, *this);
		}
		else{
			player.incRoundsInJail();

			if(player.getRoundsInJail() >= 3){
				player.removeMoney(JAIL_LEAVE_FEE);
				player.leaveJail();

				board.move(latestDiceRoll, player, *this);
			}
		}
	}
}

std::vector<ActionType> Game::getLegalActions(Player* player){
	std::vector<ActionType> legal;
	if(!rolled){
		legal.push_back(ActionType::RollDice);
		if(player->isInJail()){
			if(player->getBalance() > JAIL_LEAVE_FEE) legal.push_back(ActionType::PayJailFine);
			if(player->getGOJF() > 0) legal.push_back(ActionType::UseGOJF);
		}
	}
	else {
		legal.push_back(ActionType::EndTurn);
		RentableCard* landedOn = dynamic_cast<RentableCard*>(board.cards[player->getLocation()].get());
		if(landedOn != nullptr && landedOn->whoOwnsMe() == nullptr){
			legal.push_back(ActionType::BuyProp);
			legal.push_back(ActionType::Auction);
		}
	}
	if(board.getPersonalBuildable(player).size() > 0) legal.push_back(ActionType::BuildHouse);
	if(board.getPersonalSellable(player).size() > 0) legal.push_back(ActionType::SellHouse);
	if(board.getPersonalMortgageable(player).size() > 0) legal.push_back(ActionType::Mortgage);
	if(board.getPersonalUnmortgageable(player).size() > 0) legal.push_back(ActionType::Unmortgage);

	if(activeTrade == nullptr) legal.push_back(ActionType::ProposeTrade);
	else {
		legal.push_back(ActionType::AcceptTrade);
		legal.push_back(ActionType::RejectTrade);
	}

	if(activeAuction){
		for(int i: activeAuction->biddingPlayers){
			if(&players[i] == player){
				legal.push_back(ActionType::Bid);
				legal.push_back(ActionType::Fold);
			}
		}
	}

	return legal;
}

Board& Game::getBoard() {
	return board;
}

std::vector<Player>& Game::getPlayers(){
	return players;
}

int Game::getTurn(){
	return turn;
}

int Game::getLatestDiceRoll(){
	return latestDiceRoll;
}

void Game::setLatestDiceRoll(int roll){
	latestDiceRoll = roll;
}

int Game::getRandomInt(int min, int max){
    std::uniform_int_distribution<int> distrib(min, max);
	return distrib(gen);
}

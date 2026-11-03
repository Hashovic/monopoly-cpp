#include "Game.h"
#include "Player.h"
#include "Constants.h"
#include "Cards/Rentable/RentableCard.h"
#include <format>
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

PlayerActionResult Game::step(const Action& action){
	PlayerActionResult playerAR(action.player);
	Player& curPlayer = *action.player;

	switch (action.type) {
		case ActionType::RollDice:
			playerAR = rollDice(curPlayer);
			break;

		case ActionType::BuildHouse: {
			Property* targetProp = std::get<Property*>(action.target);
			curPlayer.buildHouse(targetProp, board);
			break;
		}

		case ActionType::SellHouse:{
			Property* targetProp = std::get<Property*>(action.target);
			curPlayer.sellHouse(targetProp, board);
			break;
		}

		case ActionType::Mortgage: {
			RentableCard* target = std::get<RentableCard*>(action.target);
			curPlayer.mortgage(target, board);
			break;
		}
		case ActionType::Unmortgage: {
			RentableCard* target = std::get<RentableCard*>(action.target);
			curPlayer.unmortgage(target, board);
			break;
		}

		case ActionType::ProposeTrade:
			activeTrade = std::get<TradeOffer>(action.target);
			break;
		case ActionType::AcceptTrade: {
			if(activeTrade){
				curPlayer.acceptTrade(activeTrade.value(), board);
			}
			activeTrade = std::nullopt;
			break;
		}
		case ActionType::RejectTrade:
			activeTrade = std::nullopt;
			break;

		case ActionType::BuyProp: {
			RentableCard* target = std::get<RentableCard*>(action.target);
			if(target != nullptr) target->purchase(&curPlayer, board);
			break;
		}

		case ActionType::Auction: {
			RentableCard* target = std::get<RentableCard*>(action.target);
			if(target != nullptr){
				activeAuction = std::make_unique<Auction>(std::get<RentableCard*>(action.target));
				for(int i = 0; i < players.size(); i++) activeAuction->biddingPlayers.push_back(&players[i]);
			}
			break;
		}
		case ActionType::Bid: {
			if(activeAuction != nullptr){
				int amount = std::get<int>(action.target);
				if(
					(amount > activeAuction->highestBid) && 
					action.player != activeAuction->highestBidder
				){
					activeAuction->highestBid = amount;
					activeAuction->highestBidder = action.player;
				}
			}
			break;
		}
		case ActionType::Fold:
			if(activeAuction != nullptr){
				std::vector<Player*>& bidders = activeAuction->biddingPlayers;
				for(int i = 0; i < bidders.size(); i++){
					if(bidders[i] == action.player){
						bidders.erase(bidders.begin()+i);
						if(bidders.size() == 1 && activeAuction->highestBid != MIN_BID_AMOUNT){
							RentableCard* card = activeAuction->card;
							if(card != nullptr) card->purchase(bidders[0], board, activeAuction->highestBid);
							activeAuction = nullptr;
						}
						else if(bidders.size() == 0){
							activeAuction = nullptr;
							returnedToBank = true;
						}
						break;
					}
				}
			}
			break;

		case ActionType::UseGOJF:
			if(curPlayer.isInJail() && curPlayer.getGOJF() > 0){
				curPlayer.decGOJF();
				curPlayer.leaveJail();
				playerAR = rollDice(curPlayer);
			}
			break;
		case ActionType::PayJailFine:
			if(curPlayer.isInJail()){
				curPlayer.removeMoney(JAIL_LEAVE_FEE);
				curPlayer.leaveJail();
				playerAR = rollDice(curPlayer);
			}
			break;
		case ActionType::EndTurn: {
			if(rolled){
				turn += 1;
				activePlayer = &players[turn % NUM_PLAYERS];
				rolled = false;
				returnedToBank = false;
			}
			break;
		}
		default:
			break;
	}
	return playerAR;
}

void Game::checkBankrupt(){
	for(Player& player: players){
		if(player.getBalance() < 0 && player.checkIfBankrupt(board)) endGame();
		else if(player.getBalance() < 0){
			// Nothing for now
		}
	}
}


bool Game::isOver() {
	return gameEnd;
}

void Game::endGame() {
	gameEnd = true;
}

std::optional<TradeOffer>& Game::getActiveTrade(){
	return activeTrade;
}

PlayerActionResult Game::rollDice(Player& player){
	std::vector<ActionResult> res;
	int dice1, dice2;
	int loc;

	dice1 = getRandomInt(1, 6);
	dice2 = getRandomInt(1, 6);

	// PROBLEM WITH DOUBLES NOT WORKING (SHOULD BE PROMPTED TO ROLL AGAIN)
	latestDiceRoll = dice1 + dice2;
	rolled = true;

	res.push_back(ActionResult(std::format("rolled {} & {} ({})", dice1, dice2, latestDiceRoll)));

	if(!player.isInJail()){
		if(dice1 == dice2){
			numRolledDoubles+=1;
			res.push_back(ActionResult("rolled doubles"));
		}
		else numRolledDoubles = 0;

		if(numRolledDoubles >= 3){
			res.push_back(ActionResult("too lucky... GO TO JAIL"));
			player.goToJail(board);
			numRolledDoubles = 0;
		}
		else{
			res.push_back(board.move(latestDiceRoll, player, *this));
		}
	}
	else {
		if(dice1 == dice2){
			res.push_back(ActionResult("rolled doubles"));
			player.leaveJail();
			res.push_back(board.move(latestDiceRoll, player, *this));
		}
		else{
			res.push_back(ActionResult("no doubles"));
			player.incRoundsInJail();

			if(player.getRoundsInJail() >= MAX_ROUNDS_JAIL){
				res.push_back(ActionResult("too long in jail... this isn't free housing!!"));
				player.removeMoney(JAIL_LEAVE_FEE);
				player.leaveJail();

				res.push_back(board.move(latestDiceRoll, player, *this));
			}
			else res.push_back(ActionResult("staying in jail for now"));
		}
	}
	checkBankrupt();

	return PlayerActionResult(&player, res);
}

std::vector<ActionType> Game::getLegalActions(Player* player){
	std::vector<ActionType> legal;
	// If the non-active player is given a turn, it should only be the case
	// that they are able to accept or reject a trade, nothing else
	if(activeTrade && player != activePlayer){
		legal.push_back(ActionType::AcceptTrade);
		legal.push_back(ActionType::RejectTrade);
		return legal;
	}

	if(player->getBalance() < 0){
		legal.push_back(ActionType::FixNegBalance);
		if(board.getPersonalSellable(player).size() > 0) legal.push_back(ActionType::SellHouse);
		if(board.getPersonalMortgageable(player).size() > 0) legal.push_back(ActionType::Mortgage);
		return legal;
	}

	if(board.getPersonalBuildable(player).size() > 0) legal.push_back(ActionType::BuildHouse);
	if(board.getPersonalSellable(player).size() > 0) legal.push_back(ActionType::SellHouse);
	if(board.getPersonalMortgageable(player).size() > 0) legal.push_back(ActionType::Mortgage);
	if(board.getPersonalUnmortgageable(player).size() > 0) legal.push_back(ActionType::Unmortgage);

	if(!activeTrade) legal.push_back(ActionType::ProposeTrade);

	if(activeAuction){
		for(Player* p: activeAuction->biddingPlayers){
			if(p == player){
				legal.push_back(ActionType::Bid);
				legal.push_back(ActionType::Fold);
			}
		}
	}
	if(!rolled){
		if(player->isInJail()){
			if(player->getBalance() > JAIL_LEAVE_FEE) legal.push_back(ActionType::PayJailFine);
			if(player->getGOJF() > 0) legal.push_back(ActionType::UseGOJF);
		}
		legal.push_back(ActionType::RollDice);
	}
	else {
		if(numRolledDoubles > 0) legal.push_back(ActionType::RollDice);
		else legal.push_back(ActionType::EndTurn);

		RentableCard* landedOn = dynamic_cast<RentableCard*>(board.cards[player->getLocation()].get());
		if(landedOn != nullptr && landedOn->whoOwnsMe() == nullptr && !returnedToBank){
			legal.push_back(ActionType::BuyProp);
			legal.push_back(ActionType::Auction);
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

Player* Game::getActivePlayer(){
	return activePlayer;
}


Auction* Game::getActiveAuction(){
	return activeAuction.get();
}

int Game::getRandomInt(int min, int max){
    std::uniform_int_distribution<int> distrib(min, max);
	return distrib(gen);
}

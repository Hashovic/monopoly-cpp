#include "Game.h"
#include "Player.h"
#include "Constants.h"
#include "Cards/Rentable/RentableCard.h"
#include <format>
#include <vector>

Action::Action(): player(nullptr), type(ActionType::None) {};
Action::Action(Player* player): player(player), type(ActionType::None) {};
Action::Action(Player* player, ActionType type): player(player), type(type) {};
Action::Action(Player* player, ActionType type, std::variant<Property*,RentableCard*, Player*, TradeOffer, int, TradePossibility> target):
	player(player),
	type(type),
	target(target)
{};

TradePossibility::TradePossibility(): player(nullptr), giveable({}), cashGiveable(0), gojfGiveable(0){}
TradePossibility::TradePossibility(Player* player, std::vector<RentableCard*> cards, int cash, int gojf)
	:player(player), giveable(cards), cashGiveable(cash), gojfGiveable(gojf)
{}

TradeContext::TradeContext(std::vector<RentableCard*> giveable, int cash, int gojf, std::vector<TradePossibility> others)
	:giveable(giveable), cashGiveable(cash), gojfGiveable(gojf), others(others)
{}

Game::Game():
	players {
		Player("Player 01"),
		Player("Player 02"),
		Player("Player 03"),
		Player("Player 04"),
	},
	seed(std::random_device{}()),
	gen(seed),
	board(gen),
	activePlayer(&players[0])
{}

Game::Game(unsigned int seed):
	players {
		Player("Player 01"),
		Player("Player 02"),
		Player("Player 03"),
		Player("Player 04"),
	},
	seed(seed),
	gen(seed),
	board(gen),
	activePlayer(&players[0])
{}


PlayerActionResult Game::step(const Action& action){
	PlayerActionResult playerAR(action.player);
	Player& curPlayer = *action.player;

	if(!isLegal(action)) return {
		&curPlayer, {{false, "ILLEGAL ACTION", true}}
	};

	switch (action.type) {
		case ActionType::RollDice:
			playerAR.ar = rollDice(curPlayer);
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
			playerAR.ar.push_back(curPlayer.mortgage(target, board));
			break;
		}
		case ActionType::Unmortgage: {
			RentableCard* target = std::get<RentableCard*>(action.target);
			playerAR.ar.push_back(curPlayer.unmortgage(target, board));
			break;
		}

		case ActionType::ProposeTrade:
			activeTrade = std::get<TradeOffer>(action.target);
			playerAR.ar.push_back({"proposed trade"});
			auxPlayer = activeTrade->recepient;
			break;
		case ActionType::AcceptTrade: {
			if(activeTrade) curPlayer.acceptTrade(activeTrade.value(), board);
			activeTrade = std::nullopt;
			auxPlayer = nullptr;

			playerAR.ar.push_back({"accepted trade"});
			break;
		}
		case ActionType::RejectTrade:
			activeTrade = std::nullopt;
			auxPlayer = nullptr;
			playerAR.ar.push_back({"rejected trade"});
			break;

		case ActionType::BuyProp: {
			RentableCard* target = std::get<RentableCard*>(action.target);
			if(target != nullptr) playerAR.ar.push_back(target->purchase(&curPlayer, board));
			break;
		}

		case ActionType::Auction: {
			RentableCard* target = std::get<RentableCard*>(action.target);
			if(target != nullptr){
				activeAuction = std::make_unique<Auction>(target);
				auxPlayer = &curPlayer;
				for(int i = 0; i < players.size(); i++) activeAuction->biddingPlayers.push_back(&players[i]);
				playerAR.ar.push_back({
					std::format("started auction for {}", target->getName())
				});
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
					auxPlayer = getNextBidder();
					playerAR.ar.push_back({
						std::format("bid ${}", amount)
					});
					std::vector<Player*>& bidders = activeAuction->biddingPlayers;
					if(bidders.size() == 1 && activeAuction->highestBid != MIN_BID_AMOUNT){
						RentableCard* card = activeAuction->card;
						if(card != nullptr) playerAR.ar.back() += {
							bidders[0]->getName() + " " + card->purchase(
								bidders[0],
								board,
								activeAuction->highestBid
							).message
						};
						activeAuction = nullptr;
						auxPlayer = nullptr;
					}
				}
			}
			break;
		}
		case ActionType::Fold:
			if(activeAuction != nullptr){
				std::vector<Player*>& bidders = activeAuction->biddingPlayers;
				for(int i = 0; i < bidders.size(); i++){
					if(bidders[i] == action.player){
						auxPlayer = getNextBidder();
						bidders.erase(bidders.begin()+i);
						playerAR.ar.push_back({"folded"});
						RentableCard* card = activeAuction->card;
						if(bidders.size() == 1 && activeAuction->highestBid != MIN_BID_AMOUNT){
							if(card != nullptr) playerAR.ar.back() += {bidders[0]->getName() + " " + card->purchase(bidders[0], board, activeAuction->highestBid).message};
							activeAuction = nullptr;
							auxPlayer = nullptr;
						}
						else if(bidders.size() == 0){
							activeAuction = nullptr;
							auxPlayer = nullptr;
							returnedToBank = true;
							playerAR.ar.push_back({true, card->getName() + " returned to bank", true});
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
				playerAR.ar = rollDice(curPlayer);
			}
			break;
		case ActionType::PayJailFine:
			if(curPlayer.isInJail()){
				curPlayer.removeMoney(JAIL_LEAVE_FEE);
				curPlayer.leaveJail();
				playerAR.ar = rollDice(curPlayer);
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

		case ActionType::GiveUp: endGame(); break;

		default:
			break;
	}
	return playerAR;
}

void Game::checkBankrupt(){
	for(Player& player: players){
		if(player.getBalance() < 0 && player.checkIfBankrupt(board)) endGame();
		else if(player.getBalance() < 0){
			auxPlayer = &player;
			return;
		}
	}
}

// i = 0 (WINNER)
std::vector<Player*> Game::getStandings(){
	std::vector<Player*> standings;
	for(Player& p: players){
		int net = p.getNet(board);
		if(standings.empty()) standings.push_back(&p);
		else{
			bool added = false;
			for(int i = 0; i < standings.size(); i++){
				if(standings[i]->getNet(board) <= net){
					standings.insert(standings.begin()+i, &p);
					added = true;
					break;
				}
			}
			if(!added) standings.push_back(&p);
		}
	}

	return standings;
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

std::vector<ActionResult> Game::rollDice(Player& player){
	std::vector<ActionResult> res;
	std::vector<ActionResult> temp;
	int dice1, dice2;
	int loc;

	dice1 = getRandomInt(1, 6);
	dice2 = getRandomInt(1, 6);

	latestDiceRoll = dice1 + dice2;
	rolled = true;

	res.push_back({std::format("rolled {} & {} ({}){}", dice1, dice2, latestDiceRoll, dice1 == dice2 ? " (DOUBLES)" : "")});

	if(!player.isInJail()){
		if(dice1 == dice2){
			numRolledDoubles+=1;
		}
		else numRolledDoubles = 0;

		if(numRolledDoubles >= 3){
			res.push_back({"was too lucky... GO TO JAIL"});
			player.goToJail(board);
			numRolledDoubles = 0;
		}
		else{
			temp = board.move(latestDiceRoll, player, *this);
		}
	}
	else {
		if(dice1 == dice2){
			res.push_back(ActionResult("rolled doubles"));
			player.leaveJail();
			temp = board.move(latestDiceRoll, player, *this);
		}
		else{
			res.push_back(ActionResult("no doubles"));
			player.incRoundsInJail();

			if(player.getRoundsInJail() >= MAX_ROUNDS_JAIL){
				res.push_back({"too long in jail... this isn't free housing!!"});
				player.removeMoney(JAIL_LEAVE_FEE);
				player.leaveJail();

				temp = board.move(latestDiceRoll, player, *this);
			}
			else res.push_back({"stays in jail for now"});
		}
	}

	res.insert(res.end(), temp.begin(), temp.end());

	checkBankrupt();

	return res;
}

Player* Game::getCurrentActor(){
	return auxPlayer != nullptr ? auxPlayer: activePlayer;
}

Mode Game::getCurrentMode(){
	if(activeAuction) return Mode::Auction;
	if(activeTrade) return Mode::Trade;
	for(Player& player: players) if(&player == auxPlayer && auxPlayer->getBalance() < 0) return Mode::Debt;
	return Mode::Normal;
}

bool Game::isLegal(const Action& action){
	Mode mode = getCurrentMode();
	if(action.player == getCurrentActor()){
		switch(action.type){
			case ActionType::RollDice: {
				if(mode == Mode::Normal){
					if(!rolled) return true;
					else if(numRolledDoubles > 0 && !action.player->isInJail()) return true;
				}
				break;
			}

			case ActionType::EndTurn:
				if(mode == Mode::Normal){
					if(rolled && (numRolledDoubles == 0 || action.player->isInJail())) return true;
				}
				break;

			case ActionType::BuyProp: {
				if(mode == Mode::Normal){
					if(auto card = std::get_if<RentableCard*>(&action.target)){
						RentableCard* landedOn = *card;
						if(
							landedOn != nullptr &&
							landedOn->whoOwnsMe() == nullptr &&
							!returnedToBank &&
							activePlayer->getLiquid(board) >= landedOn->getPrice()
						) return true;
					}
				}
				break;
			}
			case ActionType::Auction: {
				if(mode == Mode::Normal){
					if(auto card = std::get_if<RentableCard*>(&action.target)){
						RentableCard* landedOn = *card;
						if(
							landedOn != nullptr &&
							landedOn->whoOwnsMe() == nullptr &&
							!returnedToBank
						) return true;
					}
				}
				break;
			}

			case ActionType::Bid: {
				if(mode == Mode::Auction){
					for(Player* p: activeAuction->biddingPlayers){
						if(p == action.player){
							if(const int* target = std::get_if<int>(&action.target)){
								int amount = *target;
								if(
									action.player == auxPlayer &&
									action.player->getBalance() >= amount
								) return true;
							}
						}
					}
				}
				break;
			}
			case ActionType::Fold: {
				if(mode == Mode::Auction){
					for(Player* p: activeAuction->biddingPlayers){
						if(p == action.player && action.player == auxPlayer) return true;
					}
				}
				break;
			}

			case ActionType::UseGOJF:
				if(mode == Mode::Normal && !rolled && action.player->isInJail() && action.player->getGOJF() > 0) return true;
				break;

			case ActionType::PayJailFine:
				if(mode == Mode::Normal && !rolled && action.player->isInJail() && action.player->getBalance() > JAIL_LEAVE_FEE) return true;
				break;

			case ActionType::BuildHouse:
				if(mode == Mode::Normal){
					if(auto card = std::get_if<Property*>(&action.target)){
						Property* prop = *card;
						if(action.player->getBalance() >= prop->getPricePerHouse()){
							std::vector<Property*> buildable = board.getPersonalBuildable(action.player);
							for(Property* b: buildable) if(b == prop) return true;
						}
					}
				}
				break;

			case ActionType::SellHouse:
				if(mode == Mode::Normal || mode == Mode::Auction || mode == Mode::Debt){
					if(auto card = std::get_if<Property*>(&action.target)){
						Property* prop = *card;
						std::vector<Property*> sellable = board.getPersonalSellable(action.player);
						for(Property* s: sellable) if(s == prop) return true;
					}
				}
				break;

			case ActionType::Mortgage:
				if(mode == Mode::Normal || mode == Mode::Auction || mode == Mode::Debt){
					if(auto target = std::get_if<RentableCard*>(&action.target)){
						RentableCard* card = *target;
						std::vector<RentableCard*> mortgageable = board.getPersonalMortgageable(action.player);
						for(RentableCard* m: mortgageable) if(m == card) return true;
					}
				}
				break;

			case ActionType::Unmortgage:
				if(mode == Mode::Normal){
					if(auto target = std::get_if<RentableCard*>(&action.target)){
						RentableCard* card = *target;
						if(action.player->getBalance() >= card->getUnmortgageValue()){
							std::vector<RentableCard*> unmortgageable = board.getPersonalUnmortgageable(action.player);
							for(RentableCard* u: unmortgageable) if(u == card) return true;
						}
					}
				}
				break;
			case ActionType::ProposeTrade:
				if(mode == Mode::Normal){
					if(auto target = std::get_if<TradeOffer>(&action.target)){
						TradeOffer offer = *target;
						if(
							!activeTrade &&
							offer.proposer == action.player &&
							!(offer.give.empty() && offer.receive.empty() && offer.gojf == 0)
						){
							for(RentableCard* p: offer.give){
								bool found = false;
								for(RentableCard* q: board.getPersonalTradeable(offer.proposer)){
									if(p == q) found = true;
								}
								if(!found) return false;
							}
							for(RentableCard* r: offer.receive){
								bool found = false;
								for(RentableCard* q: board.getPersonalTradeable(offer.recepient)){
									if(r == q) found = true;
								}
								if(!found) return false;
							}
							if(offer.cash < 0 && offer.proposer->getBalance() < -offer.cash) break;
							if(offer.cash > 0 && offer.recepient->getBalance() < offer.cash) break;
							if(offer.gojf < 0 && offer.proposer->getGOJF() < -offer.gojf) break;
							if(offer.gojf > 0 && offer.recepient->getGOJF() < offer.gojf) break;

							for(Player& r: players) if(offer.recepient != action.player && offer.recepient == &r) return true;
						}
					}
				}
				break;

			case ActionType::AcceptTrade:
				if(mode == Mode::Trade && activeTrade && activeTrade->recepient == action.player) return true;
				break;

			case ActionType::RejectTrade:
				if(mode == Mode::Trade && activeTrade && activeTrade->recepient == action.player) return true;
				break;

			case ActionType::FixNegBalance:
				if(mode == Mode::Debt && action.player->getBalance() < 0 && action.player->getLiquid(board) >= 0) return true;
				break;

			case ActionType::GiveUp:
				if(mode == Mode::Debt && action.player->getBalance() < 0) return true;
				break;

			default:
				break;
		}
	}
	return false;
}


std::vector<Action> Game::getLegalActions(Player* player){
	std::vector<Action> legal;

	std::vector<Property*> sellable = board.getPersonalSellable(player);
	std::vector<Property*> buildable = board.getPersonalBuildable(player);
	std::vector<RentableCard*> mortgageable = board.getPersonalMortgageable(player);
	std::vector<RentableCard*> unmortgageable = board.getPersonalUnmortgageable(player);
	// std::vector<TradePossibility> possibleTrades = getTradePossibilities(player);
	RentableCard* landedOn = dynamic_cast<RentableCard*>(board.cards[player->getLocation()].get());
	int highestBid = getHighestBid();

	// If the non-active player is given a turn, it should only be the case
	// that they are able to accept or reject a trade, nothing else
	
	std::vector<Action> possibleActions = {
		{ player, ActionType::AcceptTrade },
		{ player, ActionType::RejectTrade },
		{ player, ActionType::Fold },
		{ player, ActionType::FixNegBalance },
		{ player, ActionType::PayJailFine},
		{ player, ActionType::UseGOJF },
		{ player, ActionType::RollDice },
		{ player, ActionType::PayJailFine},
		{ player, ActionType::UseGOJF },
		{ player, ActionType::BuyProp, landedOn },
		{ player, ActionType::Auction, landedOn },
		{ player, ActionType::EndTurn}
	};

	for(Property* prop: sellable) possibleActions.push_back({ player, ActionType::SellHouse, prop });
	for(Property* prop: buildable) legal.push_back({ player, ActionType::BuildHouse, prop });
	for(RentableCard* card: mortgageable) possibleActions.push_back({ player, ActionType::Mortgage, card });
	for(RentableCard* card: unmortgageable) legal.push_back({ player, ActionType::Unmortgage, card });
	// for(TradePossibility possible: possibleTrades) legal.push_back({ player, ActionType::ProposeTrade, possible });
	
	if(highestBid > 0){
		possibleActions.push_back({ player, ActionType::Bid, highestBid + BID_INC1});
		possibleActions.push_back({ player, ActionType::Bid, highestBid + BID_INC2});
		possibleActions.push_back({ player, ActionType::Bid, highestBid + BID_INC3});
		possibleActions.push_back({ player, ActionType::Bid, highestBid + BID_INC4});
	}

	for(Action a: possibleActions){
		if(isLegal(a)) legal.push_back(a);
	}

	return legal;

}

int Game::getHighestBid(){
	if(activeAuction == nullptr) return -1;
	else return activeAuction->highestBid;
}


std::vector<TradePossibility> Game::getTradePossibilities(Player* proposer){
	std::vector<TradePossibility> possibilities;

	bool hasTradeable = !board.getPersonalTradeable(proposer).empty();

	for(Player& player: players){
		if(&player != proposer){
			std::vector<RentableCard*> cards = board.getPersonalTradeable(&player);
			if(hasTradeable || proposer->getGOJF() > 0 || !cards.empty() || player.getGOJF() > 0){
				possibilities.push_back({
					&player,
					cards,
					player.getBalance(),
					player.getGOJF()
				});
			}
		}
	}

	return possibilities;
}

TradeContext Game::getTradeContext(Player* proposer){
	return {
		board.getPersonalTradeable(proposer),
		proposer->getBalance(),
		proposer->getGOJF(),
		getTradePossibilities(proposer)
	};
}

Player* Game::getNextBidder(){
	Player* next = nullptr;
	if(activeAuction != nullptr){
		std::vector<Player*> biddingPlayers = activeAuction->biddingPlayers;
		for(int i = 0; i < biddingPlayers.size(); i++){
			if(biddingPlayers[i] == auxPlayer) next = biddingPlayers[(i+1) % biddingPlayers.size()];
		}
	}
	return next;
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

Player* Game::getAuxPlayer(){
	return auxPlayer;
}

unsigned int Game::getSeed(){
	return seed;
}

Auction* Game::getActiveAuction(){
	return activeAuction.get();
}

int Game::getRandomInt(int min, int max){
    std::uniform_int_distribution<int> distrib(min, max);
	return distrib(gen);
}

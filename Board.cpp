#include "Board.h"
#include "Cards/Property.h"
#include "Player.h"

Board::Board():
	cards {
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
		Property("Card 01", 2,  0, 100, 50, 90, {10, 20, 30, 40, 50}),
	}
{}

void Board::addMoney(int amount, Player *player){
	player->addMoney(amount);
}

void Board::removeMoney(int amount, Player *player){
	player->removeMoney(amount);
}

void Board::move(int spaces, Player *player){
	player->move(spaces);
}

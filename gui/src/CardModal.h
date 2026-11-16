#pragma once
#include "Game.h"
#include "ofMain.h"
#include "ofxSvg.h"

struct CardState {
public:
	CardState(
		RentableCard* card,
		Player* owner,
		std::string name,
		bool mortStatus,
		int price,
		int mortVal,
		int unmortVal
	);

	RentableCard* card;
	Player* owner;
	std::string name;
	bool mortStatus;
	int price;
	int mortVal;
	int unmortVal;

	virtual ~CardState() = default;
};

struct PropState: CardState {
	PropState(
		RentableCard* card,
		Player* owner,
		std::string name,
		bool mortStatus,
		int price,
		int mortVal,
		int unmortVal,
		int csId,
		int pricePerHouse,
		std::array<int, MAX_HOUSES + 1>
	);
	int csId;
	int pricePerHouse;
	std::array<int, MAX_HOUSES + 1> rent;
};

struct RailState: CardState {
	RailState(
		RentableCard* card,
		Player* owner,
		std::string name,
		bool mortStatus,
		int price,
		int mortVal,
		int unmortVal,
		std::array<int, NUM_RAILROADS> rent
	);
	std::array<int, NUM_RAILROADS> rent;
};

struct UtilState: CardState {
	UtilState(
		RentableCard* card,
		Player* owner,
		std::string name,
		bool mortStatus,
		int price,
		int mortVal,
		int unmortVal,
		std::array<int, NUM_UTIL> rent
	);
	std::array<int, NUM_UTIL> rent;
};

class CardModal {
public:
	CardModal();
	CardModal(std::vector<ofColor> colors);
	void draw();
	void update(RentableCard* card);
	ofVec2f getDimensions();
	void disable();

private:
	ofTrueTypeFont fontS;
	ofTrueTypeFont fontM;
	ofTrueTypeFont fontL;

	std::vector<ofColor> setColors;
	ofxSvg svg;
	ofxSvg svg2;
	ofxSvg train;
	RentableCard* card;
	std::unique_ptr<CardState> state;
	bool isDisabled = true;
	int width = 250; 
	int totalHeight = 0;
};

#include "CardModal.h"
#include "Constants.h"
#include "ofGraphics.h"
#include "ofRectangle.h"
#include <memory>
#include <string>

CardState::CardState(
	RentableCard* card,
	Player* owner,
	std::string name,
	bool mortStatus,
	int price,
	int mortVal,
	int unmortVal
):
	card(card),
	owner(owner),
	name(name),
	mortStatus(mortStatus),
	price(price),
	mortVal(mortVal),
	unmortVal(unmortVal)
{}


PropState::PropState(
	RentableCard* card,
	Player* owner,
	std::string name,
	bool mortStatus,
	int price,
	int mortVal,
	int unmortVal,
	int csId,
	int pricePerHouse,
	std::array<int, MAX_HOUSES + 1> rent):
	CardState(card, owner, name, mortStatus, price, mortVal, unmortVal),
	csId(csId), pricePerHouse(pricePerHouse), rent(rent)
{}

RailState::RailState(
	RentableCard* card,
	Player* owner,
	std::string name,
	bool mortStatus,
	int price,
	int mortVal,
	int unmortVal,
	std::array<int, NUM_RAILROADS> rent):
	CardState(card, owner, name, mortStatus, price, mortVal, unmortVal),
	rent(rent)
{}

UtilState::UtilState(
	RentableCard* card,
	Player* owner,
	std::string name,
	bool mortStatus,
	int price,
	int mortVal,
	int unmortVal,
	std::array<int, NUM_UTIL> rent):
	CardState(card, owner, name, mortStatus, price, mortVal, unmortVal),
	rent(rent)
{}

CardModal::CardModal():
	CardModal({255, 255, 255, 255, 255, 255, 255}) {}

CardModal::CardModal(std::vector<ofColor> colors){
	fontS.load("JetBrainsMonoNerdFontMono-Regular.ttf", 12);
	fontM.load("JetBrainsMonoNerdFontMono-Regular.ttf", 16);
	fontL.load("JetBrainsMonoNerdFontMono-Regular.ttf", 20);
	svg.load("house.svg");
	svg2.load("houseGold.svg");
	train.load("train-front-tunnel.svg");
	setColors = colors;
}

void CardModal::update(RentableCard* card){
	Property* property = dynamic_cast<Property*>(card);
	Railroad* rail = dynamic_cast<Railroad*>(card);
	Utility* util = dynamic_cast<Utility*>(card);
	if(property != nullptr){
		state = std::make_unique<PropState>(
			card,
			card->whoOwnsMe(),
			card->getName(),
			card->getMortgageStatus(),
			card->getPrice(),
			card->getMortgageValue(),
			card->getUnmortgageValue(),
			property->getColorSetId(),
			property->getPricePerHouse(),
			property->getRawRent()
		);
		isDisabled = false;
	}
	else if(rail != nullptr){
		state = std::make_unique<RailState>(
			card,
			card->whoOwnsMe(),
			card->getName(),
			card->getMortgageStatus(),
			card->getPrice(),
			card->getMortgageValue(),
			card->getUnmortgageValue(),
			rail->getRawRent()
		);
		isDisabled = false;
	}
	else if(util != nullptr){
		state = std::make_unique<UtilState>(
			card,
			card->whoOwnsMe(),
			card->getName(),
			card->getMortgageStatus(),
			card->getPrice(),
			card->getMortgageValue(),
			card->getUnmortgageValue(),
			util->getRawMultiplier()
		);
		isDisabled = false;
	}

}

void CardModal::draw(){
	ofSetLineWidth(2);
	PropState* prop = dynamic_cast<PropState*>(state.get());
	RailState* rail = dynamic_cast<RailState*>(state.get());
	UtilState* util = dynamic_cast<UtilState*>(state.get());

	if(!isDisabled){
		std::vector<std::string> footer = {
			"Price:",
			"Mortgage Value:",
			"Unmortgage Value:",
		};
		std::vector<std::string> footer2 = {
			std::to_string(state->price),
			std::to_string(state->mortVal),
			std::to_string(state->unmortVal),
		};
		

		float runHeight = 0;
		int paddingLeft = 10;
		int paddingRight = 10;

		if(totalHeight){
			ofFill();
			ofSetColor(255);
			ofDrawRectangle(0,0,width,totalHeight);
			ofNoFill();
			ofSetColor(0);
			ofDrawRectangle(0,0,width,totalHeight);
		}

		std::string text;
		std::string text2;
		ofRectangle boundingBox;
		text = state->name;
		boundingBox = fontL.getStringBoundingBox(text, 0, 0);
		runHeight = boundingBox.getHeight()+10;
		runHeight += 25;
		if(prop != nullptr){
			ofSetColor(setColors[prop->csId]);
			ofFill();
			ofDrawRectangle(0,0,width,runHeight);
		}
		else if(rail != nullptr){
			ofSetColor(155);
			ofFill();
			ofDrawRectangle(0,0,width,runHeight);
		}
		else if(util != nullptr){
			ofSetHexColor(0xb36be3);
			ofFill();
			ofDrawRectangle(0,0,width,runHeight);
		}
		ofNoFill();
		ofSetColor(0);
		ofDrawLine(0, runHeight, width, runHeight);
		fontL.drawString(text, width/2 - boundingBox.getWidth()/2,runHeight/2+boundingBox.getHeight()/2);
		if(state->owner){
			text = "Owner: " + state->owner->getName();
			boundingBox = fontS.getStringBoundingBox(text, 0, 0);
			runHeight += boundingBox.getHeight()+10;
			fontS.drawString(text, paddingLeft, runHeight);
			runHeight += 10;
			ofDrawLine(0, runHeight, width, runHeight);
		}

		runHeight += 2;

		if(prop != nullptr){
			footer.push_back("Build Cost:");
			footer2.push_back(std::to_string(prop->pricePerHouse));
			text = "Base:";
			text2 = std::to_string(prop->rent[0]);
			boundingBox = fontS.getStringBoundingBox(text2, 0, 0);
			runHeight += boundingBox.getHeight()+10;
			fontS.drawString(text, paddingLeft, runHeight);
			fontS.drawString(text2, width - paddingRight - boundingBox.width, runHeight);
			runHeight += 5;
			text = "Full Set: ";
			text2 = std::to_string(prop->rent[0]*2);
			boundingBox = fontS.getStringBoundingBox(text2, 0, 0);
			runHeight += boundingBox.getHeight()+10;
			fontS.drawString(text, paddingLeft, runHeight);
			fontS.drawString(text2, width - paddingRight - boundingBox.width, runHeight);
			runHeight += 5;
			for(int i = 1; i < prop->rent.size(); i++){
				ofPushMatrix();
				ofTranslate(10,runHeight+5);
				if(i < prop->rent.size()-1){
					for(int j = 0; j < i; j++){
						svg.draw();
						ofTranslate(svg.getWidth(),0);
					}
				}
				else{
					svg2.draw();
				}
				ofPopMatrix();

				text2 = std::to_string(prop->rent[i]);
				boundingBox = fontS.getStringBoundingBox(text2, 0, 0);
				runHeight += boundingBox.getHeight()+10;
				fontS.drawString(text2, width - paddingRight - boundingBox.width, runHeight);
				runHeight += 5;
			}
		}
		else if(rail != nullptr){
			for(int i = 0; i < rail->rent.size(); i++){
				text = to_string(i+1)+ " owned";
				text2 = std::to_string(rail->rent[i]);
				boundingBox = fontS.getStringBoundingBox(text2, 0, 0);
				runHeight += boundingBox.getHeight()+10;
				fontS.drawString(text, paddingLeft, runHeight);
				fontS.drawString(text2, width - paddingRight - boundingBox.width, runHeight);
				runHeight += 5;
			}
		}
		else if(util != nullptr){
			for(int i = 0; i < util->rent.size(); i++){
				text = to_string(i+1)+ " owned";
				text2 = "x" + std::to_string(util->rent[i]);
				boundingBox = fontS.getStringBoundingBox(text2, 0, 0);
				runHeight += boundingBox.getHeight()+10;
				fontS.drawString(text, paddingLeft, runHeight);
				fontS.drawString(text2, width - paddingRight - boundingBox.width, runHeight);
				runHeight += 5;
			}
		}

		runHeight += 10;
		ofDrawLine(0, runHeight, width, runHeight);

		for(int i = 0; i < footer.size(); i++){
			boundingBox = fontS.getStringBoundingBox(footer2[i], 0, 0);
			runHeight += boundingBox.getHeight()+10;
			fontS.drawString(footer[i], paddingLeft, runHeight);
			fontS.drawString(footer2[i], width - paddingRight - boundingBox.width, runHeight);
			runHeight += 5;
		}

		runHeight += 10;
		totalHeight = runHeight;
	}
}
void CardModal::disable(){
	state = nullptr;
	isDisabled = true;
	totalHeight = 0;
}

ofVec2f CardModal::getDimensions(){
	return {(float)width, (float)totalHeight};
}

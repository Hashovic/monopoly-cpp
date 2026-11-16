#include "ofApp.h"
#include "Button.h"
#include "ofAppRunner.h"
#include "ofEvents.h"
#include "ofGraphics.h"
#include "Game.h"
#include <memory>
#include "Cards/Other/Community.h"
#include "Cards/Other/Taxes.h"
#include "Colors.h"
#include "ofMathConstants.h"

//--------------------------------------------------------------
ofApp::ofApp():
	dice(pixBlockSize, 5, 0.6),
	session(game),
	setColors({
		Colors::Brown,
		Colors::SkyBlue,
		Colors::Violet,
		Colors::Orange,
		Colors::Red,
		Colors::Yellow,
		Colors::Green,
		Colors::DarkBlue
	}),
	modal(setColors),
	startButton(pixBlockSize, start.x, start.y, 8, 3, "START")
	// button1(pixBlockSize, start.x, numSubSections+start.y+1, 8, 3, "Hello World!")
{}

//--------------------------------------------------------------
void ofApp::setup(){
	ofSetBackgroundColor(255);
	ofSetCircleResolution(100);
	font.load("JetBrainsMonoNerdFontMono-Regular.ttf", 16);
	state = GameState::Start;
	centerColor.set(255);
	cardLocations = fillLocations(game.getBoard().cards);
}


//--------------------------------------------------------------
void ofApp::update(){
	// float dt = ofGetLastFrameTime();
	// playerX += velX * dt;
	if(state == GameState::Start){
	}
	else if(state == GameState::Game){
	}
	else if(state == GameState::End){
	}
}

//--------------------------------------------------------------
void ofApp::draw(){
	if(state == GameState::Start){
		startButton.draw();
	}
	else if(state == GameState::Game){
		drawGrid();
		drawBoard();
		drawCenter();
		drawPlayer(cardLocations[game.getPlayers()[0].getLocation()].loc, 0.3, {255, 100, 100});
		drawPlayer(cardLocations[5].loc, 0.3, {255, 200, 100});
		drawPlayer(cardLocations[25].loc, 0.3, {200, 100, 200});
		drawPlayer(cardLocations[39].loc, 0.3, {100, 100, 255});
		dice.draw({10,10}, 1+(dice1%6), 1+(dice2%6));
		// button1.draw();
		if(activeModalIndex > 0){
			ofPushMatrix();
			CardInfo info = cardLocations[activeModalIndex];
			float angle = info.orientation * PI / 180;
			ofVec2f opp = getOtherCorner(info) * pixBlockSize;
			float h_extra = 0;
			float w_extra = 0;
			if(info.orientation > 45 && info.orientation < 225){
				h_extra = modalDim.y;
				w_extra = modalDim.x;
			}
			ofVec2f modalLoc{
				opp.x - (float) cos(angle)*(cardDimensions.x*pixBlockSize/2 + modalDim.x/2) - w_extra,
				opp.y + (float) sin(angle)*(-cardDimensions.x*pixBlockSize/2 + modalDim.y/2) - h_extra 
			};

			if(modalLoc.y + modalDim.y > ofGetWindowHeight()) modalLoc.y = ofGetWindowHeight() - modalDim.y;
			if(modalLoc.y < 0) modalLoc.y = 0;

			ofTranslate(modalLoc);
			modal.draw();
			modalDim = modal.getDimensions();
			ofPopMatrix();
		}
	}
	else if(state == GameState::End){
	}
}

int ofApp::checkClick(int mouseX, int mouseY){
	for(int i = 0; i < cardLocations.size(); i++){
		ofVec2f otherCorner = getOtherCorner(cardLocations[i]);
		ofRectangle area{cardLocations[i].loc*pixBlockSize, otherCorner*pixBlockSize};
		if (area.inside(mouseX, mouseY)) return i;
	}
	return -1;
}

ofVec2f ofApp::getOtherCorner(CardInfo info){
	float t = info.orientation * PI / 180;
	return {
		(float)(cardDimensions.x*cos(t)- cardDimensions.y*sin(t)) + info.loc.x,
		(float)(cardDimensions.y*cos(t) + cardDimensions.x*sin(t)) + info.loc.y
	};
}

void ofApp::drawPlayer(ofVec2f loc, float scale, ofColor color){
	ofNoFill();
	ofSetColor(color);
	ofPushMatrix();
	ofTranslate(loc.x*pixBlockSize, loc.y*pixBlockSize);
	ofSetLineWidth(2);

	float scaledPix = pixBlockSize * scale;

	// bounding box
	// ofDrawRectangle(0, 0, 5*scaledPix, 8*scaledPix);

	ofBeginShape();
	ofVertex(0, 8 * scaledPix);
	ofBezierVertex(
		0,
		2 * scaledPix,
		5 * scaledPix,
		2 * scaledPix,
		5 * scaledPix,
		8 * scaledPix
	);
	ofVertex(0, 8 * scaledPix);
	ofEndShape();
	ofDrawCircle(2.5 * scaledPix, 1.75 * scaledPix, 1.5 * scaledPix);
	ofPopMatrix();
}

void ofApp::drawGrid(){
	ofNoFill();
	ofSetHexColor(0x000000);
	ofSetLineWidth(1.0);
	ofPushMatrix();
	for(int i = 0; i < numSubSections+20; i++){
		ofPushMatrix();
		for(int j = 0; j < numSubSections+20; j++){
			ofDrawRectangle(0, 0, pixBlockSize, pixBlockSize);
			ofTranslate(pixBlockSize, 0);
		}
		ofPopMatrix();
		ofTranslate(0, pixBlockSize);
	}
	ofPopMatrix();
	ofSetLineWidth(2.0);
}

void ofApp::drawCard(int gridWidth, int gridHeight, ofColor color){
	ofFill();
	ofSetColor(255);
	ofDrawRectangle(0, 0, pixBlockSize * gridWidth, pixBlockSize * gridHeight);
	ofNoFill();
	ofSetColor(0);
	ofDrawRectangle(0, 0, pixBlockSize * gridWidth, pixBlockSize * gridHeight);
	ofFill();
	ofSetColor(color);
	ofDrawRectangle(0, 0, pixBlockSize * gridWidth, pixBlockSize * ((float) gridWidth/3));
	ofNoFill();
	ofSetColor(0);
	ofDrawRectangle(0, 0, pixBlockSize * gridWidth, pixBlockSize * ((float) gridWidth/3));
}

void ofApp::drawPlainCard(int gridWidth, int gridHeight, ofColor color){
	ofFill();
	ofSetColor(color);
	ofDrawRectangle(0, 0, pixBlockSize * gridWidth, pixBlockSize * gridHeight);
	ofNoFill();
	ofSetColor(0);
	ofDrawRectangle(0, 0, pixBlockSize * gridWidth, pixBlockSize * gridHeight);
}

void ofApp::drawCenter(){
	ofFill();
	ofSetColor(centerColor);
	ofDrawRectangle((start.x+cardDimensions.y)*pixBlockSize, (start.y+cardDimensions.y)*pixBlockSize, pixBlockSize * (numSubSections-1), pixBlockSize * (numSubSections-1));
}

std::vector<CardInfo> ofApp::fillLocations(const std::array<std::unique_ptr<Card>, NUM_CARDS>& cards){
	std::vector<CardInfo> locs;
	ofVec2f cur(start.x, start.y);
	float angle;
	int rev = 1;
	int changeDir = cards.size()/4;

	for(long unsigned int i = 0; i < cards.size(); i++){
		angle = (int)(i / changeDir)*90.0f;
		if((i / changeDir) > 1) rev = -1;

		Property* prop = dynamic_cast<Property*>(cards[i].get());
		Railroad* rail = dynamic_cast<Railroad*>(cards[i].get());
		Utility* util = dynamic_cast<Utility*>(cards[i].get());
		Community* comm = dynamic_cast<Community*>(cards[i].get());
		Taxes* tax = dynamic_cast<Taxes*>(cards[i].get());

		CardType type;

		if(prop != nullptr) type = CardType::Prop;
		else if(rail != nullptr) type = CardType::Rail;
		else if(util != nullptr) type = CardType::Util;
		else if(comm != nullptr) type = CardType::Community;
		else if(tax != nullptr) type = CardType::Tax;
		else type = CardType::Corner;

		if(i != 0){
			if (i % (2*changeDir) == 0) cur.y += -rev*cardDimensions.y;
			else if (i % (changeDir) == 0) cur.x += rev*cardDimensions.y;
		}

		if(prop != nullptr) locs.push_back({cur, angle, type, setColors[prop->getColorSetId()]});
		else locs.push_back({cur, angle, type});

		if(i % (2*changeDir) == 0) cur.x += rev*cardDimensions.y;
		else if(i % (changeDir) == 0) cur.y += rev*cardDimensions.y;
		else if((i / changeDir) % 2 == 0) cur.x += rev*cardDimensions.x;
		else cur.y += rev*cardDimensions.x;

	}

	return locs;
}

void ofApp::drawBoard(){
	int inc = 255/10;
	ofColor color(0, 0, 128);
	ofColor add(inc, inc, inc);
	int count = 0;
	for(long unsigned int i = 0; i < cardLocations.size(); i++){
		color += add;
		if(count++ % 10 == 0) color = ofColor(0,0,128);
		
		ofPushMatrix();
		ofTranslate(pixBlockSize * cardLocations[i].loc);
		ofRotateDeg(cardLocations[i].orientation);
		switch(cardLocations[i].type){
			case CardType::Corner: {
				drawPlainCard(cardDimensions.y, cardDimensions.y, color);
				break;
			}
			case CardType::Prop: {
				drawCard(cardDimensions.x, cardDimensions.y, cardLocations[i].color);
				break;
			}
			case CardType::Rail: {
				drawPlainCard(cardDimensions.x, cardDimensions.y, color);
				break;
			}
			case CardType::Community: {
				drawPlainCard(cardDimensions.x, cardDimensions.y, {0, 255, 255});
				break;
			}

			case CardType::Tax: {
				drawPlainCard(cardDimensions.x, cardDimensions.y, {255, 0, 0});
				break;
			}
			case CardType::Util: {
				drawPlainCard(cardDimensions.x, cardDimensions.y, {255, 255, 0});
				break;
			}

			default: break;
		}
		ofPopMatrix();
	}
}

ofColor ofApp::getSetColor(int csId){
	return setColors[csId];
}

//--------------------------------------------------------------
void ofApp::exit(){

}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){

}

//--------------------------------------------------------------
void ofApp::keyReleased(int key){

}

//--------------------------------------------------------------
void ofApp::mouseMoved(int x, int y ){

}

//--------------------------------------------------------------
void ofApp::mouseDragged(int x, int y, int button){

}

//--------------------------------------------------------------
void ofApp::mousePressed(int x, int y, int button){
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){
	if(button == OF_MOUSE_BUTTON_1 && state == GameState::Game){
		int clickIndex = checkClick(mouseX, mouseY);
		if(clickIndex != activeModalIndex && clickIndex >= 0){
			activeModalIndex = clickIndex;
			RentableCard* card = dynamic_cast<RentableCard*>(game.getBoard().cards[activeModalIndex].get());
			if(card != nullptr) {
				modal.update(card);
				modalDim = modal.getDimensions();
			}
			else{
				modal.disable();
				activeModalIndex = -1;
			}
		} else {
			modal.disable();
			activeModalIndex = -1;
		}
		std::cout << "CLICK: " << activeModalIndex << "\n";
	}
	if(button == OF_MOUSE_BUTTON_1 && startButton.isClicked()) state = GameState::Game;
	// if(button == OF_MOUSE_BUTTON_1 && button1.isClicked()) centerColor.set(0,0,0);
}

//--------------------------------------------------------------
void ofApp::mouseScrolled(int x, int y, float scrollX, float scrollY){

}

//--------------------------------------------------------------
void ofApp::mouseEntered(int x, int y){

}

//--------------------------------------------------------------
void ofApp::mouseExited(int x, int y){

}

//--------------------------------------------------------------
void ofApp::windowResized(int w, int h){
}

//--------------------------------------------------------------
void ofApp::gotMessage(ofMessage msg){

}

//--------------------------------------------------------------
void ofApp::dragEvent(ofDragInfo dragInfo){ 

}

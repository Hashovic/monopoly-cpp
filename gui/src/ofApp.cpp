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


CardInfo::CardInfo(ofVec2f loc, float orientation, CardType type):
	CardInfo(loc, orientation, type, 255)
{}
CardInfo::CardInfo(ofVec2f loc, float orientation, CardType type, ofColor color):
	loc(loc), orientation(orientation), type(type), color(color)
{}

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
	startButton(pixBlockSize, start.x, start.y, 8, 3, "START"),
	button1(pixBlockSize, start.x, numSubSections+start.y+1, 8, 3, "Hello World!"),
	button2(pixBlockSize, start.x + 9, numSubSections+start.y+1, 8, 3, "Hello World2!"),
	button3(pixBlockSize, start.x + 18, numSubSections+start.y+1, 8, 3, "Hello World3!"),
	button4(pixBlockSize, start.x + 27, numSubSections+start.y+1, 8, 3, "Hello World4!"),
	button5(pixBlockSize, start.x + 36, numSubSections+start.y+1, 8, 3, "Hello World5!")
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
		// button2.draw();
		// button3.draw();
		// button4.draw();
		// button5.draw();
		// modal.draw();
	}
	else if(state == GameState::End){
	}
}

int ofApp::checkClick(int mouseX, int mouseY){
	for(int i = 0; i < cardLocations.size(); i++){
		float t = cardLocations[i].orientation * PI / 180;
		ofVec2f otherCorner{
			(float)(4*cos(t)- 5*sin(t)) + cardLocations[i].loc.x,
			(float)(5*cos(t) + 4*sin(t)) + cardLocations[i].loc.y
		};
		ofRectangle area{cardLocations[i].loc*pixBlockSize, otherCorner*pixBlockSize};
		if (area.inside(mouseX, mouseY)) return i;
	}
	return -1;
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
	ofDrawRectangle((start.x+5)*pixBlockSize, (start.y+5)*pixBlockSize, pixBlockSize * (numSubSections-1), pixBlockSize * (numSubSections-1));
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
	std::cout << "CLICK: " <<  checkClick(mouseX, mouseY) << "\n";
}

//--------------------------------------------------------------
void ofApp::mouseReleased(int x, int y, int button){
	if(button == OF_MOUSE_BUTTON_1 && startButton.isClicked()) state = GameState::Game;
	if(button == OF_MOUSE_BUTTON_1 && button1.isClicked()) centerColor.set(0,0,0);
	if(button == OF_MOUSE_BUTTON_1 && button2.isClicked()) centerColor.set(0,0,255);
	if(button == OF_MOUSE_BUTTON_1 && button3.isClicked()) centerColor.set(0,255,0);
	if(button == OF_MOUSE_BUTTON_1 && button4.isClicked()) centerColor.set(0,255,255);
	if(button == OF_MOUSE_BUTTON_1 && button5.isClicked()) centerColor.set(255,0,0);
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

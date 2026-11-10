#include "ofApp.h"
#include "Button.h"
#include "ofAppRunner.h"
#include "ofEvents.h"
#include "ofGraphics.h"


//--------------------------------------------------------------

ofApp::ofApp():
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
		drawPlayer(3, 3, 0.3, {255, 100, 100});
		drawPlayer(3, 5, 0.3, {255, 200, 100});
		drawPlayer(6, 3, 0.3, {200, 100, 200});
		drawPlayer(6, 5, 0.3, {100, 100, 255});
		ofSetLineWidth(2);
		button1.draw();
		button2.draw();
		button3.draw();
		button4.draw();
		button5.draw();
	}
	else if(state == GameState::End){
	}
}

void ofApp::drawPlayer(float x, float y, float scale, ofColor color){
	ofNoFill();
	ofSetColor(color);
	ofPushMatrix();
	ofTranslate(x*pixBlockSize, y*pixBlockSize);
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

	// ofBeginShape();
	// ofVertex(0, 155);
	// ofBezierVertex(0, 35, 100, 35, 100, 155);
	// ofVertex(0, 155);
	// ofEndShape();
	// ofDrawCircle(50, 30, 30);
	// ofPopMatrix();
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
	ofSetColor(color);
	ofDrawRectangle(0, 0, pixBlockSize * gridWidth, pixBlockSize * gridHeight);
	ofNoFill();
	ofSetColor(0);
	ofDrawRectangle(0, 0, pixBlockSize * gridWidth, pixBlockSize * gridHeight);
	ofFill();
	ofSetColor(color-20);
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
	ofDrawRectangle((start.x+5)*pixBlockSize, (start.y+5)*pixBlockSize, pixBlockSize * 27, pixBlockSize * 27);
}

void ofApp::drawBoard(){
	int inc = 255/10;
	int width = 4;
	int height = 5;
	ofColor color(0, 0, 128);
	ofColor add(inc, inc, inc);
	ofPushMatrix();
	ofTranslate(pixBlockSize*start.x, pixBlockSize*start.y);
	ofRotateDeg(-90);
	ofTranslate(-pixBlockSize*height,0);
	for(int i = 0; i < 4; i++){
		ofTranslate(pixBlockSize*height, 0);
		ofRotateDeg(90);
		drawPlainCard(height, height, color);
		ofTranslate(pixBlockSize*height, 0);
		for(int j = 0; j < 9; j++){
			color += add;
			if (j==4) drawPlainCard(width, height, color);
			else drawCard(width, height, color);
			ofTranslate(pixBlockSize*width, 0);
		}
		color = ofColor(0, 0, 128);
	}
	ofPopMatrix();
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

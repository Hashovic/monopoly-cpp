#include "Dice.h"

Dice::Dice(float pixBlockSize, int size, float dotRad):
	pixBlockSize(pixBlockSize),
	size(size),
	dotRad(dotRad)
{}

void Dice::draw(ofVec2f pos, int dice1, int dice2){
	ofSetLineWidth(2.0);
	ofPushMatrix();
	ofTranslate(pos.x * pixBlockSize ,pos.y * pixBlockSize);
	ofFill();
	ofSetColor(255);
	ofDrawRectangle(0, 0, size*pixBlockSize, size*pixBlockSize);
	ofDrawRectangle((size+1)*pixBlockSize, 0, size*pixBlockSize, size*pixBlockSize);
	ofNoFill();
	ofSetColor(0);
	ofDrawRectangle(0, 0, size*pixBlockSize, size*pixBlockSize);
	ofDrawRectangle((size+1)*pixBlockSize, 0, size*pixBlockSize, size*pixBlockSize);
	ofFill();
	ofSetColor(0);
	// center
	if(dice1 == 1 || dice1 == 3 || dice1 == 5) ofDrawCircle(2.5*pixBlockSize, 2.5*pixBlockSize, dotRad*pixBlockSize);
	// top left
	if(dice1 == 4 || dice1 == 5 || dice1 == 6) ofDrawCircle(1*pixBlockSize, 1*pixBlockSize, dotRad*pixBlockSize);
	// top right
	if(dice1 != 1) ofDrawCircle(4*pixBlockSize, 1*pixBlockSize, dotRad*pixBlockSize); 
	// bottom left
	if(dice1 != 1) ofDrawCircle(1*pixBlockSize, 4*pixBlockSize, dotRad*pixBlockSize); 
	// bottom right
	if(dice1 == 4 || dice1 == 5 || dice1 == 6) ofDrawCircle(4*pixBlockSize, 4*pixBlockSize, dotRad*pixBlockSize); 
	if(dice1 == 6){
		ofDrawCircle(1*pixBlockSize, 2.5*pixBlockSize, dotRad*pixBlockSize);
		ofDrawCircle(4*pixBlockSize, 2.5*pixBlockSize, dotRad*pixBlockSize);
	}
	if(dice2 == 1 || dice2 == 3 || dice2 == 5) ofDrawCircle((size+1)*pixBlockSize + 2.5*pixBlockSize, 2.5*pixBlockSize, dotRad*pixBlockSize);
	// top left
	if(dice2 == 4 || dice2 == 5 || dice2 == 6) ofDrawCircle((size+1)*pixBlockSize + 1*pixBlockSize, 1*pixBlockSize, dotRad*pixBlockSize);
	// top right
	if(dice2 != 1) ofDrawCircle((size+1)*pixBlockSize + 4*pixBlockSize, 1*pixBlockSize, dotRad*pixBlockSize); 
	// bottom left
	if(dice2 != 1) ofDrawCircle((size+1)*pixBlockSize + 1*pixBlockSize, 4*pixBlockSize, dotRad*pixBlockSize); 
	// bottom right
	if(dice2 == 4 || dice2 == 5 || dice2 == 6) ofDrawCircle((size+1)*pixBlockSize + 4*pixBlockSize, 4*pixBlockSize, dotRad*pixBlockSize); 
	if(dice2 == 6){
		ofDrawCircle((size+1)*pixBlockSize + 1*pixBlockSize, 2.5*pixBlockSize, dotRad*pixBlockSize);
		ofDrawCircle((size+1)*pixBlockSize + 4*pixBlockSize, 2.5*pixBlockSize, dotRad*pixBlockSize);
	}
	ofPopMatrix();
}

#include "Button.h"
#include "ofGraphicsConstants.h"

Button::Button(
	float gridSize,
	float x,
	float y,
	float w,
	float h,
	std::string text,
	ofColor color,
	ofColor outline
):
	box({gridSize*x, gridSize*y, gridSize*w, gridSize*h}),
	buttonText(text),
	color(color),
	outline(outline)
{
	font.load("JetBrainsMonoNerdFontMono-Regular.ttf", 0.7*gridSize);
	boundingBox = font.getStringBoundingBox(buttonText, 0, 0);
}

void Button::draw(){
	ofFill();

	if(isHovered()) ofSetColor(color - 30);
	else ofSetColor(color);
	ofDrawRectRounded(box, 10);

	ofNoFill();
	ofSetColor(outline);
	font.drawString(buttonText, box.x + box.width/2 - boundingBox.width/2, box.y + box.height/2 + boundingBox.height/2);
	ofDrawRectRounded(box, 10);
}

bool Button::isHovered(){
	return box.inside(ofGetMouseX(), ofGetMouseY());
}

bool Button::isClicked(){
	if(isHovered()) return true;
	return false;
}

// y = box.y + box.h/2 + bnd.h/2
// x = box.x + box.w/2 - bnd.w/2

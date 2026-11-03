#pragma once

#include "ofMain.h"

class Button {
public:
	Button(
		float gridSize,
		float x,
		float y,
		float w,
		float h,
		std::string text,
		ofColor color={255},
		ofColor outline={0}
	);
	void draw();
	bool isClicked();
	bool isHovered();
private:
	ofRectangle box;
	ofRectangle boundingBox;
	std::string buttonText;
	ofTrueTypeFont font;

	// coloring
	ofColor color;
	ofColor outline;
};


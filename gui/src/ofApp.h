#pragma once

#include "ofMain.h"
#include "Button.h"

enum class GameState {
	Start,
	Game,
	End
};

class ofApp : public ofBaseApp{
public:
	ofApp();

	void setup() override;
	void update() override;
	void draw() override;
	void exit() override;

	void keyPressed(int key) override;
	void keyReleased(int key) override;
	void mouseMoved(int x, int y ) override;
	void mouseDragged(int x, int y, int button) override;
	void mousePressed(int x, int y, int button) override;
	void mouseReleased(int x, int y, int button) override;
	void mouseScrolled(int x, int y, float scrollX, float scrollY) override;
	void mouseEntered(int x, int y) override;
	void mouseExited(int x, int y) override;
	void windowResized(int w, int h) override;
	void dragEvent(ofDragInfo dragInfo) override;
	void gotMessage(ofMessage msg) override;


	// ======== Board ========
	void drawGrid();
	void drawCard(int gW, int gH, ofColor color);
	void drawPlainCard(int gW, int gH, ofColor color);
	void drawBoard();
	void drawCenter();

	// ======== Players ========
	void drawPlayer(float x, float y, float scale, ofColor color = {0, 0, 0});

private:
	ofVec2f start = {3,3};
	int numSubSections = 37;
	float pixGridSize = 750.0f;
	float pixBlockSize = pixGridSize/numSubSections;
	ofTrueTypeFont font;
	GameState state;

	ofColor centerColor;

	// ======== BUTTONS ======== 
	Button startButton;
	Button button1;
	Button button2;
	Button button3;
	Button button4;
	Button button5;

};

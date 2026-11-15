#pragma once

#include "CardModal.h"
#include "ofMain.h"
#include "Constants.h"
#include "Button.h"
#include "GuiSession.h"
#include <memory>
#include "Board.h"
#include "ofxSvg.h"
#include "Dice.h"

enum class GameState {
	Start,
	Game,
	End
};

enum class CardType {
	Corner, Prop, Community, Rail, Util, Tax
};

struct CardInfo {
	CardInfo(ofVec2f loc, float orientation, CardType type);
	CardInfo(ofVec2f loc, float orientation, CardType type, ofColor color);
	ofVec2f loc;
	float orientation;
	CardType type;
	ofColor color;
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
	std::vector<CardInfo> fillLocations(const std::array<std::unique_ptr<Card>, NUM_CARDS>& cards);

	// ======== Players ========
	void drawPlayer(ofVec2f loc, float scale, ofColor color = {0, 0, 0});

	// ======== Cards ========
	int checkClick(int mousex, int mousey);

	// ======== Getters ========
	ofColor getSetColor(int colorSetId);


private:
	ofVec2f start {3,3};
	ofVec2f cardDimensions = {4, 5};
	int numSubSections = 37;
	float pixGridSize = 750.0f;
	float pixBlockSize = pixGridSize/numSubSections;
	ofTrueTypeFont font;
	GameState state;
	Dice dice;

	ofColor centerColor;

	// ======== Engine Connector ========
	Game game;
	GuiSession session;

	// ======== Card Info ========
	std::vector<CardInfo> cardLocations;
	std::vector<ofColor> setColors;
	CardModal modal;

	// ======== BUTTONS ======== 
	Button startButton;
	Button button1;
	Button button2;
	Button button3;
	Button button4;
	Button button5;
	
	int dice1 = 1;
	int dice2 = 6;
	float runTotal = 0;

};

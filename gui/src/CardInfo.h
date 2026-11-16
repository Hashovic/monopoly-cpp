#include "ofMain.h"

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


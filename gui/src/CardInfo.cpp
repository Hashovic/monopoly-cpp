#include "CardInfo.h"

CardInfo::CardInfo(ofVec2f loc, float orientation, CardType type):
	CardInfo(loc, orientation, type, 255)
{}
CardInfo::CardInfo(ofVec2f loc, float orientation, CardType type, ofColor color):
	loc(loc), orientation(orientation), type(type), color(color)
{}


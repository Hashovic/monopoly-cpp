#include "ofMain.h"

class Dice {
public:
	Dice(float pixBlockSize, int size, float dotRad);
	void draw(ofVec2f pos, int dice1, int dice2);
private:
	float pixBlockSize;
	int size;
	float dotRad;
};

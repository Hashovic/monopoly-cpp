#include "GuiSession.h"

GuiSession::GuiSession(Game& game): game(game) {}

void GuiSession::tick(){
	if(waiting) return;
}

#pragma once
#include <string>

class Player;
class Game;

class CommunityItem {
public:
	CommunityItem(std::string title, std::string desc);

	std::string getTitle();
	std::string getDesc();

	virtual void resolve(Player* player, Game* game) = 0;

	virtual ~CommunityItem() = default;

private:
	std::string title;
	std::string desc;
};


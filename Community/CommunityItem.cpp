#include "CommunityItem.h"

CommunityItem::CommunityItem(std::string title):
	title(title){}

std::string CommunityItem::getTitle(){
	return title;
}

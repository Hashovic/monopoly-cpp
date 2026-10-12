#include "CommunityItem.h"

CommunityItem::CommunityItem(std::string title, std::string desc):
	title(title), desc(desc){}

std::string CommunityItem::getTitle(){
	return title;
}

std::string CommunityItem::getDesc(){
	return desc;
}

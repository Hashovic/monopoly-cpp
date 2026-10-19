#include "CommunityItem.h"

CommunityItem::CommunityItem(std::string desc): desc(desc)
{}

std::string CommunityItem::getDesc(){
	return desc;
}

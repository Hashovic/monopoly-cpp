cmake_minimum_required(VERSION 3.20)

project(Monopoly)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(engine
	main.cpp
	# Player.cpp
	# Game.cpp
	# Board.cpp
	# Cards/Card.cpp
	# Cards/Community.cpp
	# Cards/FreeSpace.cpp
	# Cards/GoJail.cpp
	# Cards/Property.cpp
	# Cards/Railroad.cpp
	# Cards/RentableCard.cpp
	# Cards/Taxes.cpp
	# Cards/Utility.cpp
	# Community/CommunityCollect.cpp
	# Community/CommunityFromEach.cpp
	# Community/CommunityGetOut.cpp
	# Community/CommunityGoJail.cpp
	# Community/CommunityItem.cpp
	# Community/CommunityMoveBack.cpp
	# Community/CommunityMoveTo.cpp
	# Community/CommunityMoveToRail.cpp
	# Community/CommunityMoveToUtil.cpp
	# Community/CommunityPay.cpp
	# Community/CommunityPerHouseHotel.cpp
	# Community/CommunityToEach.cpp
)

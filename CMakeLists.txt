cmake_minimum_required(VERSION 3.20)

project(Monopoly_CLI)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(CMAKE_POSITION_INDEPENDENT_CODE ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(monopoly_engine STATIC
	engine/Player.cpp
	engine/Game.cpp
	engine/Board.cpp
	engine/ActionResult.cpp
	engine/Cards/Card.cpp
	engine/Cards/Other/Community.cpp
	engine/Cards/Other/FreeSpace.cpp
	engine/Cards/Other/GoJail.cpp
	engine/Cards/Other/Taxes.cpp
	engine/Cards/Rentable/RentableCard.cpp
	engine/Cards/Rentable/Property.cpp
	engine/Cards/Rentable/Railroad.cpp
	engine/Cards/Rentable/Utility.cpp
	engine/Community/CommunityCollect.cpp
	engine/Community/CommunityFromEach.cpp
	engine/Community/CommunityGetOut.cpp
	engine/Community/CommunityGoJail.cpp
	engine/Community/CommunityItem.cpp
	engine/Community/CommunityMoveBack.cpp
	engine/Community/CommunityMoveTo.cpp
	engine/Community/CommunityMoveToRail.cpp
	engine/Community/CommunityMoveToUtil.cpp
	engine/Community/CommunityPay.cpp
	engine/Community/CommunityPerHouseHotel.cpp
	engine/Community/CommunityToEach.cpp
)

# Make engine headers available to anything using the library
target_include_directories(monopoly_engine
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/engine
)

add_library(monopoly_controllers STATIC
	controllers/PlayerController.cpp
	controllers/HumanCLIController.cpp
	controllers/Heuristic.cpp
)

# Controllers depend on the engine and expose their own headers
target_include_directories(monopoly_controllers
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/controllers
)

target_link_libraries(monopoly_controllers
    PUBLIC monopoly_engine
)

add_executable(monopoly_cli
	cli/main.cpp
	cli/CLI.cpp
)

target_include_directories(monopoly_cli
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/cli
)

target_link_libraries(monopoly_cli
    PRIVATE monopoly_engine monopoly_controllers
)

# Headless runner: runner/GameRunner.cpp and runner/Match.cpp are currently
# empty placeholders and there is no runner/main.cpp yet. Add a target like
# this once a main exists (linking monopoly_engine + monopoly_controllers):
#
# add_executable(monopoly_runner
#     runner/main.cpp
#     runner/GameRunner.cpp
#     runner/Match.cpp
# )
# target_include_directories(monopoly_runner PRIVATE
#     ${CMAKE_CURRENT_SOURCE_DIR}/runner
# )
# target_link_libraries(monopoly_runner PRIVATE monopoly_engine monopoly_controllers)

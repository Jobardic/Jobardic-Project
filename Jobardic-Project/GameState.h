#pragma once

#include <string>
#include "GameStates.h"
#include <iostream>
#include "Time.h"

class GameState {

public:
	static GameStates gameStateTest(std::string userInput);
	static GameStates testWin(int day);

};
#include "GameStates.h"
#include "GameState.h"
#include <string>
#include <iostream>
#include "InputHandler.h"
#include <thread>
#include <chrono>

#include <windows.h>

GameStates GameState::gameStateTest(std::string userInput) {

	GameStates gameState = GameStates::Null;
	do {


		if (userInput == "restart") {

			system("cls");
			//warning();
			std::cout << "\033[41m  \033[40m \033[41m   \033[40m \033[41m   \033[40m \033[41m   \033[40m   \033[41m \033[40m \033[41m  \033[40m \033[41m \033[40m   \033[41m  \033[40m \033[41m  \033[40m \033[41m  \033[40m   \033[41m   \033[40m \033[41m  \n";
			//                     w                           w             a     a            r      r              n                        n           i     i             n                        n            g     g               !     !                                    
			std::cout << "\033[41m  \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m \033[40m  \033[41m \033[40m \033[41m  \033[40m \033[41m   \033[40m  \033[41m \033[40m \033[41m \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m  \n";
			//                     w                           w            a                       a            r                       r           n                        n            i     i             n                        n           g                         g            !     !  
			std::cout << "\033[41m  \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m  \033[40m  \033[41m  \033[40m \033[41m \033[40m  \033[41m  \033[40m \033[41m   \033[40m \033[41m \033[40m  \033[41m \033[40m \033[41m      \033[40m \033[41m  \n";
			//                     w                           w            a                       a            r     r             n                       n             i     i             n                       n            g              g       !     !  
			std::cout << "\033[41m  \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m \033[40m     \033[41m \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m  \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m  \033[40m  \033[41m     \n";
			//                     w                                           w            a     a              r                       r           n                        n            i     i             n                        n           g                        g             !     !  
			std::cout << "\033[41m   \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m   \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m \033[40m   \033[41m  \033[40m \033[41m  \033[40m \033[41m  \033[40m    \033[41m  \033[40m \033[41m  \n\033[40m \033[0m \n";
			//                       w                        w           a                         a          r                       r           n                        n            i     i              n                        n            g     g               !     !  
			std::cout << "\033[1m\033[4mYou are about to restart.\nAre you sure you want to proceed?\n\nyes\nno\n\n\033[0m";

			std::string input = InputHandler::getUserInput();

			if (input == "yes") {
				gameState = GameStates::Restart;
				OutputDebugStringA("boink");
			}
			else if (input == "no") {
				gameState = GameStates::Running;
				OutputDebugStringA("boink");
			}
			else {
				std::cout << "Please choose a valid option.\n";
				std::this_thread::sleep_for(std::chrono::seconds(3));
			}

		}

		else if (userInput == "quit") {

			system("cls");
			//warning();
			std::cout << "\033[41m  \033[40m \033[41m   \033[40m \033[41m   \033[40m \033[41m   \033[40m   \033[41m \033[40m \033[41m  \033[40m \033[41m \033[40m   \033[41m  \033[40m \033[41m  \033[40m \033[41m  \033[40m   \033[41m   \033[40m \033[41m  \n";
			//                     w                           w             a     a            r      r              n                        n           i     i             n                        n            g     g               !     !                                    
			std::cout << "\033[41m  \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m \033[40m  \033[41m \033[40m \033[41m  \033[40m \033[41m   \033[40m  \033[41m \033[40m \033[41m \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m  \n";
			//                     w                           w            a                       a            r                       r           n                        n            i     i             n                        n           g                         g            !     !  
			std::cout << "\033[41m  \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m  \033[40m  \033[41m  \033[40m \033[41m \033[40m  \033[41m  \033[40m \033[41m   \033[40m \033[41m \033[40m  \033[41m \033[40m \033[41m      \033[40m \033[41m  \n";
			//                     w                           w            a                       a            r     r             n                       n             i     i             n                       n            g              g       !     !  
			std::cout << "\033[41m  \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m \033[40m     \033[41m \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m  \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m  \033[40m  \033[41m     \n";
			//                     w                                           w            a     a              r                       r           n                        n            i     i             n                        n           g                        g             !     !  
			std::cout << "\033[41m   \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m   \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m \033[40m   \033[41m  \033[40m \033[41m  \033[40m \033[41m  \033[40m    \033[41m  \033[40m \033[41m  \n\033[40m \033[0m \n";
			//                       w                        w           a                         a          r                       r           n                        n            i     i              n                        n            g     g               !     !  
			std::cout << "\033[1m\033[4mYou are about to quit.\nAre you sure you want to proceed?\n\nyes\nno\n\n\033[0m";

			std::string input = InputHandler::getUserInput();

			if (input == "yes") {
				gameState = GameStates::Quit;
				OutputDebugStringA("boink");
			}
			else if (input == "no") {
				gameState = GameStates::Running;
				OutputDebugStringA("boink");
			}
			else {
				std::cout << "Please choose a valid option.\n";
				std::this_thread::sleep_for(std::chrono::seconds(3));
			}

		}

	} while (gameState == GameStates::Null);

	return gameState;
}

GameStates GameState::testWin(int day) {

	GameStates gameState = GameStates::Null;
	do {
		if (day == 30) {
			system("cls");
			std::cout << "\033[1m\033[4mCongratulations!\033[0m\n\nYou have made it to the end of the demo but, the threat of the moon still looms overhead. \nIs survival even possible?\n\n";
			std::cout << "Restart or Quit?\n\n";

			std::string input = InputHandler::getUserInput();

			if (input == "restart") {
				gameState = GameState::gameStateTest(input);
				if (gameState == GameStates::Running) {
					gameState = GameStates::Null;
				}
				OutputDebugStringA("bonk");
			}
			else if (input == "quit") {
				gameState = GameState::gameStateTest(input);
				if (gameState == GameStates::Running) {
					gameState = GameStates::Null;
				}
				OutputDebugStringA("bonk");
			}
			else {
				std::cout << "Please choose a valid option.\n";
				std::this_thread::sleep_for(std::chrono::seconds(3));
			}
		}
	} while (gameState == GameStates::Null);

	return gameState;

}




void warning() {
	std::cout << "\033[41m  \033[40m \033[41m   \033[40m \033[41m   \033[40m \033[41m   \033[40m   \033[41m \033[40m \033[41m  \033[40m \033[41m \033[40m   \033[41m  \033[40m \033[41m  \033[40m \033[41m  \033[40m   \033[41m   \033[40m \033[41m  \n";
	//                     w                           w             a     a            r      r              n                        n           i     i             n                        n            g     g               !     !                                    
	std::cout << "\033[41m  \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m \033[40m  \033[41m \033[40m \033[41m  \033[40m \033[41m   \033[40m  \033[41m \033[40m \033[41m \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m  \n";
	//                     w                           w            a                       a            r                       r           n                        n            i     i             n                        n           g                         g            !     !  
	std::cout << "\033[41m  \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m  \033[40m  \033[41m  \033[40m \033[41m \033[40m  \033[41m  \033[40m \033[41m   \033[40m \033[41m \033[40m  \033[41m \033[40m \033[41m      \033[40m \033[41m  \n";
	//                     w                           w            a                       a            r     r             n                       n             i     i             n                       n            g              g       !     !  
	std::cout << "\033[41m  \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m \033[40m     \033[41m \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m  \033[40m \033[41m   \033[40m \033[41m  \033[40m \033[41m \033[40m \033[41m  \033[40m  \033[41m     \n";
	//                     w                                           w            a     a              r                       r           n                        n            i     i             n                        n           g                        g             !     !  
	std::cout << "\033[41m   \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m   \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m \033[40m \033[41m  \033[40m \033[41m \033[40m   \033[41m  \033[40m \033[41m  \033[40m \033[41m  \033[40m    \033[41m  \033[40m \033[41m  \n\033[40m \033[0m \n";
	//                       w                        w           a                         a          r                       r           n                        n            i     i              n                        n            g     g               !     !  
}
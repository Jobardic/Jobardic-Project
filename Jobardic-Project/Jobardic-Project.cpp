// Jobardic-Project.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <vector>
#include <ctime>
#include <random>
#include "Location.h"
#include "Character.h"
#include "InputPrompts.h"
#include "InputChoice.h"
#include "StoryEvent.h"
#include "Commands.h"
#include "UI.h"
#include "World.h"
#include "Time.h"
#include "GameStates.h"
#include <cstdlib>
#include "GameState.h"

void PrintDeathScreen(std::string reason);


int main()
{
    srand(time(0));
	bool restartGame = true;
    GameStates gameState = GameStates::Running;

    while (restartGame){
        restartGame = false;
        World* world = new World();
        Character player(World::INITIAL_LOCATION);

        InputChoice progress("Type \"Continue\" to Continue");
        std::vector<InputChoice*> choices = { &progress };
        InputPrompts opening(choices);
        std::string openingDesc = "You wake in your bedroom ready to start the day.\nYou turn on your radio to listen to the news while you get dressed.\n\n\"\033[3mBreaking News : There has been an explosion on the moon. It is as of yet unknown how this event came to be but\nscientists warn that the resulting loss in velocity will cause the moon to descend to earth. Astrophysicists and\nastronauts across the world are working hard to prevent what could be a modern day Chicxulub. Now for the weather...\033[0m\"\n\nYou turn off the radio and stand in disbelief. After the shock has washed over you you decide to get moving.\nIf the moon is really falling you should probably prepare.\n\n";
        Location* start = world->World::findLocation(World::LOCATION_ENUMS::HOME_BACKDOOR);

        StoryEvent* openingSequence = new StoryEvent(openingDesc, start, &opening);

        //===================================================================================================





        //Opening Secuence with basic game loop
        //===================================================================================================
        bool quit = false;
        do {
            system("cls");
            UI::displayOutput(openingSequence);
            //std::string userInput;
            //std::cin >> userInput;
            if (InputHandler::getAndCompareUserInput("continue")) {
                quit = true;
            }
            else {
                //std::cout << "Unrecognized Command. Please try again." << "\n";
            }
        } while (quit == false);

        //===================================================================================================
        bool wellDry = false;
        bool bucketFilled = false;
        GameStates gameState = GameStates::Running;
    
        do 
        {

            //std::string playerInput;
            //bool validInput = false;

            

            system("cls");
            std::cout << std::endl;
            std::cout << Time::timeDisplay() << std::endl;
            std::cout << "Energy: " << player.getEnergyCeiling() << " / " << player.getMaxEnergy() << std::endl;   //substitute for energy bar
            std::cout << "Water: " << player.getWaterCeiling() << " / " << player.getMaxWater() << std::endl;      // substitute for water bar
            std::cout << "Food: " << player.getFoodCeiling() << " / " << player.getMaxFood() << std::endl;         // substitute for food bar
            std::cout << "\n-------------------------------------\n\n";

        if (rand() % 400 == 0) { //refreshes about every 8 days
            world->randomizeLoot(world->foodLoot);
            world->randomizeLoot(world->drinkLoot);
        }
		                                                                
            if (player.getCurrentLocation() == World::HOME_KITCHEN) {
                for (Object* item : world->findLocation(player.getCurrentLocation())->getLocationObjects()) {
                    if (item->getName() == "Burger") {
                        std::cout << "There is a burger waiting in the oven!"
                            << std::endl << std::endl;
                        break;
                    }
                }
            }

            // NEW: Water well description
            if (world->findLocation(player.getCurrentLocation()) == world->findLocation(World::WATER_WELL)) {

                if (wellDry) {
                    std::cout << "The well has dried up. "
                        << "There is no water left.\n\n";
                }
                else {
                    bool hasBucket = false;

                    for (Object* item : player.getInventory()) {
                        if (item->getName() == "Bucket") {
                            hasBucket = true;
                            break;
                        }
                    }

                    if (hasBucket) {
                        std::cout << "You can fill your bucket "
                            << "with water here!\n\n";
                    }
                    else {
                        std::cout << "You see a well full of water. "
                            << "Bring a bucket to collect some!\n\n";
                    }
                }
            }

            std::cout << world->findLocation(player.getCurrentLocation())->getDescription() << std::endl << std::endl;
            std::cout << "What would you like to do now?" << std::endl;
            std::cout << "==== Look" << std::endl;
            std::cout << "==== Move" << std::endl;
            std::cout << "==== Inventory" << std::endl;
            std::cout << "==== Wait" << std::endl;  // new player action: waiting
            std::cout << "==== Drop" << std::endl;  // new player action: dropping item
            std::cout << "==== Restart" << std::endl; 
            std::cout << "==== Quit" << std::endl;  
		    if (world->findLocation(player.getCurrentLocation())->canPlayerSleepHere()) {
                std::cout << "==== Sleep" << std::endl;
		    }
            if (world->findLocation(player.getCurrentLocation()) == world->findLocation(World::WATER_WELL)) {
                std::cout << "==== Fill Bucket" << std::endl;
            }
            std::cout << std::endl;

            std::string playerAction = InputHandler::getUserInput();

            if (playerAction == "look"){
                std::cout << std::endl << "You look around and find..." << std::endl;
                if (world->findLocation(player.getCurrentLocation())->getLocationObjects().size() == 0) { //checks to see if the location has objects
                    std::cout << "...Nothing!" << std::endl;
                    InputHandler::waitForUser();
                } else {
                    for (Object* ob : world->findLocation(player.getCurrentLocation())->getLocationObjects()) { // loops through all the objects in the location to print
                        std::cout << ob->getName() << ": " << ob->getDescription() << std::endl;
                    }
                    std::cout << std::endl;
                    std::cout << "What would you like to take?" << std::endl;

                    bool loop = true;
                    while(loop){
                        std::string objectInput = InputHandler::getUserInput();
                        if (objectInput == "") {
                            loop = false;
                        }
                        else if (world->findLocation(player.getCurrentLocation())->hasObject(objectInput)) {
                            auto object = world->findLocation(player.getCurrentLocation())->findLocationObject(objectInput);
                            player.pickUpObject(object);
                            world->findLocation(player.getCurrentLocation())->removeLocationObject(object->getName());
                            loop = false;

                        }
                        else {
                            std::cout << "This object doesn't exist here! Try again" << std::endl;
                        }
                    }    
                }
			    player.lookTime(world->findLocation(player.getCurrentLocation())->getIndoors()); // passes time for looking action
            }

            else if (playerAction == "fill bucket") {

                if (world->findLocation(player.getCurrentLocation()) != world->findLocation(World::WATER_WELL)) {
                    std::cout << "There is no well here.\n";
                }
                else if (wellDry) {
                    std::cout << "The well has dried up!\n";
                }
                else {
                    bool hasBucket = false;

                    for (Object* item : player.getInventory()) {
                        if (item->getName() == "Bucket") {
                            hasBucket = true;
                            break;
                        }
                    }

                    if (!hasBucket) {
                        std::cout << "You need to bring a bucket "
                            << "to collect water.\n";
                    }
                    else if (bucketFilled) {
                        std::cout << "Your bucket is already full!\n";
                    }
                    else {
                        bucketFilled = true;
                        wellDry = true;

                        std::cout << "You filled your bucket "
                            << "with fresh water!\n";

                        std::cout << "The well has now dried up!\n";
                    }
                }

                InputHandler::waitForUser();
            }



            else if (playerAction == "inventory") {

                std::cout << "\nYour Inventory:\n";

                std::vector<Object*> items = player.getInventory();

                if (items.empty()) {
                    std::cout << "Your inventory is empty.\n";
                    InputHandler::waitForUser();
                }
                else {
                    for (Object* item : items) {
                        std::cout << "==== " << item->getName() << "\n";
                    }

                std::cout << "\nType 'Drink [Drink]' to drink from your bucket.";
                std::cout << "\nType 'Eat [Food]' to eat food."; 
                std::cout << "\nPress Enter to return.\n";

                    std::string playerInventoryAction = InputHandler::getUserInput();

                if (playerInventoryAction.substr(0,4) == "eat ") { // if the player starts the input with "eat"
                    bool foodFound = false;
                    std::string foodRequest = playerInventoryAction.substr(4, playerInventoryAction.length() - 4); // take the name of the food they requested
                    for (int i = 0; i < static_cast<int>(items.size()); i++) {
                        if (InputHandler::normalizeInput(items[i]->getName()) == foodRequest && items[i]->getFoodValue() > 1) { //search through their inventory if the item name matches the request name AND if the request is a food (foodValue > 0)
                            std::cout << "\nYou ate the " << items[i]->getName() << "!\n";
                            player.changeFood(items[i]->getFoodValue()); //update their hunger bar
                            player.removeInventoryObject(i); //remove the food
                            player.eatTime();   // passes time for eating action
                            foodFound = true;
                            break; //return to main screen
                        }
                    }

                    if (!foodFound) {
                        std::cout << "You don't have the right food.\n"; //let them try again
                    }

                        InputHandler::waitForUser();
                    }

                else if (playerInventoryAction.substr(0, 6) == "drink ") {
                    if (playerInventoryAction == "drink water" || playerInventoryAction == "drink water bucket") {
                        bool hasBucket = false;
                        for (Object* item : player.getInventory()) {
                            if (item->getName() == "Bucket") {
                                hasBucket = true;
                                break;
                            }
                        }

                        if (!hasBucket) {
                            std::cout << "\nYou do not have a bucket!\n";
                        }
                        else if (!bucketFilled) {
                            std::cout << "\nYour bucket is empty!\n";
                        }
                        else {
                            player.changeWater(40);
                            bucketFilled = false;
                            player.drinkTime();   // passes time for drinking action

                            std::cout << "\nYou drank the water!\n";
                            std::cout << "Your thirst has been restored!\n";
                        }
                    } else {
                        bool drinkFound = false;
                        std::string drinkRequest = playerInventoryAction.substr(6, playerInventoryAction.length() - 6); // take the name of the drink they requested
                        for (int i = 0; i < static_cast<int>(items.size()); i++) {
                            if (InputHandler::normalizeInput(items[i]->getName()) == drinkRequest && items[i]->getFoodValue() == 1) { //search through their inventory if the item name matches the request name AND if the request is a drink (foodValue == 1)
                                std::cout << "\nYou drank the " << items[i]->getName() << "!\n";
                                player.changeWater(30); //update their water bar
                                player.removeInventoryObject(i); //remove the drink
                                player.drinkTime();   // passes time for drinking action
                                drinkFound = true;
                                break; //return to main screen
                            }
                        }

                        if (!drinkFound) {
                            std::cout << "You don't have the right food.\n"; //let them try again
                        }
                    }
                    InputHandler::waitForUser();
                }
            }
        }

            else if (playerAction == "wait") {
                std::cout << player.Wait();
                InputHandler::waitForUser();
            }

            else if (playerAction == "drop") {

                std::cout << "\nYour Inventory:\n";

                std::vector<Object*> items = player.getInventory();

                if (items.empty()) {
                    std::cout << "You can't drop any items\n";
                    InputHandler::waitForUser();
                }
                else {
                    for (Object* item : items) {
                        std::cout << "==== " << item->getName() << "\n";
                    }
                    std::cout << std::endl << "What Item do you want to drop?" << std::endl;
                    bool loop = true;
                    while (loop) {
                        std::string objectInput = InputHandler::getUserInput();
                        if (objectInput == "") {
                            loop = false;
                        }
                        else if (player.hasItem(objectInput)) {
                            auto object = player.findInventoryObject(objectInput);
                            world->findLocation(player.getCurrentLocation())->addLocationObject(object);
                            player.dropInventoryObject(objectInput);
                            loop = false;

                        }
                        else {
                            std::cout << "This object doesn't exist here! Try again" << std::endl;
                        }
                    }

                }
            }

            else if (playerAction == "sleep") {
                std::cout << player.Sleep(world->findLocation(player.getCurrentLocation())->canPlayerSleepHere());
                InputHandler::waitForUser();
            }
        

        else if (playerAction == "move") {

            std::cout << std::endl;
            std::cout << "Where would you like to move to?" << std::endl;

            world->outputLocationConnections(player.getCurrentLocation());

            // Display the cancellation option
            std::cout << "\n==== Cancel" << std::endl;
            std::cout << "Type 'Cancel' to return to the main menu.\n";
            std::cout << std::endl;

            bool loop = true;

            while (loop) {

                std::string locationInput = InputHandler::getUserInput();

                // Cancel movement and return to main menu
                if (locationInput == "cancel") {
                    std::cout << "\nMovement cancelled. Returning to main menu.\n";
                    loop = false;
                }
                else {
                    World::LOCATION_ENUMS inputLocation =
                        world->findLocation(locationInput);

                    if (world->isLocationConnected(player.getCurrentLocation(), inputLocation)) {

                        if (inputLocation == World::THREE_HUESTON_AVE_LIVING_ROOM &&
                            !player.hasItem("Silver key")) {

                            std::cout << "You have to unlock this door to access this location, try again"
                                << std::endl;
                        }
                        else if (inputLocation == World::CONSTRUCTION_DEPOT_INTERIOR &&
                            Time::getDay() < 10) {

                            std::cout << "The construction depot isn't open yet, try again"
                                << std::endl;
                        }
                        else if (inputLocation == World::WOODED_TRAIL && Time::getDay() < 8) { //if it's not day 8 yet
                            std::cout << "The trail isn't open for hikers yet, try again later" << std::endl;
                        }
                        else if (inputLocation == World::NORTH_RIVER_ROAD && Time::getDay() < 5) { //if it's not day 5 yet
                            std::cout << "The opening isn't big enough, try again later" << std::endl;
                        }
                        else {
                            player.moveTime(
                                world->findLocation(player.getCurrentLocation())->getIndoors()
                            );

                            player.setCurrentLocation(inputLocation);
                            player.decreaseWater();
                            player.changeEnergy(-1);
                            player.changeFood(-1);

                            loop = false;
                        }
                    }
                    else {
                        std::cout << "That location doesn't exist here! Try again, or type 'Cancel' to return."
                            << std::endl;
                    }
                }
            }
            }


        else if (playerAction == "restart" || playerAction == "quit") {
            gameState = GameState::gameStateTest(playerAction);
            }
        else if (playerAction != "") {
            std::cout << "I don't know what you mean! Try again" << std::endl;
            InputHandler::waitForUser();
        }

		    //New Death Functionality
		    if (player.isCharacterDead()) {
			    std::cout << "You have died due to starvation or dehydration." << std::endl;
			    break;
		    }

		    if (player.isCharacterExhausted()) {
			    std::cout << "You have run out of energy and can no longer continue your journey." << std::endl;
			    break;
		    }
            if (Time::getDay() == 30) {
                gameState = GameState::testWin(Time::getDay());
            }
        } while (gameState == GameStates::Running);

        if (gameState == GameStates::Restart) {
            restartGame = true;
        }

       // if (gameState == GameStates::Win) {
        //    gameState = GameState::testWin(Time::getDay());
       // }

        if (player.isCharacterDead()) {

            std::string reason;

            if (player.getFood() <= 0) {
                reason = "Starvation";
            }
		    else if (player.getWater() <= 0) {
			    reason = "Dehydration";
		    }
            else if (player.getEnergy() <= 0) {
                reason = "Exhaustion";
            }

            PrintDeathScreen(reason);

            std::string choice;

            while (true) {
                std::cout << "Enter your choice: ";
                std::cin >> choice;

                if (choice == "r" || choice == "R") {
                    restartGame = true;
                    break;
                }
                else if (choice == "q" || choice == "Q") {
                    restartGame = false;
                    break;
                }
                else {
                    std::cout << "Invalid choice. Press R or Q.\n";
                }
            }
        }
        if (gameState == GameStates::Quit) {
            return 0;
            std::exit(0);
        }


    delete world;
	Time::resetTime(); // ensure time is reset for the next game loop if the player chooses to restart

    } // End restart loop

    return 0;
}


//TODO: Move this somewhere else possible UI
void PrintDeathScreen(std::string reason)
{
    system("cls");

    std::cout << "\n";
    std::cout << "====================================\n";
    std::cout << "             GAME OVER              \n";
    std::cout << "====================================\n\n";

    std::cout << "You have died!\n\n";
    std::cout << "Cause of death: " << reason << "\n\n";

    std::cout << "====================================\n";
    std::cout << "         Press R to Restart         \n";
    std::cout << "         Press Q to Quit            \n";
    std::cout << "====================================\n\n";
}



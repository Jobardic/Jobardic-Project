#include "InputPrompts.h"
#include "InputChoice.h"
#include "Location.h"
#include <string>
#include "StoryEvent.h"
#include "World.h"
#include "UI.h"

StoryEvent::StoryEvent(std::string desc, InputPrompts* inputPrompt) {
	StoryEvent::desc = desc;
	StoryEvent::location = location;
	StoryEvent::inputPrompt = inputPrompt;
}
StoryEvent::StoryEvent(int time[3], std::unordered_map<World::LOCATION_ENUMS, std::vector<Object*>> objects, World* w, int index) {
	daySchedule = time[0];
	hourSchedule = time[1];
	minuteSchedule = time[2];

	//ToDo / technical debt: 
	// clean up incoming "objects" argument to not include things like duplicate items
	// make world class static such that storyevent doesn't need to keep track of the world its applying to
	objectsToAddToLocations = objects;
	world = w;
	eventIndex = index;

	addsObjects = true;
}
StoryEvent::StoryEvent(int time[3], World* w, int index) {
	daySchedule = time[0];
	hourSchedule = time[1];
	minuteSchedule = time[2];

	world = w;
	eventIndex = index;

	addsObjects = false;
}
std::string StoryEvent::getDescription() {
	return desc;
}

Location* StoryEvent::getLocation() {
	return location;
}

InputPrompts* StoryEvent::getInputPrompt() {
	return inputPrompt;
}

void StoryEvent::attemptEvent() {
	//Potential ToDo:
	//delegating time calculation to a Time::isAtOrAfter(int[3]) function which returns true if the current time is at or passed the time in the function argument.

	int currentTime = (Time::getDay() * 24 * 60) + (Time::getHour() * 60) + Time::getMinute();
	int eventTime = (daySchedule * 24 * 60) + (hourSchedule * 60) + minuteSchedule;

	if (currentTime >= eventTime && !executed) {
		if (addsObjects && addsObjectsToLocations()) {
			for (const auto& mapping : objectsToAddToLocations) {
				for (const auto& object : mapping.second) {
					world->findLocation(mapping.first)->addLocationObject(object);
				}
			}
		}

		if (eventIndex == 2) {
			world->setStorming(true);
			/*InputChoice progress("Type \"Continue\" to Continue");
			std::vector<InputChoice*> choices = { &progress };
			InputPrompts opening(choices);
			StoryEvent* stormStartEvent = new StoryEvent("test", &opening);
			
			bool quit = false;
			do {
				system("cls");
				UI::displayOutput(stormStartEvent);
				//std::string userInput;
				//std::cin >> userInput;
				if (InputHandler::getAndCompareUserInput("continue")) {
					quit = true;
				}
				else {
					//std::cout << "Unrecognized Command. Please try again." << "\n";
				}
			} while (quit == false);*/
		}

		if (eventIndex == 3) {
			world->setStorming(false);
		}

		executed = true;
	}
}
bool StoryEvent::addsObjectsToLocations() {
	return (!objectsToAddToLocations.empty());
}
bool StoryEvent::hasExecuted() {
	return executed;
}
int StoryEvent::getDayThreshold() {
	return daySchedule;
}
int StoryEvent::getHourThreshold() {
	return hourSchedule;
}
int StoryEvent::getMinuteThreshold() {
	return minuteSchedule;
}
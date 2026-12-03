#include "World.h"
#include <iostream>
#include <unordered_map>
#include <string>
#include <random>
#include <ctime>
#include <cctype>
#include "StoryEvent.h"
#include "EventManager.h"

/*
* 
* World class which manages all location class instances. 
* 
* Scope includes: initializing locations and objects in the world,
                  placing the objects into specific locations,
*                 establishing connections between locations which allow player travel between them
*                 processing and mapping player input to matching locations
*                 creating story events and adding them to the EventManager
* 
* 
* 
*/

/*
    To add locations to the world:
         1) add a new enum value to the LOCATION_ENUMS initialization in World.h. 
         2) add a new "createLocation()" function call in the constructor function "World()"
              provide it the new enum value, as well as a name and description strings.
              additionally, add two bool values: the first is for if the player can sleep, the second for if the location is indoors
         3) add new "addConnectedLocations()" function calls to the constructor to allow traversal to/from the location by the player
               e.g if we want the player to be able to be able to traverse NEWLOCATION -> OTHERLOCATION,
                           addConnectedLocations(NEWLOCATION, OTHERLOCATION)
                   if we want the player to be able to move back (OTHERLOCATION -> NEWLOCATION),
                           addConnectedLocations(OTHERLOCATION, NEWLOCATION)
            unless you want an explicitly one-way path you must add both versions of the function call
         4) add entries of {string, LOCATION_ENUM} to the locationInputMap

                the strings are what the player can input after the "Move" action to move to the inputted location.
                each entry string must have no spaces before all or after all characters and no capitalization
                    e.g  "  new_location", "new_location    ", "New_Location" will not work.
                at least one entry with a string directly matching the location name must be added 
                    e.g if the new location is called "Big House" with enum BIG_HOUSE, 
                        add an entry {"big house",BIG_HOUSE}
                strings must be unique to their entry
                    e.g {"big house", BIG_HOUSE_ONE},{"big house", BIG_HOUSE_TWO} will not work
                    but {"big house", BIG_HOUSE},{"bh", BIG_HOUSE} will work.                      

	To add objects to the world:
		1) create a new object in the World() constructor function
			e.g Object* newObject = new Object("object name", "object description");
		2) add the desired number copies of the object to the desired locations using the placeObjects() function
			e.g placeObjects(newObject, {LOCATION_ENUM1, LOCATION_ENUM2}, 2, false);
				- the first argument is the object pointer
				- the second argument is a vector of location enums where the object can be placed
				- the third argument is how many copies of the object to place in random locations from the provided vector
				- the fourth argument is a bool for if duplicates are allowed (e.g if true, all copies could be placed in one location, if false, each copy will be placed in a different location)

    To add new story events:
           1) create new story event in World() constructor by adding a new line initalizing it. More details on its parameters in StoryEvent.cpp
              e.g       StoryEvent* event = new StoryEvent(event_time,event_objects, this);
          2) add the story event to the EventManager by calling EventManager's addEvent method in the World() constructor
              e.g        EventManager::addEvent(event);
*/

//World Constructor
//initializes all locations and objects with their intended data.
World::World() {

    createLocation(HOME_BEDROOM, "Home Bedroom", "You stand in your bedroom.\nYour bed is slightly disheveled, why bother making your bed if the moon is really coming down.", true, true, 0.0);
    createLocation(HOME_KITCHEN, "Home Kitchen", "You stand in your kitchen. The stovetop is cracked.", false, true, 0.0);
    createLocation(HOME_LIVINGROOM, "Home Living Room", "You stand in your living room. A fine layer of dust is collecting on the coffee table.", false, true, 0.0);
    createLocation(HOME_BATHROOM, "Home Bathroom", "You stand in your bathroom. The sink doesn't work.", false, true, 0.0);
    createLocation(HOME_FRONTDOOR, "Home Front Door", "You stand at the front door. You can almost see the other housees through the peephole.", false, true, 0.0);
    createLocation(HOME_FRONTPORCH, "Home Front Porch", "You step outside onto your front porch. The air is stale and chilly.", false, false, 0.0);
    createLocation(HOME_BACKDOOR, "Home Back Door", "You stand by the back door. You can see trees through a window.", false, true, 0.0);
    createLocation(HOME_BACKYARD, "Home Backyard", "You are now outside in your backyard. The trees lining you backyard sway in the wind.", false, false, 0.0);
    createLocation(SOUTHERN_FOREST_EDGE, "Southern Forest Edge", "You trek through the south edge of the forest. \033[3mYou should be careful not to get lost in here.\003[0m", false, false, 0.0);
    createLocation(INNER_WOODS, "Inner Woods", "You stand in the middle of the forest. \003[3mIt is eerie and quiet.\033[0m", false, false, 0.0);
    createLocation(WESTERN_FOREST_EDGE, "Western Forest Edge", "You trek through the western edge of the forest. \033[3mThe shadows between the trees dance to the shuffle of the leaves.\003[0m", false, false, 0.0);
    createLocation(EASTERN_FOREST_EDGE, "Eastern Forest Edge", "You trek through the eastern edge of the forest. \033[3mThe stones beneath your feet are rough and ragged.\003[0m", false, false, 0.0);
    createLocation(NORTHERN_FOREST_EDGE, "Northern Forest Edge", "You trek through the northern edge of the forest. \033[3mThe trees seem to twist under the shade of their own foliage.\003[0m", false, false, 0.0);
    createLocation(HOME_LAWN, "Home Lawn", "You look over your front lawn. \033[3mYou haven't mowed it in a few weeks.\033[0m", false, false, 0.0);

    createLocation(LINCOLN_COURT, "Lincoln Court", "You walk out onto the street. There are a few abandoned houses on it. The street is empty.", false, false, 0.01);
    createLocation(THREE_LINCOLN_COURT_FRONT_DOOR, "3 Lincoln Court Front Door", "You stand at one of the front doors of one of the abandoned houses on your street.\nYou don't remember who lived here.", false, false, 0.3);
    createLocation(FOUR_LINCOLN_COURT_FRONT_DOOR, "4 Lincoln Court Front Door", "You stand at one of the front doors of one of the abandoned houses on your street.\nYou don't remember his name.", false, false, 0.4);
    createLocation(NORTH_HUESTON_AVE, "North Hueston Ave", "You walk down the northern section of the distributary road connected to your street.\nThere are some abandonded houses here. Wind skims the void that kept neighbors apart.", false, false, 0.0);
    createLocation(TWELVE_HUESTON_AVE_FRONT_DOOR, "12 Hueston Ave Front Door", "You stand at one of the front doors of one of the abandoned houses on Hueston Ave.\nYou think she used to have lilacs in her garden.", false, false, 0.3);
    createLocation(FOURTEEN_HUESTON_AVE_FRONT_DOOR, "14 Hueston Ave Front Door", "You stand at one of the front doors of one of the abandoned houses on Hueston Ave.\nYou notice oil stains on the driveway, you remeber she liked cars.", false, false, 0.5);
    createLocation(SOUTH_HUESTON_AVE, "South Hueston Ave", "You walk down the southern section of the distributary road connected to your street.\nThere are some more abandonded houses here. The wind produces a familiar note.", false, false, 0.0);
    createLocation(FIVE_HUESTON_AVE_FRONT_DOOR, "5 Hueston Ave Front Door", "You stand at one of the front doors of one of the abandoned houses on Hueston Ave.\nYou think his name was Reginald.", false, false, 0.4);
    createLocation(THREE_HUESTON_AVE_FRONT_DOOR, "3 Hueston Ave Front Door", "You stand at one of the front doors of one of the abandoned houses on Hueston Ave.\n\033[4mIt has a silver lock.\033[0m", false, false, 0.1);
    createLocation(THREE_HUESTON_AVE_LIVING_ROOM, "3 Hueston Ave Living Room", "You stand inside 3 Hueston Ave. It is dusty and barren.", false, true, 0.2);
    // ^ This location opens up after you find the silver key
    createLocation(SIX_HUESTON_AVE_FRONT_DOOR, "6 Hueston Ave Front Door", "You stand at one of the front doors of one of the abandoned houses on Hueston Ave.\nYou remember they used to have an immaculate lawn.\nThe yellow grass crinkles underfoot.", false, false, 0.4);
    createLocation(ONE_HUESTON_AVE_FRONT_DOOR, "1 Hueston Ave Front Door", "You stand at one of the front doors of one of the abandoned houses on Hueston Ave.\nYou wish you got to know her better.", false, false, 0.5);
    createLocation(EAST_MAIN_STREET, "East Main Street", "You walk down the eastern part of Main Street. You used to know the kids that would loiter here.", false, false, 0.0);
    createLocation(ONE_TWELVE_MAIN_STREET_FRONT_DOOR, "112 Main Street Front Door", "You stand at one of the front doors of one of the abandoned houses on Main Street.\nYou don't know who lived here.", false, false, 0.2);
    createLocation(ONE_TWELVE_MAIN_STREET_SIDE_DOOR, "112 Main Street Side Door", "You stand at one of the front doors of one of the abandoned houses on Main Street.\nThe latch is broken.", false, false, 0.2);

    createLocation(TOWN_DINER_ENTRANCE, "Town Diner Entrance", "You view the entrance of the most notable diner in town.\nYou remember the smell that would waft from this place around breakfast. \033[3mThat's gone now.\033[0m", false, false, 0.15);
    createLocation(TOWN_DINER_BACKLOT, "Town Diner Backlot", "You've come to stand behind the town diner.\nIts parking spaces empty and the dumpster full of rodents scavenging for any leftover scraps.", false, false, 0.5);
    createLocation(WEST_MAIN_STREET, "West Main Street", "You walk down the western part of the Main Street. You remember walking down Main Street every morning.", false, false, 0.0);
    createLocation(GROCERY_STORE_ENTRANCE, "Grocery Store Entrance", "You stand to enter the grocery store. It has closed for repairs for a while now.", false, false, 0.15);
    createLocation(GROCERY_STORE_BACKLOT, "Grocery Store Backlot", "You've come to stand behind the grocery store. Its parking spaces stained with oil and the dumpster leaking.", false, false, 0.5);
    createLocation(CONSTRUCTION_DEPOT_ENTRANCE, "Construction Depot Entrance", "You stand at the entrance to the construction store. The smell of lumber and oil fills the air.\n\003[4mIt says it should open sometime next week.\033[0m", false, false, 0.0);
    createLocation(CONSTRUCTION_DEPOT_INTERIOR, "Construction Depot Interior", "You walk inside the construction depot. Your shoes come down hard on the hard tile floors.\nIt keeps many useful tools and materials in stock.", false, true, 0.0);
    // ^ This location opens after 10 days
    createLocation(ARCADE_ENTRANCE, "Arcade Entrance", "You stand and look askance at the entrance of the arcade.\nIts games, whose lights and sounds would fill the surrounding alleys, now lie dormant and dark.\n\033[3mYou have no desire to go in.\033[0m", false, false, 0.0);
    createLocation(ARCADE_ALLEY, "Arcade Alley", "You duck into the alley on the side of the arcade.\nIts dark shadows lap the barrier between itself and the rest of the world.", false, false, 0.2);
    createLocation(TOWN_PARK, "Town Park", "You walk through a park, it has a playground, garden, and a lot of grass to walk your dog on.\n\033[3mThough, many of the facilities have seen better days.\033[0m", false, false, 0.1);
    createLocation(TOWN_GARDEN, "Town Garden", "You look upon the town garden. It usually has many freshly grown vegetables and fruits,\nbut it's verdancy has long since gone and many vegetables are not in season right now.\n\033[3mYou doubt they ever will be again.\033[0m", false, false, 0.0);
    createLocation(WATER_WELL, "Water Well", "You peer into the well, its so deep light doesn't reach the bottom. \033[3mYou can fill a bucket with fresh water here.\033[0m", false, false, 0.0);
    // South Area unlocks after 5 days
    createLocation(FENCE_OPENING, "Fence Opening", "The fence behind the diner has a small opening in it, but not enough to climb through \033[3mMaybe it will be more open later in the week.\033[0m", false, false, 0.0);
    createLocation(NORTH_RIVER_ROAD, "North River Road", "You walk down the northern section of a road south of your town.\nThere are some more abandonded houses here. You can faintly hear a river running.", false, false, 0.0);
    createLocation(TWELVE_RIVER_ROAD_FRONT_DOOR, "12 River Road Front Door", "You stand at the front door of one of the abandoned houses on River Road.\nThis house looks like it's been abandoned for over a year", false, false, 0.05);
    createLocation(RIVER, "River", "The trees make a cool canopy over the river. It is calm and pleasant, with the familiar smell of fish. \033[3mThe thought it will be gone soon is bittersweet.\033[0m", false, false, 0.1);
    createLocation(ELEVEN_RIVER_ROAD_FRONT_DOOR, "11 River Road Front Door", "You stand the front door of one of the abandoned houses on River Road.\nYou think you smell something cooking, but it's just the smell of the diner from up the street.", false, false, 0.5);
    createLocation(SOUTH_RIVER_ROAD, "South River Road", "You walk down the southern section of a road south of your town.\nThere are some more abandonded houses here. The road ends with a cemetary.", false, false, 0.0);
    createLocation(TWENTY_TWO_RIVER_ROAD_FRONT_DOOR, "22 River Road Front Door", "You stand at the front door of one of the abandoned houses on River Road.\nIt looks like it's the caretaker of the cemetary, but you can't tell.", false, false, 0.5);
    createLocation(TWENTY_THREE_RIVER_ROAD_FRONT_DOOR, "23 River Road Front Door", "You stand at the front door of one of the abandoned houses on River Road.\nThe windows have dozens of childrens drawings taped to it. \033[3mYou try not to put much thought into it.\033[0m", false, false, 0.6);
    createLocation(CEMETARY, "Cemetary", "It's the town cemetary. The grass is well-cut and the air is somehow cooler here.\nYou don't want to spend too much time here. It brings bad memories", false, false, 0.08);
    createLocation(TRAIL_ENTRANCE, "Trail Entrance", "It's the entrance to the town trail, which should be open again soon.\nYou wish you hiked it more.", false, false, 0.0);
    // North area unlocks after 8 days
    createLocation(WOODED_TRAIL, "Wooded Trail", "The trail is comforting and well-defined so you don't get lost\nIt's empty except for you", false, false, 0.0);
    createLocation(KELSEY_LANE, "Kelsey Lane", "It's the northern road the trail leads to, which has abandonded houses of its own.\nYou feel like you had a friend who lived here.", false, false, 0.0);
    createLocation(THREE_KELSEY_LANE_FRONT_DOOR, "3 Kelsey Lane Front Door", "You stand at the front door of one of the abandoned houses on Kelsey Lane.\nThe house seems very vibrant, with lawn and porch decorations", false, false, 0.3);
    createLocation(FOUR_KELSEY_LANE_FRONT_DOOR, "4 Kelsey Lane Front Door", "You stand at the front door of one of the abandoned houses on Kelsey Lane.\nThe porch is very unkempt and dirty, with plastic toys and ceramic pots scattered about. \033[3mYou debate taking one of them.\033[0m", false, false, 0.3);
    createLocation(NINE_KELSEY_LANE_FRONT_DOOR, "9 Kelsey Lane Front Door", "You stand at the front door of one of the abandoned houses on Kelsey Lane.\nThe house is yellow and has many sunflowers in the front lawn, it brings a faint smile to your face.", false, false, 0.3);
    createLocation(TEN_KELSEY_LANE_FRONT_DOOR, "10 Kelsey Lane Front Door", "You stand at the front door of one of the abandoned houses on Kelsey Lane.\nYou peer into the window, as you think you saw something move. It was probably just your imagination.", false, false, 0.3);


    Object* chewtoy = new Object("Chewtoy", "It is your dog's favorite cheeseburger chewtoy, which reminds you that you haven't seen your dog in a while.");
    Object* burger = new Object("Burger", "A delicious burger is waiting in the oven... \033[1mWait. What is a burger doing in the oven?\033[0m", 40);
    Object* dog = new Object("Your Dog", "Your beloved pet you've had for years! He loves his chewtoy.");
    Object* firewood = new Object("Firewood", "Wood that can be burned for a long time to generate warmth.");
    Object* wooden_planks = new Object("Wooden Planks", "Wood that can be burned or used to board up your house.");
    Object* coal = new Object("Coal", "Fuel that can be burned for a long time.");
    Object* fire_axe = new Object("Fire Axe", "A tool you can use to chop wood or as a weapon.");
    Object* silver_key = new Object("Silver key", "A key that shines in the moonlight. \033[3mYou wonder what it unlocks.\033[0m");
    Object* half_generator = new Object("Generator", "A half full generator that can burn fuel for warmth for multiple days. It smells like diesel.");
    Object* burger_bag = new Object("Bag of Burgers", "A large bag of food that can last you multiple days... \033[1mWho put all these burgers in a bag?\033[0m");
    Object* cabbage = new Object("Cabbage", "A delicious leafy vegetable you can eat, it's high in vitamin C!", 20);
    Object* potato_bag = new Object("Bag of Potatoes", "A bag of brown starchy plants you can eat for multiple days! They don't taste very good raw though.", 35);
    Object* wallet = new Object("Wallet", "A brown leather wallet with \033[1m$70\033[0m in it! You wonder whose it is but there's no identification inside.");
    Object* dog_food_bag = new Object("Dog Food Bag", "A bag of food for your dog! ... \033[3mIt doesn't taste very good.\033[0m");
	Object* bucket = new Object("Bucket", "An old metal bucket which can be used to collect water from the well.");

   
    Object* sandwich = new Object("Sandwich", "A meal that can last you a day", 40);
    Object* corn_bag = new Object("Bag of Corn", "Some vegetables that can last you a day", 35);
    Object* rice_bag = new Object("Bag of Rice", "A starch that can last you a day", 30);
    Object* chicken_bucket = new Object("Bucket of Chicken", "A meal that can last you a day", 50);
    Object* lo_mein = new Object("Box of Lo Mein", "A meal that can last you a day", 40);
    Object* broccoli_bag = new Object("Bag of Broccoli", "A vegetable that can last you a day", 30);
    Object* carrot_bag = new Object("Bag of Carrots", "A vegetable that can last you a day", 25);
    Object* water_bottle = new Object("Bottle of Water", "A plastic bottle of water to quench your thirst",1);
    Object* iced_tea = new Object("Bottle of Iced Tea", "A bottle of sweet iced tea that can fill your thirst",1);
    Object* fruit_juice = new Object("Bottle of Fruit Juice", "A bottle of fruit juice that can fill your thirst",1);
    Object* coffee = new Object("Can of Coffee", "A can of coffee to give you energy for the day",1);
    Object* sports_drink = new Object("Sports drink", "A sports drink that can give you energy for the day",1);
    Object* foodLoot[10] = { burger, cabbage, potato_bag, sandwich, corn_bag, rice_bag, chicken_bucket, lo_mein, broccoli_bag, carrot_bag };
    //Array of food that is used for loot generation
    Object* drinkLoot[10] = { water_bottle, water_bottle, water_bottle, water_bottle, water_bottle, water_bottle, iced_tea, fruit_juice, coffee, sports_drink };
    //Array of food that is used for loot generation
    Object* tree_branch = new Object("Tree Branch", "A branch fallen from a tree nearby, could be used as a weapon");
    Object* dead_salmon = new Object("Dead Salmon", "A beached salmon from the side of the river, it's still fresh");


    Object* weather_report_letter = new Object("NOAA Report Letter", "\"WEATHER ADVISORY:\n   Residents are advised to stay indoors and exercise caution for the next 48 hours\n   due to predicted incoming heavy rainfall and thunder\"");
    int weather_report_time[3] = { 2,0,0 }; //Day 2, Hour 0, Minute 0
    std::unordered_map<World::LOCATION_ENUMS, std::vector<Object*>> weather_report_objects = { 
        {HOME_FRONTPORCH,{weather_report_letter}}
    };
    StoryEvent* addWeatherReportToMailboxEvent = new StoryEvent(weather_report_time,weather_report_objects, this);
    EventManager::addEvent(addWeatherReportToMailboxEvent);
    
    
    

    //ToDo: combine the connected location adding & item adding w/ createLocation() function

    addConnectedLocation(HOME_BEDROOM, HOME_LIVINGROOM);
    addConnectedLocation(HOME_LIVINGROOM, HOME_BEDROOM);

    addConnectedLocation(HOME_BEDROOM, HOME_BATHROOM);
    addConnectedLocation(HOME_BATHROOM, HOME_BEDROOM);

    addConnectedLocation(HOME_LIVINGROOM, HOME_KITCHEN);
    addConnectedLocation(HOME_KITCHEN, HOME_LIVINGROOM);

    addConnectedLocation(HOME_LIVINGROOM, HOME_BATHROOM);
    addConnectedLocation(HOME_BATHROOM, HOME_LIVINGROOM);

    addConnectedLocation(HOME_LIVINGROOM, HOME_BACKDOOR);
    addConnectedLocation(HOME_BACKDOOR, HOME_LIVINGROOM);

    addConnectedLocation(HOME_BACKDOOR, HOME_BACKYARD);
    addConnectedLocation(HOME_BACKYARD, HOME_BACKDOOR);

    addConnectedLocation(HOME_KITCHEN, HOME_FRONTDOOR);
    addConnectedLocation(HOME_FRONTDOOR, HOME_KITCHEN);

    addConnectedLocation(HOME_FRONTDOOR, HOME_FRONTPORCH);
    addConnectedLocation(HOME_FRONTPORCH, HOME_FRONTDOOR);

    addConnectedLocation(HOME_BACKYARD, SOUTHERN_FOREST_EDGE);
    addConnectedLocation(SOUTHERN_FOREST_EDGE, HOME_BACKYARD);

    addConnectedLocation(INNER_WOODS, SOUTHERN_FOREST_EDGE);
    addConnectedLocation(SOUTHERN_FOREST_EDGE, INNER_WOODS);

    addConnectedLocation(INNER_WOODS, WESTERN_FOREST_EDGE);
    addConnectedLocation(WESTERN_FOREST_EDGE, INNER_WOODS);

    addConnectedLocation(INNER_WOODS, EASTERN_FOREST_EDGE);
    addConnectedLocation(EASTERN_FOREST_EDGE, INNER_WOODS);

    addConnectedLocation(INNER_WOODS, NORTHERN_FOREST_EDGE);
    addConnectedLocation(NORTHERN_FOREST_EDGE, INNER_WOODS);

    addConnectedLocation(HOME_FRONTPORCH, HOME_LAWN);
    addConnectedLocation(HOME_LAWN, HOME_FRONTPORCH);

    addConnectedLocation(LINCOLN_COURT, HOME_LAWN);
    addConnectedLocation(HOME_LAWN, LINCOLN_COURT);

    addConnectedLocation(LINCOLN_COURT, THREE_LINCOLN_COURT_FRONT_DOOR);
    addConnectedLocation(THREE_LINCOLN_COURT_FRONT_DOOR, LINCOLN_COURT);

    addConnectedLocation(LINCOLN_COURT, FOUR_LINCOLN_COURT_FRONT_DOOR);
    addConnectedLocation(FOUR_LINCOLN_COURT_FRONT_DOOR, LINCOLN_COURT);

    addConnectedLocation(LINCOLN_COURT, NORTH_HUESTON_AVE);
    addConnectedLocation(NORTH_HUESTON_AVE, LINCOLN_COURT);

    addConnectedLocation(TWELVE_HUESTON_AVE_FRONT_DOOR, NORTH_HUESTON_AVE);
    addConnectedLocation(NORTH_HUESTON_AVE, TWELVE_HUESTON_AVE_FRONT_DOOR);

    addConnectedLocation(FOURTEEN_HUESTON_AVE_FRONT_DOOR, NORTH_HUESTON_AVE);
    addConnectedLocation(NORTH_HUESTON_AVE, FOURTEEN_HUESTON_AVE_FRONT_DOOR);

    addConnectedLocation(SOUTH_HUESTON_AVE, NORTH_HUESTON_AVE);
    addConnectedLocation(NORTH_HUESTON_AVE, SOUTH_HUESTON_AVE);

    addConnectedLocation(SOUTH_HUESTON_AVE, FIVE_HUESTON_AVE_FRONT_DOOR);
    addConnectedLocation(FIVE_HUESTON_AVE_FRONT_DOOR, SOUTH_HUESTON_AVE);

    addConnectedLocation(SOUTH_HUESTON_AVE, THREE_HUESTON_AVE_FRONT_DOOR);
    addConnectedLocation(THREE_HUESTON_AVE_FRONT_DOOR, SOUTH_HUESTON_AVE);

    addConnectedLocation(HOME_BACKYARD, WATER_WELL);
    addConnectedLocation(WATER_WELL, HOME_BACKYARD);

    addConnectedLocation(FIVE_HUESTON_AVE_FRONT_DOOR, THREE_HUESTON_AVE_FRONT_DOOR);
    addConnectedLocation(THREE_HUESTON_AVE_FRONT_DOOR, FIVE_HUESTON_AVE_FRONT_DOOR);

    addConnectedLocation(THREE_HUESTON_AVE_LIVING_ROOM, THREE_HUESTON_AVE_FRONT_DOOR);
    addConnectedLocation(THREE_HUESTON_AVE_FRONT_DOOR, THREE_HUESTON_AVE_LIVING_ROOM);

    addConnectedLocation(SOUTH_HUESTON_AVE, SIX_HUESTON_AVE_FRONT_DOOR);
    addConnectedLocation(SIX_HUESTON_AVE_FRONT_DOOR, SOUTH_HUESTON_AVE);

    addConnectedLocation(SOUTH_HUESTON_AVE, ONE_HUESTON_AVE_FRONT_DOOR);
    addConnectedLocation(ONE_HUESTON_AVE_FRONT_DOOR, SOUTH_HUESTON_AVE);

    addConnectedLocation(SOUTH_HUESTON_AVE, EAST_MAIN_STREET);
    addConnectedLocation(EAST_MAIN_STREET, SOUTH_HUESTON_AVE);

    addConnectedLocation(ONE_TWELVE_MAIN_STREET_FRONT_DOOR, EAST_MAIN_STREET);
    addConnectedLocation(EAST_MAIN_STREET, ONE_TWELVE_MAIN_STREET_FRONT_DOOR);

    addConnectedLocation(ONE_TWELVE_MAIN_STREET_FRONT_DOOR, ONE_TWELVE_MAIN_STREET_SIDE_DOOR);
    addConnectedLocation(ONE_TWELVE_MAIN_STREET_SIDE_DOOR, ONE_TWELVE_MAIN_STREET_FRONT_DOOR);

    addConnectedLocation(TOWN_DINER_ENTRANCE, EAST_MAIN_STREET);
    addConnectedLocation(EAST_MAIN_STREET, TOWN_DINER_ENTRANCE);

    addConnectedLocation(TOWN_DINER_ENTRANCE, TOWN_DINER_BACKLOT);
    addConnectedLocation(TOWN_DINER_BACKLOT, TOWN_DINER_ENTRANCE);

    addConnectedLocation(WEST_MAIN_STREET, EAST_MAIN_STREET);
    addConnectedLocation(EAST_MAIN_STREET, WEST_MAIN_STREET);

    addConnectedLocation(WEST_MAIN_STREET, GROCERY_STORE_ENTRANCE);
    addConnectedLocation(GROCERY_STORE_ENTRANCE, WEST_MAIN_STREET);

    addConnectedLocation(GROCERY_STORE_BACKLOT, GROCERY_STORE_ENTRANCE);
    addConnectedLocation(GROCERY_STORE_ENTRANCE, GROCERY_STORE_BACKLOT);

    addConnectedLocation(TOWN_DINER_BACKLOT, GROCERY_STORE_BACKLOT);
    addConnectedLocation(GROCERY_STORE_BACKLOT, TOWN_DINER_BACKLOT);

    addConnectedLocation(WEST_MAIN_STREET, CONSTRUCTION_DEPOT_ENTRANCE);
    addConnectedLocation(CONSTRUCTION_DEPOT_ENTRANCE, WEST_MAIN_STREET);

    addConnectedLocation(CONSTRUCTION_DEPOT_INTERIOR, CONSTRUCTION_DEPOT_ENTRANCE);
    addConnectedLocation(CONSTRUCTION_DEPOT_ENTRANCE, CONSTRUCTION_DEPOT_INTERIOR);

    addConnectedLocation(WEST_MAIN_STREET, ARCADE_ENTRANCE);
    addConnectedLocation(ARCADE_ENTRANCE, WEST_MAIN_STREET);

    addConnectedLocation(ARCADE_ALLEY, ARCADE_ENTRANCE);
    addConnectedLocation(ARCADE_ENTRANCE, ARCADE_ALLEY);

    addConnectedLocation(ARCADE_ALLEY, TOWN_PARK);
    addConnectedLocation(TOWN_PARK, ARCADE_ALLEY);

    addConnectedLocation(TOWN_GARDEN, TOWN_PARK);
    addConnectedLocation(TOWN_PARK, TOWN_GARDEN);

    addConnectedLocation(NORTHERN_FOREST_EDGE, TOWN_PARK);
    addConnectedLocation(TOWN_PARK, NORTHERN_FOREST_EDGE);

    addConnectedLocation(TOWN_DINER_BACKLOT, FENCE_OPENING);
    addConnectedLocation(FENCE_OPENING, TOWN_DINER_BACKLOT);

    addConnectedLocation(ONE_TWELVE_MAIN_STREET_SIDE_DOOR, FENCE_OPENING);
    addConnectedLocation(FENCE_OPENING, ONE_TWELVE_MAIN_STREET_SIDE_DOOR);

    addConnectedLocation(NORTH_RIVER_ROAD, FENCE_OPENING);
    addConnectedLocation(FENCE_OPENING, NORTH_RIVER_ROAD);

    addConnectedLocation(TWELVE_RIVER_ROAD_FRONT_DOOR, NORTH_RIVER_ROAD);
    addConnectedLocation(NORTH_RIVER_ROAD, TWELVE_RIVER_ROAD_FRONT_DOOR);

    addConnectedLocation(NORTH_RIVER_ROAD, RIVER);
    addConnectedLocation(RIVER, NORTH_RIVER_ROAD);

    addConnectedLocation(ELEVEN_RIVER_ROAD_FRONT_DOOR, NORTH_RIVER_ROAD);
    addConnectedLocation(NORTH_RIVER_ROAD, ELEVEN_RIVER_ROAD_FRONT_DOOR);

    addConnectedLocation(NORTH_RIVER_ROAD, SOUTH_RIVER_ROAD);
    addConnectedLocation(SOUTH_RIVER_ROAD, NORTH_RIVER_ROAD);

    addConnectedLocation(SOUTH_RIVER_ROAD, TWENTY_TWO_RIVER_ROAD_FRONT_DOOR);
    addConnectedLocation(TWENTY_TWO_RIVER_ROAD_FRONT_DOOR, SOUTH_RIVER_ROAD);

    addConnectedLocation(SOUTH_RIVER_ROAD, TWENTY_THREE_RIVER_ROAD_FRONT_DOOR);
    addConnectedLocation(TWENTY_THREE_RIVER_ROAD_FRONT_DOOR, SOUTH_RIVER_ROAD);

    addConnectedLocation(SOUTH_RIVER_ROAD, CEMETARY);
    addConnectedLocation(CEMETARY, SOUTH_RIVER_ROAD);

    addConnectedLocation(NORTH_HUESTON_AVE, TRAIL_ENTRANCE);
    addConnectedLocation(TRAIL_ENTRANCE, NORTH_HUESTON_AVE);

    addConnectedLocation(TRAIL_ENTRANCE, WOODED_TRAIL);
    addConnectedLocation(WOODED_TRAIL, TRAIL_ENTRANCE);

    addConnectedLocation(WOODED_TRAIL, KELSEY_LANE);
    addConnectedLocation(KELSEY_LANE, WOODED_TRAIL);

    addConnectedLocation(KELSEY_LANE, THREE_KELSEY_LANE_FRONT_DOOR);
    addConnectedLocation(THREE_KELSEY_LANE_FRONT_DOOR, KELSEY_LANE);

    addConnectedLocation(KELSEY_LANE, FOUR_KELSEY_LANE_FRONT_DOOR);
    addConnectedLocation(FOUR_KELSEY_LANE_FRONT_DOOR, KELSEY_LANE);

    addConnectedLocation(KELSEY_LANE, NINE_KELSEY_LANE_FRONT_DOOR);
    addConnectedLocation(NINE_KELSEY_LANE_FRONT_DOOR, KELSEY_LANE);

    addConnectedLocation(KELSEY_LANE, TEN_KELSEY_LANE_FRONT_DOOR);
    addConnectedLocation(TEN_KELSEY_LANE_FRONT_DOOR, KELSEY_LANE);

    // NEW: Place objects in the world by calling placeObjects()
    
    placeObjects(chewtoy, { HOME_BACKDOOR }, 1, false);
    placeObjects(burger, { HOME_KITCHEN }, 1, false);
    placeObjects(dog, { EASTERN_FOREST_EDGE, WESTERN_FOREST_EDGE, NORTHERN_FOREST_EDGE, SOUTHERN_FOREST_EDGE, INNER_WOODS }, 1, false);
    placeObjects(firewood, { FOUR_LINCOLN_COURT_FRONT_DOOR, FIVE_HUESTON_AVE_FRONT_DOOR }, 2, false);
    placeObjects(coal, { TWELVE_HUESTON_AVE_FRONT_DOOR }, 1, false);
	placeObjects(fire_axe, { THREE_HUESTON_AVE_FRONT_DOOR }, 1, false);
	placeObjects(half_generator, { THREE_HUESTON_AVE_LIVING_ROOM }, 1, false);
	placeObjects(wooden_planks, { ONE_TWELVE_MAIN_STREET_SIDE_DOOR }, 1, false);
	placeObjects(dog_food_bag, { GROCERY_STORE_ENTRANCE }, 1, false);
	placeObjects(silver_key, { GROCERY_STORE_BACKLOT }, 1, false);
	placeObjects(wallet, { ARCADE_ALLEY }, 1, false);
	placeObjects(cabbage, { TOWN_GARDEN }, 1, false);
	placeObjects(bucket, { HOME_BATHROOM }, 1, false);
	placeObjects(tree_branch, { SOUTHERN_FOREST_EDGE, WESTERN_FOREST_EDGE, EASTERN_FOREST_EDGE, NORTHERN_FOREST_EDGE, INNER_WOODS }, 4, true);
    placeObjects(dead_salmon, { RIVER }, 1, false);
    placeObjects(rice_bag, { TWENTY_TWO_RIVER_ROAD_FRONT_DOOR }, 1, false);

    randomizeLoot(foodLoot);
    randomizeLoot(drinkLoot);
}

void World::createLocation(LOCATION_ENUMS location_enum, std::string name, std::string description, bool allowsSleep, bool isIndoors, float lootChance) {
    Location* newLocation = new Location(name, description, allowsSleep, isIndoors, lootChance);
    locationEnumToPointer.insert_or_assign(location_enum, newLocation);
}


bool World::isValidLocation(LOCATION_ENUMS loc_enum) {
    if (loc_enum == INVALID_LOCATION) {
        return false;
    }
    else {
        return true;
    }
}

World::LOCATION_ENUMS World::findLocation(std::string name) {
    
    name = InputHandler::normalizeInput(name);

    //search the possible inputs mapping for the location enum which matches the provided name after having been input corrected for spaces & capitalization
    for (const auto& mapping : locationInputMap) {
        if (mapping.first == name) {
            return mapping.second;
        }
    }
    return INVALID_LOCATION;

}

std::string World::locationString(LOCATION_ENUMS loc_enum) {
    if (findLocation(loc_enum) != nullptr) {
        return findLocation(loc_enum)->getName();
    }
    else {
        return "INVALID_LOCATION";
    }
}

Location* World::findLocation(LOCATION_ENUMS loc_enum) {
    for (const auto& mapping : locationEnumToPointer) {
        if (mapping.first == loc_enum) {
            return mapping.second;
        }
    }

    return nullptr;

}

bool World::isLocationConnected(LOCATION_ENUMS loc_enum1, LOCATION_ENUMS loc_enum2) {

    if (isValidLocation(loc_enum1) && isValidLocation(loc_enum2)) {

        auto findResult = locationConnectionsMap.find(loc_enum1);
        if (findResult != locationConnectionsMap.end()) {
            auto& locationEntry = *findResult;
            for (auto& connections : locationEntry.second) {
                if (connections == loc_enum2) {
                    return true;
                }
            }
        }

    }
    return false;
}

void World::outputLocationConnections(LOCATION_ENUMS loc_enum) {
    //ToDo: 
    // convert these "cout" statments into UI class method calls
    if (isValidLocation(loc_enum)) {

        auto findResult = locationConnectionsMap.find(loc_enum);
        if (findResult != locationConnectionsMap.end()) {
            auto& locationEntry = *findResult;

            if (locationEntry.first == loc_enum) {
                for (auto& connectionedLoc : locationEntry.second) {
                    std::cout << "=== " << locationString(connectionedLoc) << std::endl;
                }
            }
            
        }

    }
    else
    {
        std::cout << "Error: outputLocationConnections() passed INVALID_LOCATION enum, which should never happen";
    }
}

void World::placeObjects(Object* object, std::vector<LOCATION_ENUMS> locations, int copies, bool duplicates) {
    for (int i = 0; i < copies; i++) {
		int randLocationIndex = rand() % locations.size();
		LOCATION_ENUMS randLocationEnum = locations[randLocationIndex];
        findLocation(randLocationEnum)->addLocationObject(object);
        if (!duplicates && (copies - i) <= locations.size()) {      // extra check just in case function is called with duplicates = false and more copies than locations in vector
            locations.erase(locations.begin() + randLocationIndex);
        }
    }
}

void World::addConnectedLocation(LOCATION_ENUMS loc_enum1, LOCATION_ENUMS loc_enum2) {
    if (isLocationConnected(loc_enum1,loc_enum2) == false) {                  //IF loc_enum2 isn't already connected to loc_enum1...    (and isLocationConnected already returns false if one or both location enums are invalid)
        locationConnectionsMap[loc_enum1];                                    //    create mapping entry for loc_enum1 if it doesn't already exist. both the provided enum and the new vector are created by this, the vector being empty.
        auto& locationEntry = *locationConnectionsMap.find(loc_enum1);        //    gets the mapping entry we just created OR the already existing entry
        locationEntry.second.push_back(loc_enum2);                            //    adds the second location to the vector

    }
}

void World::randomizeLoot(Object** lootArray) { // Iterates over all the locations
    srand(time(0)); //randomizes the chance
    for (int fooInt = HOME_BEDROOM; fooInt != INVALID_LOCATION; fooInt++) { //Invalid Location must be the last location for this to work
        LOCATION_ENUMS foo = static_cast<LOCATION_ENUMS>(fooInt); //turns the "index" into the enum
        int num = rand();
        if (rand() % 101 < ((findLocation(foo)->getLootChance()) * 100)) { //if random chance is within the % chance of the location, put food there
            findLocation(foo)->addLocationObject(new Object(lootArray[num % 10]->getName(), lootArray[num % 10]->getDescription(), lootArray[num % 10]->getFoodValue())); //assigns a random food to the location
        }
    }
}



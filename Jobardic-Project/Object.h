#pragma once
#include <string>
#include <vector>

class Object
{
public:
	Object(std::string name, std::string description);
	Object(std::string name, std::string description, int value);
	std::string getName();
	std::string getDescription();
	int getFoodValue();
private:
	std::string name;
	std::string description;
	int foodValue;
};


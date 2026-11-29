#include "Object.h"
#include <iostream>

Object::Object(std::string name, std::string description) { //non-food objects with default to having 0 foodValue
	Object::name = name;
	Object::description = description;
	Object::foodValue = 0;
}

Object::Object(std::string name, std::string description, int value) {
	Object::name = name;
	Object::description = description;
	Object::foodValue = value;
}

std::string Object::getName() {
	return name;
}

std::string Object::getDescription() {
	return description;
}

int Object::getFoodValue() {
	return foodValue;
}
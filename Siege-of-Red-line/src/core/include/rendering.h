#pragma once

#include <iostream>
#include <cstddef>
#include <fstream>
#include <map>
#include <unordered_map>
#include <vector>
#include <string>
#include <algorithm>

struct tiles {
	std::unordered_map<unsigned int, int> tileid = {}; // first = tileid, second = orientations, thinking of introducing 4 orientations or 8 orientations depending on what type of map it is gonna be isometric or top down map, haven't decided
};

struct objects {
	std::unordered_map<unsigned int, int> objectid = {}; // first = objectid, second = orientations
};

class animations {
public:
	std::unordered_map<unsigned int, int> animationid = {}; // first = animationid, second = key id of the animation whether it is run or jump or attack or reload
private:

};

class layers {
public:
	int layer;
	std::vector<std::vector<int>> grid;
	void setSize(std::size_t rows, std::size_t cols) {
		grid.assign(rows, std::vector<int>(cols, 0));
	}

private:

};

class background_layer : layers {

};

class ui_layer : layers {

};

class object_layer : layers {

};

class inventory_layer : layers {

};

class effects : layers {

};


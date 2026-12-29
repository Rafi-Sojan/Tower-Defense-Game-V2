#pragma once

#include <iostream>
#include <cstdint>
#include <fstream>
#include <map>
#include <unordered_map>
#include <string>
#include <vector>
#include <algorithm>

using entity_id = std::uint32_t;

struct entity_position {
	float x = 0.0f;
	float y = 0.0f;
};

struct tower_upgrade {
	unsigned int id = 0;
	float cost = 0.0f;
	int variant = 0;
	float damage_multiplier = 1.0f;
	float range_multiplier = 1.0f;
	float cooldown_multiplier = 1.0f;
};

class tower {
public:
	struct tower_attributes {
		std::string type;
		std::string element;
		float cost;
		float radius;
		float damage;
		float health;
		float defense;
		float delay;
		float projectile;
		float projectilespeed;
		std::vector<tower_upgrade> upgrades = {}; // just used a upgrade struct 
	};
	
	// will try figuring out 
	struct sprites_animations {
		std::unordered_map<unsigned int, int> sprite_id;
		std::unordered_map<unsigned int, int> animation_id;
	};

protected:
	tower_attributes attributes;
	sprites_animations animations;
};

// will start witha archer tower and later think about other towers
class archer_tower : public tower {
public:
	archer_tower() {
		attributes.type = "archer tower";
		attributes.element = "normal";
		attributes.cost = 100.0;
		attributes.damage = 20.0;
		attributes.radius = 10.0;
		attributes.health = 75.0;
		attributes.defense = 10.0;
		attributes.delay = 1.5;
		attributes.projectile = 1;
		attributes.projectilespeed = 1.5;
		attributes.upgrades = { {150 , 0} , {200 , 1}, {250 , 2} , {300 , 3} , {350 , 4} }; // initially let there be 5 upgrades and 5 variants 
	}
};

class lightning_tower : public tower {
public:
	lightning_tower() {
		attributes.type = "lightning tower";
		attributes.element = "electric";
		attributes.cost = 150.0;
		attributes.damage = 40.0;
		attributes.radius = 10.0;
		attributes.health = 100.0;
		attributes.defense = 20.0;
		attributes.delay = 2.5;
		attributes.projectile = 3;
		attributes.projectilespeed = 2.5;
		attributes.upgrades = { {200, 0}, {300, 1}, {400, 2} };
	}
};

class fire_tower : public tower {
public:
	fire_tower() {
		attributes.type = "fire tower";
		attributes.element = "fire";
		attributes.cost = 200.0;
		attributes.damage = 40.0;
		attributes.radius = 10.0;
		attributes.health = 100.0;
		attributes.defense = 20.0;
		attributes.delay = 3;
		attributes.projectile = 1;
		attributes.projectilespeed = 3;
		attributes.upgrades = { {200, 0}, {300, 1}, {400, 2} };
	}
};

class enemies {
public:
	struct enemy_attributes {
		std::string type;
		float defense;
		float health;
		float speed;
		float attack;
		float attribute_multiplier;
		std::vector<int> variants = {};
	 };

	struct enemy_animations {
		std::unordered_map<unsigned int, int> sprite_id = {};
		std::unordered_map<unsigned int, int> animation_id = {};
	};

	const enemy_attributes& get_attributes() const noexcept {
		return attributes;
	}

protected:
	enemy_attributes attributes;

};

struct projectile_attributes {
	std::string type();
	float damage = 0.0f;
	float speed = 0.0f;
	float radius = 0.0f;
	float lifetime = 0.0f;
	int pierce_count = 1;
	bool homes_in = false;
};

struct projectile {
	entity_id id = 0;
	entity_id owner_id = 0;
	entity_id target_id = 0;
	entity_position position();
	entity_position direction();
	projectile_attributes attributes();
	float remaining_lifetime = 0.0f;
	bool active = false;
};

struct castle {
	float health = 100.0f;
	float max_health = 100.0f;
	float defense = 0.0f;
	float max_defense = 0.0f;
	int lives_remaining = 20;
};

struct obstacle {
	entity_id id = 0;
	entity_position position{};
	entity_position size{};
	float health = 0.0f;
	bool destructible = false;
	bool blocks_enemies = true;
	bool blocks_projectiles = true;
};

class Kirby : enemies {
public:
	using enemies::get_attributes;
	Kirby() {
		attributes.type = "Kirby";
		attributes.defense = 5;
		attributes.health = 50;
		attributes.speed = 1;
		attributes.attack = 2; // kirby initially without a power up is weak
		attributes.attribute_multiplier = 4;
		attributes.variants = { 0, 1, 2 }; // adding variants so that they have different sprites upon crossing a threshold level with upgraded attributes
		
		// knife size increases and kirby may get a armor restricting to 3 variants
	}
};

class MetaKnight : enemies {
public:
	using enemies::get_attributes;
	MetaKnight() {
		attributes.type = "MetaKnight";
		attributes.defense = 20;
		attributes.health = 60;
		attributes.speed = 2;
		attributes.attack = 10;
		attributes.attribute_multiplier = 2.5;
		attributes.variants = { 0, 1 };
	}
};


// for later

class tanks {
public:

private:

};

class aerial_bombers {
public:

private:

};

#pragma once

#include <iostream>
#include <fstream>
#include <map>
#include <unordered_map>
#include <string>
#include <algorithm>

class tower_behaviour {
public:
	int toweraddress;
	bool checkenemywithinradius = true;
	bool has_target = false;
	bool is_enabled = true;
	float tower_radius = 0.0;

private:

};

class enemy_behaviour {
public:
	int enemyaddress;
	bool checkenemycollisionwithcastle = false;
	bool is_stunned = false;
	float enemy_sprite_collision_axis = 0.0;

private:

};

class projectile_behaviour {
public:
	int projectileid;
	bool checkenemycollision;

private:

};

class castle_behaviour {
public:
	bool checkcastledefensesdown;
	bool checkcastledestroyed;
	bool iscastleunderattack = false;

private:

};

class game_mechanics {
public:
	bool is_wave_active = false;
	bool is_paused = false;
	bool is_game_over = false;
private:

};

class path_behaviour {
public:
	bool is_following_path = false;
	bool is_blocked = false;
	bool has_reached_destination = false;
private:

};

class wave_behaviour {
public:
	bool is_wave_active = false;
	bool is_spawning_enemies = false;
	bool is_waiting_between_waves = false;

private:

};

class status_effect_behaviour {
public:
	bool is_active = false;
	bool can_stack = false;
	bool refreshes_duration = true;

private:

};


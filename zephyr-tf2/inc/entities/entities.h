#pragma once

#include "../../inc/link.h"
#include <map>

enum class e_ent_group
{
	players,

	buildings,
	sentries,
	dispensers,
	teleporters,

	local_sticky,
	enemy_sticky,
};

class c_entities
{
public:
	c_entity* local_player = nullptr;
	c_weapon* local_weapon = nullptr;
	std::vector<c_entity*> entities;

	void get_local();
	void update();

	const std::vector<c_entity*>& get_group(e_ent_group group) { return groups[group]; }

	auto begin() { return entities.begin(); }
	auto end() { return entities.end(); }

private:
	std::map<e_ent_group, std::vector<c_entity*>> groups;
};

singleton(g_entities, c_entities);
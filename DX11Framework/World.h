#pragma once
#include <cstdint>
#include <memory>
#include "Entity.h"
#include "Component.h"
#include "ECS.h"

class World {
private:
	std::vector<Entity> Entities;
	std::vector<std::unique_ptr<IComponentPool>> ComponentPools;
	// TODO: store vector for systems too
public:
	World();

	// Entities
	void SpawnEntity(); // Get an available entity index from the allocator's list of free indexes
	void DespawnEntity(Entity e); // Set alive to false and increment generation number
	bool GetAlive(Entity e); // Check if entity is alive

	// Components
	template<typename T>
	void AddComponent(Entity e, T component); 
	template<typename T>
	void GetComponent(Entity e, T component);
	template<typename T>
	void RemoveComponent(Entity e, T component);
	void QueryComponents(Entity e);
};
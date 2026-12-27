#pragma once
#include <cstdint>
#include <memory>
#include <vector>
#include "Entity.h"
#include "Component.h"
#include "ECS.h"

class World {
private:
	std::vector<Entity> entities;
	EntityAllocator entityAllocator;
	std::vector<std::unique_ptr<IComponentPool>> componentPools;
	// TODO: store vector for systems too
public:
	World();

	// Entities
	// Get an available entity index from the allocator's list of free indexes
	void SpawnEntity() {
		Entity e = entityAllocator.Allocate();
		entities.emplace_back(e);
	}; 
	// Set alive to false and increment generation number
	void DespawnEntity(Entity e);
	// Check if entity is alive
	bool GetAlive(Entity e); 

	// Components
	template<typename T>
	void AddComponent(Entity e, T component); 
	template<typename T>
	void GetComponent(Entity e, T component);
	template<typename T>
	void RemoveComponent(Entity e, T component);
	void QueryComponents(Entity e);
};
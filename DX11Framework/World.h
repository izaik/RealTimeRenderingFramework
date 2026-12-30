#pragma once
#include <cstdint>
#include <memory>
#include <vector>
#include "Entity.h"
#include "Component.h"
#include "ComponentPool.h"

class World {
private:
	EntityAllocator entityAllocator;
	std::vector<std::unique_ptr<IComponentPool>> componentPools;
	// TODO: store vector for systems too
public:
	// Entities
	// Get an available entity index from the allocator's list of free indexes
	void SpawnEntity() {
		entityAllocator.Allocate();
	}
	// Use allocator free method and remove components
	void DespawnEntity(Entity e) {
		if (!entityAllocator.IsAlive(e)) { return; }

		// Cleanup components
		for (const auto& pool : componentPools) {
			if (pool) {
				pool->RemoveEntity(e.index);
			}
		}

		entityAllocator.Free(e);
	}

	// Components
	template<typename T>
	void AddComponent(Entity e, T component); 
	template<typename T>
	void GetComponent(Entity e, T component);
	template<typename T>
	void RemoveComponent(Entity e, T component);
	void QueryComponents(Entity e);
};
#pragma once
#include <cstdint>
#include <cstddef>
#include <cassert>
#include <memory>
#include <vector>
#include "Entity.h"
#include "Component.h"
#include "ComponentPool.h"

/* Creates a persistent counter across calls.
Used for getting component index. */
static std::size_t NextComponentIndex() {
	static std::size_t counter = 0;
	return counter++;
}

/* Gets the index of a Component.
If it does not exist, creates a new one using NextComponentIndex. */
template <typename T>
std::size_t GetComponentIndex() {
	// Strips away const, volatile, &/&& so Component and const Component& share the same index
	using CleanT = std::remove_cvref_t<T>; 

	static const std::size_t index = NextComponentIndex();
	return index;
}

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

	// ComponentPools
	template <typename T>
	ComponentPool<T>* GetPool() {
		const std::size_t index = GetComponentIndex<T>();

		// Check if pool exists.
		if (index >= componentPools.size()) { return nullptr; }

		return static_cast<ComponentPool<T>*>(componentPools[index].get());
	}

	template <typename T>
	const ComponentPool<T>* GetPool() const {
		const std::size_t index = GetComponentIndex<T>();
		if (index >= componentPools.size()) { return nullptr; }

		return static_cast<const ComponentPool<T>*>(componentPools[index].get());
	}



	// Components
	template<typename T>
	void AddComponent(Entity e, T component); 
	template<typename T>
	void GetComponent(Entity e, T component);
	template<typename T>
	void RemoveComponent(Entity e, T component);
	void QueryComponents(Entity e);


	// TODO: Systems
	// TODO: void AddSystem
	// TODO: void RemoveSystem
	// TODO: void RunSystem
};
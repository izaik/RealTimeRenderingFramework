#pragma once
#include <cstdint>

using EntityIndex = std::uint32_t;
using EntityGen = std::uint32_t;

// Sentinel values
inline constexpr EntityIndex INVALID_ENTITY_INDEX = 0; 
inline constexpr EntityGen   INVALID_ENTITY_GEN = 0;
inline constexpr EntityGen   INITIAL_ENTITY_GEN = 1;

struct Entity {
	std::uint32_t index = INVALID_ENTITY_INDEX;
	std::uint32_t generation = INVALID_ENTITY_GEN;

	constexpr bool IsNull() const noexcept { return index == INVALID_ENTITY_INDEX; }
	// Tell compiler how to handle == for custom struct.
	bool operator==(const Entity&) const = default; 
};

struct Slot {
	std::uint32_t generation;
	bool isAlive;
};

struct EntityAllocator {
	/* The index of this is aligned with the indexes of entities.
	Contains the generation and a bool to determine whether it is currently in use.*/
	std::vector<Slot> slots;

	// List of free indexes.
	std::vector<uint32_t> freeList;

	EntityAllocator() {
		// Prepopulate with invalid sentinel value
		slots.emplace_back(INVALID_ENTITY_GEN, false);
	}

	/* TODO: Clears freeList and slots and reseeds slot 0 */
	void Reset(); 

	/* Hands out index and generation.
	If available it recycles an unused index, if not it creates a new index. */
	Entity Allocate() {
		// If the list of free indexes is not empty get one from the back
		if (!freeList.empty()) {
			EntityIndex index = freeList.back();
			freeList.pop_back();

			EntityGen gen = slots[index].generation;
			slots[index].isAlive = true;

			Entity e = { index, gen };
			return e;
		}
		// If there are no free indexes get the size of the slots vector (all current entities) and use that as the index
		else {
			EntityIndex index = static_cast<EntityIndex>(slots.size());
			EntityGen gen = INITIAL_ENTITY_GEN;

			slots.emplace_back(gen, true);

			
		}
	}
};
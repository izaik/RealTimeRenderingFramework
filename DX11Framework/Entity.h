#pragma once
#include <cstdint>
#include <cassert>

using EntityIndex = std::uint32_t;
using EntityGen = std::uint32_t;

// Sentinel values
inline constexpr EntityIndex INVALID_ENTITY_INDEX = 0; 
inline constexpr EntityGen   INVALID_ENTITY_GEN = 0;
inline constexpr EntityGen   INITIAL_ENTITY_GEN = 1;

struct Entity {
	std::uint32_t index		 = INVALID_ENTITY_INDEX;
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
		Reset();
	}

	// Clears freeList and slots and reseeds slot 0.
	void Reset() {
		slots.clear();
		freeList.clear();
		// Reseed with sentinel value
		slots.emplace_back(INVALID_ENTITY_GEN, false);
	}

	/* Hands out index and generation.
	If available it recycles an unused index, if not it creates a new index. */
	void Allocate() {
		// If the list of free indexes is not empty get one from the back
		if (!freeList.empty()) {
			EntityIndex index = freeList.back();
			freeList.pop_back();

			EntityGen gen = slots[index].generation;
			slots[index].isAlive = true;

			Entity e = { index, gen };
		}
		/* If there are no free indexes get the size of the slots vector(all current entities) 
		and use that as the index */
		else {
			EntityIndex index = static_cast<EntityIndex>(slots.size());
			EntityGen gen = INITIAL_ENTITY_GEN;

			slots.emplace_back(gen, true);
		}
	}

	// Increment generation and add entity index to list of free indexes. 
	void Free(Entity e) {
		// Guard against freeing invalid slot
		assert(e.index != INVALID_ENTITY_INDEX && e.index < slots.size());
		if (e.index == INVALID_ENTITY_INDEX || e.index >= slots.size()) { return; }

		// Guard against free being called twice on same Entity and stale generations
		Slot& slot = slots[e.index];
		if (!slot.isAlive || slot.generation != e.generation) { return; }

		// Guard against wrap around of generation (probably unlikely)
		EntityGen next = static_cast<EntityGen>(slot.generation + 1);
		if (next == INVALID_ENTITY_GEN) {
			next = 1;
		}

		slot.generation = next;
		slot.isAlive = false;

		freeList.emplace_back(e.index);
	}

	bool IsAlive(Entity e) {
		Slot& slot = slots[e.index];
		
		return slot.isAlive;
	}
};
#pragma once
#include <cstdint>

using EntityIndex = std::uint32_t;
using EntityGen = std::uint32_t;

struct Entity {
	std::uint32_t index;
	std::uint32_t generation;

	bool operator==(const Entity&) const = default; //tell compiler how to handle == for custom struct
};

struct Slot {
	std::uint32_t generation;
	bool isAlive;
};

struct EntityAllocator {
	std::vector<Slot> slots;
	std::vector<uint32_t> freeList;
};
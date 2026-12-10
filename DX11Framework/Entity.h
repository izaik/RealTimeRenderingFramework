#pragma once
#include <cstdint>
#include "Scene.h"

struct Entity {
	std::uint32_t index;
	std::uint32_t generation;

	bool operator==(const Entity&) const = default; //tell compiler how to handle == for custom struct
};
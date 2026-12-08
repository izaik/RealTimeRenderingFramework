#pragma once
#include <stdint.h>
#include <unordered_map>
#include "Component.h"

class Entity {
private:
	unsigned int ID;
	std::unordered_map<int, Component> components;

public:
	template<typename T = Component, typename... TArgs>
	void AddComponent(T);
};
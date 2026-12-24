#pragma once
#include <cstdint>
#include <vector>
#include <cassert>
#include <typeinfo>

#include "Entity.h"

class IComponentPool {
public:
	virtual ~IComponentPool() = default;

	// Delete an entities components without knowing the type
	virtual void RemoveEntity(EntityIndex entity) = 0;
};

template<typename T>
class ComponentPool : public IComponentPool {
private:
	// Array of components - dense
	std::vector<T> denseData;

	// Maps denseComponents to EntityIndex - dense
	std::vector<EntityIndex> denseToEntity;

	// Maps EntityIndex to denseComponents - sparse
	std::vector<std::size_t> entityToDense;

	// Sentinel value to signify invalid entity
	static constexpr std::size_t INVALID_INDEX = static_cast<std::size_t>(-1);

public:
	bool Has(EntityIndex entity) const {
		return entity < entityToDense.size() && entityToDense[entity] != INVALID_INDEX;
	}

	T& Add(EntityIndex entity, T component) {
		if (Has(entity)) {
			return denseData[entityToDense[entity]];
		}

		if (entity >= entityToDense.size()) {
			// Resize vector and put default invalid value in there
			entityToDense.resize(entity + 1, INVALID_INDEX); 
		}

		// Add component to the end of dense array
		entityToDense[entity] = denseData.size();
		denseToEntity.push_back(entity);
		denseData.push_back(std::move(component));

		return denseData.back();
	}

	T& Get(EntityIndex entity) {
		assert(Has(entity) && "Entity does not have this component");
		return denseData[entityToDense[entity]];
	}

	void RemoveEntity(EntityIndex entity) override {
		if (!Has(entity)) return;

		// Swap and pop to keep denseComponents tightly packed
		std::size_t indexToRemove = entityToDense[entity];
		std::size_t lastIndex = denseData.size() - 1;
		EntityIndex lastEntity = denseToEntity[lastIndex];

		// Move the last element in the removed slot
		denseData[indexToRemove] = std::move(denseData[lastIndex]);
		denseToEntity[indexToRemove] = lastEntity;
		entityToDense[lastEntity] = indexToRemove;

		// Clean up the back and invalidate the removed entity
		denseData.pop_back();
		denseToEntity.pop_back();
		entityToDense[entity] = INVALID_INDEX;
	}

	// Exposes the raw packed array so systems can iterate over it rapidly
	std::vector<T>& data() { return denseData; }
	const std::vector<EntityIndex>& entities() const { return denseToEntity; }
};
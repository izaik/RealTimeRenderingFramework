#pragma once
#include <cstdint>
#include <vector>
#include <cassert>
#include <typeinfo>

#include "Entity.h"

class IComponentPool {
public:
	virtual ~IComponentPool() = default;

	// Delete an entities components without knowing the type.
	virtual void RemoveEntity(EntityIndex index) = 0;
	virtual void Clear() = 0;
};

template<typename T>
class ComponentPool : public IComponentPool {
private:
	// Sentinel value to signify invalid component index for entityToDense.
	static constexpr std::size_t INVALID_COMPONENT_INDEX = static_cast<std::size_t>(-1);

	// Densely packed vector of components.
	std::vector<T> denseComponents;

	/* Dense vector of Entity indexes.
	The index of this vector is aligned with the indexes of the elements in the components vector.*/ 
	std::vector<EntityIndex> denseToEntity;

	/* Sparse map containing component indexes.
	The entity indexes are aligned with the index of this vector. */ 
	std::vector<std::size_t> entityToDense;

public:
	// Checks if an entity has this component and if it is a valid entity.
	bool Has(EntityIndex index) const {
		return index != INVALID_ENTITY_INDEX &&
			   index < entityToDense.size()  &&
			   entityToDense[index] !=	INVALID_COMPONENT_INDEX;
	}

	// Adds a component to an entity. Returns the component if it already has it.
	T& Add(EntityIndex index, T component) {
		assert(index != INVALID_ENTITY_INDEX && "Cannot attach component to sentinel entity.")

		if (Has(index)) {
			return denseComponents[entityToDense[index]];
		}

		if (index >= entityToDense.size()) {
			// Resize vector and put default invalid value in there
			entityToDense.resize(static_cast<std::size_t>(index) + 1, INVALID_COMPONENT_INDEX);
		}

		// Add component to the end of dense vectors
		denseComponents.push_back(std::move(component));
		denseToEntity.push_back(index);
		// Change value in sparse entity index vector to point to newly added component
		entityToDense[index] = denseComponents.size();
		
		return denseComponents.back();
	}

	T& Get(EntityIndex index) {
		assert(Has(index) && "Entity does not have this component");
		return denseComponents[entityToDense[index]];
	}

	void RemoveEntity(EntityIndex index) override {
		assert(index != INVALID_ENTITY_INDEX && "Cannot remove sentinel entity.");
		if (!Has(index)) return;

		// Swap and pop to keep denseComponents tightly packed
		const std::size_t indexToRemove = entityToDense[index];
		const std::size_t lastIndex = denseComponents.size() - 1;
		const EntityIndex lastEntity = denseToEntity[lastIndex];

		// Move the last element in the removed slot
		denseComponents[indexToRemove] = std::move(denseComponents[lastIndex]);
		denseToEntity[indexToRemove] = lastEntity;
		entityToDense[lastEntity] = indexToRemove;

		// Clean up the back and invalidate the removed entity
		denseComponents.pop_back();
		denseToEntity.pop_back();
		entityToDense[index] = INVALID_COMPONENT_INDEX;
	}

	void Clear() override {
		denseComponents.clear();
		denseToEntity.clear();
		entityToDense.clear();
	}

	// Exposes the raw packed array so systems can iterate over it rapidly
	std::vector<T>& data() { return denseComponents; }
	const std::vector<EntityIndex>& entities() const { return denseToEntity; }
};
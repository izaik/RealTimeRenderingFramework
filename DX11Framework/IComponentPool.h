#pragma once
#include <cstdint>
#include <vector>
#include <cassert>

using EntityIndex = std::uint32_t; //make sure this is same type as id in Entity.h

class IComponentPool {
public:
	virtual ~IComponentPool() = default;

	// delete an entities components without knowing the type
	virtual void RemoveEntity(EntityIndex entity) = 0;
};

template<typename T>
class ComponentPool : public IComponentPool {
private:
	// dense array of components
	std::vector<T> denseComponents;

	// maps denseComponents to EntityIndex
	std::vector<EntityIndex> denseToEntity;

	// maps EntityIndex to denseComponents
	std::vector<std::size_t> entityToDense;

	// sentinel value to signify invalid entity
	static constexpr std::size_t INVALID_INDEX = static_cast<std::size_t>(-1);

public:
	bool has(EntityIndex entity) const {
		return entity = entityToDense.size()) {
			entityToDense.resize(entity + 1, INVALID_INDEX);
		}

		// Add component to the end of the packed array
		entityToDense[entity] = denseData.size();
		denseToEntity.push_back(entity);
		denseData.push_back(std::move(component));

		return denseData.back();
	}

	T& get(EntityIndex entity) {
		assert(has(entity) && "Entity does not have this component");
		return denseComponents[entityToDense[entity]];
	}

	void removeEntity(EntityIndex entity) override {
		if (!has(entity)) return;

		// swap and pop to keep denseComponents tightly packed
		std::size_t indexToRemove = entityToDense[entity];
		std::size_t lastIndex = denseData.size() - 1;
		EntityIndex lastEntity = denseToEntity[lastIndex];

		// move the last element in the removed slot
		denseComponents[indexToRemove] = std::move(denseComponents[lastIndex]);
		denseToEntity[indexToRemove] = lastEntity;
		entityToDense[lastEntity] = indexToRemove;

		// clean up the back and invalidate the removed entity
		denseComponents.pop_back();
		denseToEntity.pop_back();
		entityToDense[entity] = INVALID_INDEX;
	}

	// exposes the raw packed array so Systems can iterate over it rapidly
	std::vector<T>& data() { return denseData; }
	const std::vector<EntityIndex>& entities() const { return denseToEntity; }
};
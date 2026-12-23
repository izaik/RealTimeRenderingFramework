#pragma once
#include <cstdint>
#include <vector>
#include <cassert>
#include <typeinfo>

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
	// dense array of components - dense
	std::vector<T> denseData;

	// maps denseComponents to EntityIndex - dense
	std::vector<EntityIndex> denseToEntity;

	// maps EntityIndex to denseComponents - sparse
	std::vector<std::size_t> entityToDense;

	// sentinel value to signify invalid entity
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
			// resize vector and put default invalid value in there
			entityToDense.resize(entity + 1, INVALID_INDEX); 
		}

		// add component to the end of dense array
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

		// swap and pop to keep denseComponents tightly packed
		std::size_t indexToRemove = entityToDense[entity];
		std::size_t lastIndex = denseData.size() - 1;
		EntityIndex lastEntity = denseToEntity[lastIndex];

		// move the last element in the removed slot
		denseData[indexToRemove] = std::move(denseData[lastIndex]);
		denseToEntity[indexToRemove] = lastEntity;
		entityToDense[lastEntity] = indexToRemove;

		// clean up the back and invalidate the removed entity
		denseData.pop_back();
		denseToEntity.pop_back();
		entityToDense[entity] = INVALID_INDEX;
	}

	// exposes the raw packed array so systems can iterate over it rapidly
	std::vector<T>& data() { return denseData; }
	const std::vector<EntityIndex>& entities() const { return denseToEntity; }
};
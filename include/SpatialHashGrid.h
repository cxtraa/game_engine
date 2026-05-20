#pragma once

#include "Collider.h"
#include "AABB.h"
#include "Object.h"

#include <vector>
#include <unordered_map>
#include <unordered_set>

struct ivec3Hash {
	size_t operator()(const glm::ivec3& v) const noexcept {
		size_t h1 = std::hash<int>{}(v.x);
		size_t h2 = std::hash<int>{}(v.y);
		size_t h3 = std::hash<int>{}(v.z);

		return h1 ^ (h2 << 1) ^ (h3 << 2);
	}
};

class SpatialHashGrid {
private:
	float cellSize{};
	void add(Collider* col); // Add a collider to the map
	void clear(); // Clear the hashmap
	glm::ivec3 cellCoord(glm::vec3 pos) const;
	std::unordered_map<glm::ivec3, std::vector<Collider*>, ivec3Hash> posToColliders{};
public:
	void update(const std::unordered_map<std::string, Object>& objectMap); // Update all the colliders. (Call once per frame)
	std::vector<Collider*> possibleCollisions(Collider* obj) const;

	SpatialHashGrid(float cellSize);
};
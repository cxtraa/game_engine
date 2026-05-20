
#include "SpatialHashGrid.h"
#include "Object.h"

#include <unordered_set>

SpatialHashGrid::SpatialHashGrid(float cellSize) : cellSize(cellSize) {}

glm::ivec3 SpatialHashGrid::cellCoord(glm::vec3 pos) const {
	return glm::ivec3(glm::floor(pos / cellSize));
}

void SpatialHashGrid::add(Collider* col) {
	AABB aabb{ AABB::fromCollider(col) };
	glm::ivec3 minCell{ cellCoord(aabb.min) };
	glm::ivec3 maxCell{ cellCoord(aabb.max) };
	for (int i = minCell.x; i <= maxCell.x; ++i)
		for (int j = minCell.y; j <= maxCell.y; ++j)
			for (int k = minCell.z; k <= maxCell.z; ++k)
				posToColliders[glm::ivec3{ i,j,k }].push_back(col);
}

void SpatialHashGrid::clear() {
	posToColliders.clear();
}

void SpatialHashGrid::update(const std::unordered_map<std::string, Object>& objectMap) {
	clear();
	for (auto& [id, obj] : objectMap) {
		Collider* col{ const_cast<Object&>(obj).get<Collider>() };
		if (col != nullptr && obj.isDynamic())
			add(col);
	}
}

std::vector<Collider*> SpatialHashGrid::possibleCollisions(Collider* obj) const {
	std::unordered_set<Collider*> seen{};
	std::vector<Collider*> result{};
	AABB aabb{ AABB::fromCollider(obj) };
	glm::ivec3 minCell{ cellCoord(aabb.min) };
	glm::ivec3 maxCell{ cellCoord(aabb.max) };
	for (int i{ minCell.x }; i <= maxCell.x; ++i) {
		for (int j{ minCell.y }; j <= maxCell.y; ++j) {
			for (int k{ minCell.z }; k <= maxCell.z; ++k) {
				glm::ivec3 cell{ i, j, k };
				auto it{ posToColliders.find(cell) };
				if (it != posToColliders.end()) {
					const std::vector<Collider*>& collidersInCell{ it->second };
					for (Collider* collider : collidersInCell) {
						if (seen.find(collider) == seen.end() && collider != obj)
							result.push_back(collider);
					}
				}
			}
		}
	}
	return result;
}
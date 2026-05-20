#pragma once

#include <glm/glm.hpp>

struct CollisionInfo {
	bool isCollision{ false };
	glm::vec3 normal{};
	float penetration{ 0.0f };
};
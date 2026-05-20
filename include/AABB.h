#pragma once

#include "CapsuleCollider.h"
#include "BoxCollider.h"
#include "SphereCollider.h"

struct AABB {
	glm::vec3 min{};
	glm::vec3 max{};
	glm::vec3 centre() const {
		return 0.5f * (min + max);
	}
	Collider* collider{}; // For leaf nodes

	static bool intersects(const AABB& aabb1, const AABB& aabb2);
	static AABB fromCollider(Collider* collider);
	static AABB fromCapsule(const CapsuleCollider& cap);
	static AABB fromSphere(const SphereCollider& sph);
	static AABB fromBox(const BoxCollider& box);
};
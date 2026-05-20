
#include "AABB.h"

AABB AABB::fromCapsule(const CapsuleCollider& cap) {
	AABB aabb{};
	aabb.min = glm::min(cap.P(), cap.Q()) - glm::vec3(cap.radius());
	aabb.max = glm::max(cap.P(), cap.Q()) + glm::vec3(cap.radius());
	return aabb;
}

AABB AABB::fromSphere(const SphereCollider& sph) {
	AABB aabb{};
	aabb.min = sph.centre() - glm::vec3(sph.radius());
	aabb.max = sph.centre() + glm::vec3(sph.radius());
	return aabb;
}

AABB AABB::fromBox(const BoxCollider& box) {
	AABB aabb{};
	glm::vec3 min{ std::numeric_limits<float>::infinity() };
	glm::vec3 max{ -std::numeric_limits<float>::infinity() };
	for (glm::vec3 v : box.vertices()) {
		min = glm::min(min, v);
		max = glm::max(max, v);
	}
	aabb.min = min;
	aabb.max = max;
	return aabb;
}

AABB AABB::fromCollider(Collider* collider) {
	AABB aabb{};
	if (CapsuleCollider* cap = dynamic_cast<CapsuleCollider*>(collider)) {
		aabb = fromCapsule(*cap);
	}
	else if (SphereCollider* sph = dynamic_cast<SphereCollider*>(collider)) {
		aabb = fromSphere(*sph);
	}
	else if (BoxCollider* box = dynamic_cast<BoxCollider*>(collider)) {
		aabb = fromBox(*box);
	}
	aabb.collider = collider;
	return aabb;
}

bool AABB::intersects(const AABB& aabb1, const AABB& aabb2) {
	return (
		std::max(aabb1.min.x, aabb2.min.x) <= std::min(aabb1.max.x, aabb2.max.x) &&
		std::max(aabb1.min.y, aabb2.min.y) <= std::min(aabb1.max.y, aabb2.max.y) &&
		std::max(aabb1.min.z, aabb2.min.z) <= std::min(aabb1.max.z, aabb2.max.z)
	);
}
#pragma once

#include "Component.h"
#include "CollisionInfo.h"

#include <functional>

class BoxCollider;
class SphereCollider;
class CapsuleCollider;

class Collider : public Component {
public:
	using CollisionCallback = std::function<void(Collider* other)>;
private:
	CollisionCallback onCollision{};
public:
	virtual ~Collider() = default;

	virtual glm::vec3 centre() const = 0;
	virtual CollisionInfo collidesWith(const Collider& col) const = 0;
	virtual CollisionInfo collidesWithBox(const BoxCollider& box) const = 0;
	virtual CollisionInfo collidesWithSphere(const SphereCollider& sphere) const = 0;
	virtual CollisionInfo collidesWithCapsule(const CapsuleCollider& cap) const = 0;

	void setCollisionCallback(CollisionCallback callback) {
		onCollision = callback;
	}

	void triggerCollision(Collider* other) {
		if (onCollision) {
			onCollision(other);
		}
	}
};
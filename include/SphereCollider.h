#pragma once

#include "Component.h"
#include "Transform.h"
#include "Collider.h"
#include <glm/glm.hpp>

class SphereCollider : public Collider {
private:
	float _lRadius{};
	Transform _transform{};
public:
	SphereCollider(float radius, const Transform& transform={});
	glm::vec3 centre() const override;
	float radius() const;

	void update(float deltaTime) override;
	void draw(Renderer& renderer) override;

	CollisionInfo collidesWith(const Collider& col) const override;
	CollisionInfo collidesWithBox(const BoxCollider& box) const override;
	CollisionInfo collidesWithSphere(const SphereCollider& sphere) const override;
	CollisionInfo collidesWithCapsule(const CapsuleCollider& cap) const override;
};
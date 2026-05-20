#pragma once

#include "Component.h"
#include "Transform.h"
#include "Collider.h"
#include "CollisionInfo.h"

class CapsuleCollider : public Collider {
private:
	float _lRadius{};
	float _lHeight{};
	Transform transform{};
public:
	float radius() const;
	float height() const;
	glm::vec3 centre() const override;
	glm::vec3 P() const;
	glm::vec3 Q() const;

	CapsuleCollider(float radius, float height, const Transform& transform={});
	void update(float deltaTime) override;
	void draw(Renderer& renderer) override;

	CollisionInfo collidesWith(const Collider& col) const override;
	CollisionInfo collidesWithBox(const BoxCollider& box) const override;
	CollisionInfo collidesWithSphere(const SphereCollider& sphere) const override;
	CollisionInfo collidesWithCapsule(const CapsuleCollider& cap) const override;
};
#pragma once

#include <array>
#include <glm/glm.hpp>
#include "Component.h"
#include "Transform.h"
#include "Collider.h"

class BoxCollider : public Collider {
public:
	using Vertices = std::array<glm::vec3, 8>;
private:
	float l_x{};
	float l_y{};
	float l_z{};
	Vertices _localVertices{};
	Transform _transform{};
public:
	BoxCollider(float l_x, float l_y, float l_z, const Transform& t = {});

	void draw(Renderer& renderer) override;
	void update(float deltaTime) override;

	Vertices vertices() const;
	glm::vec3 centre() const override;
	
	CollisionInfo collidesWith(const Collider& col) const override;
	CollisionInfo collidesWithBox(const BoxCollider& box) const override;
	CollisionInfo collidesWithSphere(const SphereCollider& sphere) const override;
	CollisionInfo collidesWithCapsule(const CapsuleCollider& cap) const override;
};
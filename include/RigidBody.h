#pragma once

#include "Component.h"
#include "CollisionInfo.h"
#include <glm/glm.hpp>
#include <glm/ext.hpp>

class RigidBody : public Component {
private:
	glm::vec3 _velocity{};
	glm::vec3 _force{};
	float _mass{};
	bool _isGrounded{ false };
public:
	RigidBody(float mass=1.0f) : _mass(mass) {}

	bool isGrounded() const { return _isGrounded; }
	void setGrounded(bool isGrounded) { _isGrounded = isGrounded;  }
	bool isMoving() const { return glm::length2(_velocity) > 0.0001f; }
	glm::vec3 force() const { return _force; }
	float mass() const { return _mass; }
	glm::vec3 velocity() const { return _velocity; }
	void setVelocity(glm::vec3 v) { _velocity = v; }

	void applyForce(glm::vec3 f);
	void clearForces();
	void applyImpulse(glm::vec3 impulse);
	void clearVelocity();
	void onCollision(CollisionInfo info);
	void update(float deltaTime) override;
};
#include "RigidBody.h"
#include "Object.h"

void RigidBody::applyForce(glm::vec3 f) {
	_force += f;
}

void RigidBody::clearForces() {
	_force = glm::vec3{ 0.0f };
}

void RigidBody::applyImpulse(glm::vec3 impulse) {
	if (mass() <= 0.0f) return;
	_velocity += impulse / mass();
}

void RigidBody::clearVelocity() {
	_velocity = glm::vec3{ 0.0f };
}

void RigidBody::onCollision(CollisionInfo info) {
	if (std::abs(info.normal.x) > 0.5f) _velocity.x = 0.0f;
	if (std::abs(info.normal.y) > 0.5f) _velocity.y = 0.0f;
	if (std::abs(info.normal.z) > 0.5f) _velocity.z = 0.0f;
	if (glm::dot(info.normal, C::Vec::unitZ) > 0.5f) {
		_isGrounded = true;
	}
}

void RigidBody::update(float dt) {
	if (mass() <= 0.0f) return;
	glm::vec3 acceleration{ force() / mass() };
	_velocity += acceleration * dt;
	owner->move(velocity() * dt);
	clearForces();
}
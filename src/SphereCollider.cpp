
#include "SphereCollider.h"
#include "Object.h"
#include "CollisionManager.h"
#include "DebugRenderer.h"
#include <iostream>

SphereCollider::SphereCollider(float radius, const Transform& transform) :
	_lRadius(radius),
	_transform(transform)
{}

glm::vec3 SphereCollider::centre() const {
	return glm::vec3(owner->transform().matrix() * _transform.matrix() * glm::vec4(0.0f, 0.0f, 0.0f, 1.0f));
}

float SphereCollider::radius() const {
	return _lRadius;
}

void SphereCollider::update(float dt) {
	
}

void SphereCollider::draw(Renderer& renderer) {
	DebugRenderer::circleXY(radius(), centre());
	DebugRenderer::circleXZ(radius(), centre());
	DebugRenderer::circleYZ(radius(), centre());
}

CollisionInfo SphereCollider::collidesWith(const Collider& col) const {
	return col.collidesWithSphere(*this);
}

CollisionInfo SphereCollider::collidesWithBox(const BoxCollider& box) const {
	return CollisionManager::isCollision(*this, box);
}

CollisionInfo SphereCollider::collidesWithSphere(const SphereCollider& sphere) const {
	return CollisionManager::isCollision(*this, sphere);
}

CollisionInfo SphereCollider::collidesWithCapsule(const CapsuleCollider& cap) const {
	return CollisionManager::isCollision(*this, cap);
}
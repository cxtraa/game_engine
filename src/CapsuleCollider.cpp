
#include "CapsuleCollider.h"
#include "Object.h"
#include "CollisionManager.h"
#include "Collider.h"
#include "DebugRenderer.h"

CapsuleCollider::CapsuleCollider(float radius, float height, const Transform& transform) :
	_lRadius(radius),
	_lHeight(height),
	transform(transform)
{}

float CapsuleCollider::radius() const {
	return _lRadius;
}

float CapsuleCollider::height() const {
	return glm::distance(P(), Q());
}

glm::vec3 CapsuleCollider::centre() const {
	return (P() + Q()) / 2;
}

glm::vec3 CapsuleCollider::P() const {
	glm::vec3 localP{ 0.0f, 0.0f, -_lHeight / 2 };
	return glm::vec3(owner->transform().matrix() * transform.matrix() * glm::vec4(localP, 1.0f));
}

glm::vec3 CapsuleCollider::Q() const {
	glm::vec3 localQ{ 0.0f, 0.0f, _lHeight / 2 };
	return glm::vec3(owner->transform().matrix() * transform.matrix() * glm::vec4(localQ, 1.0f));
}

void CapsuleCollider::update(float dt) {

}

void CapsuleCollider::draw(Renderer& renderer) {
	glm::vec3 p{ P() };
	glm::vec3 q{ Q() };
	float r{ radius() };

	DebugRenderer::circleXY(r, p);
	DebugRenderer::circleXZ(r, p);
	DebugRenderer::circleYZ(r, p);

	glm::vec3 b1{ q - p };
	glm::vec3 b2{};
	if (std::fabs(b1.y) > std::fabs(b1.z))
		b2 = glm::vec3{ b1.y, -b1.x, 0.0f };
	else if (std::fabs(b1.z) > std::fabs(b1.x))
		b2 = glm::vec3{ b1.z, 0.0f, -b1.x };

	glm::vec3 b3{ glm::cross(b1, b2) };
	b1 = glm::normalize(b1);
	b2 = glm::normalize(b2);
	b3 = glm::normalize(b3);

	DebugRenderer::line(p + r * b2, q + r * b2, C::Debug::wireframeColor);
	DebugRenderer::line(p - r * b2, q - r * b2, C::Debug::wireframeColor);
	DebugRenderer::line(p + r * b3, q + r * b3, C::Debug::wireframeColor);
	DebugRenderer::line(p - r * b3, q - r * b3, C::Debug::wireframeColor);

	DebugRenderer::circleXY(r, q);
	DebugRenderer::circleXZ(r, q);
	DebugRenderer::circleYZ(r, q);
}

CollisionInfo CapsuleCollider::collidesWith(const Collider& col) const {
	return col.collidesWithCapsule(*this);
}

CollisionInfo CapsuleCollider::collidesWithBox(const BoxCollider& box) const {
	return CollisionManager::isCollision(*this, box);
}

CollisionInfo CapsuleCollider::collidesWithSphere(const SphereCollider& sphere) const {
	return CollisionManager::isCollision(*this, sphere);
}

CollisionInfo CapsuleCollider::collidesWithCapsule(const CapsuleCollider& cap) const {
	return CollisionManager::isCollision(*this, cap);
}
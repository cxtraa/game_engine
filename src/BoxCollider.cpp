
#include <iostream>
#include "BoxCollider.h"
#include "Object.h"
#include "CollisionManager.h"
#include "DebugRenderer.h"

BoxCollider::BoxCollider(float l_x, float l_y, float l_z, const Transform& transform) :
	_transform(transform)
{
	_localVertices[0] = glm::vec3{ 0  , 0  , 0   };
	_localVertices[1] = glm::vec3{ l_x, 0  , 0   };
	_localVertices[2] = glm::vec3{ 0  , l_y, 0   };
	_localVertices[3] = glm::vec3{ l_x, l_y, 0   };
	_localVertices[4] = glm::vec3{ 0  , 0  , l_z };
	_localVertices[5] = glm::vec3{ l_x, 0  , l_z };
	_localVertices[6] = glm::vec3{ 0  , l_y, l_z };
	_localVertices[7] = glm::vec3{ l_x, l_y, l_z };
	glm::vec3 half{ l_x / 2, l_y / 2, l_z / 2 };
	for (int i{ 0 }; i < 8; i++)
		_localVertices[i] -= half;
}

glm::vec3 BoxCollider::centre() const {
	Vertices v{ vertices() };
	return { (v[7] + v[0]) / 2.0f };
}

BoxCollider::Vertices BoxCollider::vertices() const {
	Vertices _vertices{};
	glm::mat4 boxMatrix{ _transform.matrix() };
	glm::mat4 ownerMatrix{ owner->transform().matrix()};
	for (std::size_t i{ 0 }; i < 8; ++i) {
		_vertices[i] = glm::vec3( ownerMatrix * boxMatrix * glm::vec4(_localVertices[i], 1.0f) );
	}
	return _vertices;
}

void BoxCollider::update(float dt) {
	
}

void BoxCollider::draw(Renderer& renderer) {
	Vertices p{ vertices() };
	DebugRenderer::line(p[0], p[1], C::Debug::wireframeColor);
	DebugRenderer::line(p[0], p[2], C::Debug::wireframeColor);
	DebugRenderer::line(p[1], p[3], C::Debug::wireframeColor);
	DebugRenderer::line(p[2], p[3], C::Debug::wireframeColor);

	DebugRenderer::line(p[0], p[4], C::Debug::wireframeColor);
	DebugRenderer::line(p[1], p[5], C::Debug::wireframeColor);
	DebugRenderer::line(p[2], p[6], C::Debug::wireframeColor);
	DebugRenderer::line(p[3], p[7], C::Debug::wireframeColor);

	DebugRenderer::line(p[4], p[5], C::Debug::wireframeColor);
	DebugRenderer::line(p[4], p[6], C::Debug::wireframeColor);
	DebugRenderer::line(p[5], p[7], C::Debug::wireframeColor);
	DebugRenderer::line(p[6], p[7], C::Debug::wireframeColor);
}

CollisionInfo BoxCollider::collidesWith(const Collider& col) const {
	return col.collidesWithBox(*this);
}

CollisionInfo BoxCollider::collidesWithBox(const BoxCollider& box) const {
	return CollisionManager::isCollision(*this, box);
}

CollisionInfo BoxCollider::collidesWithSphere(const SphereCollider& sphere) const {
	return CollisionManager::isCollision(*this, sphere);
}

CollisionInfo BoxCollider::collidesWithCapsule(const CapsuleCollider& cap) const {
	return CollisionManager::isCollision(*this, cap);
}
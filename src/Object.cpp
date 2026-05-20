
#include "Object.h"
#include "Engine.h"
#include "CollisionManager.h"
#include "RigidBody.h"

Object::Object(const std::string& id, const Transform& transform, bool staticWorld) :
	_name(id),
	_transform(transform),
	_staticWorld(staticWorld)
{
	GameContext& ctx{ Engine::get().ctx };
	if (ctx.objectDict.find(id) != ctx.objectDict.end()) {
		std::cout << "Overwriting existing object with id " << id << "." << '\n';
	}
	ctx.objectDict[id] = this;
}

void Object::addYaw(float degrees) {
	glm::quat q{ glm::angleAxis(glm::radians(degrees), C::Vec::unitZ) };
	_transform.orientation = q * _transform.orientation;
}

void Object::addPitch(float degrees) {
	glm::quat q{ glm::angleAxis(glm::radians(degrees), C::Vec::unitX) };
	_transform.orientation = q * _transform.orientation;
}

void Object::addRoll(float degrees) {
	glm::quat q{ glm::angleAxis(glm::radians(degrees), C::Vec::unitY) };
	_transform.orientation = q * _transform.orientation;
}

void Object::move(glm::vec3 ds) {
	GameContext& ctx{ Engine::get().ctx };
	BVH& bvh{ Engine::get().bvh() };
	SpatialHashGrid& shg{ Engine::get().spatialHashGrid() };
	_transform.pos += ds;

	const auto& ourColliders{ getAll<Collider>() };
	RigidBody* ourRb{ get<RigidBody>() };

	for (Collider* ourCollider : ourColliders) {
		const std::vector<Collider*>& staticCollisions{ bvh.possibleCollisions(ourCollider) };
		const std::vector<Collider*>& dynamicCollisions{ shg.possibleCollisions(ourCollider) };
		std::vector<Collider*> allCollisions{};
		allCollisions.insert(allCollisions.end(), staticCollisions.begin(), staticCollisions.end());
		allCollisions.insert(allCollisions.end(), dynamicCollisions.begin(), dynamicCollisions.end());

		for (Collider* otherCollider : allCollisions) {
			CollisionInfo info{ CollisionManager::isCollision(ourCollider, otherCollider) };
			if (info.isCollision) {
				if (ourRb) ourRb->onCollision(info);
				otherCollider->triggerCollision(ourCollider);
				ourCollider->triggerCollision(otherCollider);
				_transform.pos -= ds;
				_transform.pos += info.normal * info.penetration;
				return;
			}
		}
	}
}

void Object::update(float dt) {
	for (const auto& c : _components) {
		c->update(dt);
	}
}

void Object::draw(Renderer& renderer) {
	for (const auto& c : _components) {
		c->draw(renderer);
	}
}
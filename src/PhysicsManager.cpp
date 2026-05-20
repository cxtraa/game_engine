
#include "PhysicsManager.h"
#include "RigidBody.h"
#include "GameContext.h"

void PhysicsManager::update(float dt, Scene& activeScene) {
	for (auto& [id, obj] : activeScene.objectMap()) {
		for (RigidBody* rb : obj.getAll<RigidBody>()) {
			rb->applyForce(rb->mass() * C::Physics::gravity);
			rb->update(dt);
		}
	}
}

#include "CharacterAnimationController.h"
#include "Object.h"
#include "RigidBody.h"
#include "Model.h"

void CharacterAnimationController::update(float dt) {
	RigidBody* rb{ owner->get<RigidBody>() };
	Model* model{ owner->get<Model>() };
	if (!rb->isMoving()) {
		model->setAnimation("Breathing Idle");
	}
	else {
		model->setAnimation("Walking");
	}
}

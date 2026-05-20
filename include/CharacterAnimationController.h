#pragma once

#include "AnimationController.h"

class CharacterAnimationController : public AnimationController {
public:
	CharacterAnimationController() = default;
	void update(float deltaTime) override;
};
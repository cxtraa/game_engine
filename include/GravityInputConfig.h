#pragma once

#include "InputConfig.h"

class GravityInputConfig : public InputConfig {
public:
	GravityInputConfig(Object* target) : InputConfig(target) {}
	void processInput(float dt) override;
};
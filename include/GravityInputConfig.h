#pragma once

#include "InputConfig.h"

class GravityInputConfig : public InputConfig {
public:
	GravityInputConfig(Object* target = nullptr) : InputConfig(target) {}
	void processInput(float dt, GLFWwindow* window) override;
};
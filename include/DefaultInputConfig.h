#pragma once

#include "InputConfig.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

class DefaultInputConfig : public InputConfig {
public:
	DefaultInputConfig(Object* target) : InputConfig(target) {}
	void processInput(float dt, GLFWwindow* window) override;
};
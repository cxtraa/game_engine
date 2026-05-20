#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Object;

class InputConfig {
protected:
	bool _firstMouse{ false };
	float _mouseLastX{};
	float _mouseLastY{};
	Object* _target{ nullptr };
public:
	InputConfig(Object* target = nullptr) : _target(target) {}
	void setTarget(Object* target) { _target = target; }
	Object* target() { return _target; }

	void setupCallbacks(GLFWwindow* window);

	virtual ~InputConfig() = default;
	virtual void processInput(float dt, GLFWwindow* window) = 0;
	virtual void mouseCallback(double x, double y);
	virtual void scrollCallback(double deltax, double deltay);
};
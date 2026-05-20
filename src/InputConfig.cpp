#include "InputConfig.h"
#include "Object.h"
#include "Camera.h"
#include <iostream>

void InputConfig::mouseCallback(double x, double y) {
	float new_x{ static_cast<float>(x) };
	float new_y{ static_cast<float>(y) };

	if (_firstMouse)
	{
		_mouseLastX = new_x;
		_mouseLastY = new_y;
		_firstMouse = false;
		return;
	}

	float xoffset = new_x - _mouseLastX;
	float yoffset = -(new_y - _mouseLastY);

	_mouseLastX = new_x;
	_mouseLastY = new_y;

	if (!_target) return;
	Camera* cam{ _target->get<Camera>() };
	if (!cam) return;
	cam->addYaw(-xoffset);
	cam->addPitch(yoffset);
}

void InputConfig::scrollCallback(double deltax, double deltay) {
	// Does nothing
}

void InputConfig::setupCallbacks(GLFWwindow* window) {
	glfwSetWindowUserPointer(window, this);
	glfwSetCursorPosCallback(window, [](GLFWwindow* win, double x, double y) {
		InputConfig* inputConfig{ static_cast<InputConfig*>(glfwGetWindowUserPointer(win)) };
		inputConfig->mouseCallback(x, y);
	});
	glfwSetScrollCallback(window, [](GLFWwindow* win, double deltax, double deltay) {
		InputConfig* inputConfig{ static_cast<InputConfig*>(glfwGetWindowUserPointer(win)) };
		inputConfig->scrollCallback(deltax, deltay);
	});
	std::cerr << "InputConfig: set mouse and scroll callbacks." << '\n';
}

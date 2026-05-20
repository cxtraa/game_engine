
#include "DefaultInputConfig.h"
#include "Engine.h"
#include "Camera.h"

void DefaultInputConfig::processInput(float dt, GLFWwindow* window) {
	Camera* cam{ target()->get<Camera>() };
	glm::vec3 forward{ cam->getForward() };
	forward.z = 0;
	forward = glm::normalize(forward);
	glm::vec3 right{ cam->getRight() };
	glm::vec3 up{ C::Vec::unitZ };

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		target()->move(forward * C::Player::forwardSpeed * dt);
	}
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
		target()->move(-forward * C::Player::backwardsSpeed * dt);
	}
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		target()->move(right * C::Player::sidewaysSpeed * dt);
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		target()->move(-right * C::Player::sidewaysSpeed * dt);
	}
	if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS) {
		target()->move(up * C::Player::sidewaysSpeed * dt);
	}
	if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS) {
		target()->move(-up * C::Player::sidewaysSpeed * dt);
	}
	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
}
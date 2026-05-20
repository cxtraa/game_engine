#include "GravityInputConfig.h"
#include "Camera.h"
#include "RigidBody.h"
#include "Object.h"
#include "consts.h"
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

void GravityInputConfig::processInput(float dt, GLFWwindow* window) {
	if (!_target) return;
	Camera* cam{ _target->get<Camera>() };
	RigidBody* rb{ _target->get<RigidBody>() };

	if (!cam) return;

	glm::vec3 forward{ cam->getForward() };
	forward.z = 0.0f;
	if (glm::length2(forward) > 1e-8f) forward = glm::normalize(forward);
	glm::vec3 right{ cam->getRight() };
	glm::vec3 up{ C::Vec::unitZ };

	glm::vec3 targetVel{ 0.0f };

	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) targetVel += forward * C::Player::forwardSpeed;
	if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) targetVel -= forward * C::Player::backwardsSpeed;
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) targetVel += right * C::Player::sidewaysSpeed;
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) targetVel -= right * C::Player::sidewaysSpeed;

	if (rb) {
		glm::vec3 vel{ rb->velocity() };
		vel.x = targetVel.x;
		vel.y = targetVel.y;

		if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && rb->isGrounded()) {
			rb->setGrounded(false);
			vel.z = C::Player::jumpSpeed;
		}

		rb->setVelocity(vel);
	}

	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}
}

#pragma once

#include "Camera.h"
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

class ThirdPersonCamera : public Camera {
private:
	float _radius{};
	float _pitch{};
	glm::quat _pitchOrientation{ 1.0f, 0.0f, 0.0f, 0.0f };
	glm::vec3 _offset{};
public:
	ThirdPersonCamera(float radius, float near, float far, float zoom, glm::vec3 offset);
	glm::vec3 getPos() const override;
	void addYaw(float dt) override;
	void addPitch(float dt) override;
	glm::quat orientation() const override;
};
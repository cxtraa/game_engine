#pragma once

#include "Camera.h"
#include <glm/glm.hpp>

class FirstPersonCamera : public Camera {
public:
	FirstPersonCamera(float near, float far, float zoom, glm::vec3 offset = {});
	glm::vec3 getPos() const override;
	glm::quat orientation() const override;
	void addYaw(float dt) override;
	void addPitch(float dt) override;
private:
	float _pitch{ 0.0f };
	glm::quat _pitchOrientation{ 1.0f, 0.0f, 0.0f, 0.0f };
	glm::vec3 _offset{};
};
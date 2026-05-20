
#include "Object.h"
#include "FirstPersonCamera.h"
#include <algorithm>

FirstPersonCamera::FirstPersonCamera(float near, float far, float zoom, glm::vec3 offset) : 
	Camera(near, far, zoom),
	_offset(offset) 
{}

void FirstPersonCamera::addYaw(float degrees) {
	if (!owner) return;
	owner->addYaw(degrees);
}

glm::quat FirstPersonCamera::orientation() const {
	return owner->transform().orientation * _pitchOrientation;
}

void FirstPersonCamera::addPitch(float degrees) {
	float newPitch{ std::clamp(_pitch + degrees, -89.0f, 89.0f) };
	float deltaPitch{ newPitch - _pitch };
	_pitch = newPitch;
	glm::quat q{ glm::angleAxis(glm::radians(deltaPitch), C::Vec::unitX) };
	_pitchOrientation = q * _pitchOrientation;
}

glm::vec3 FirstPersonCamera::getPos() const {
	return owner->transform().pos + _offset;
}
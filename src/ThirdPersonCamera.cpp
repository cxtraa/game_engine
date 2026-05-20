
#include "ThirdPersonCamera.h"
#include "consts.h"
#include "Object.h"
#include <algorithm>

ThirdPersonCamera::ThirdPersonCamera(float radius, float nearPlane, float farPlane, float zoom, glm::vec3 offset) :
	Camera(nearPlane, farPlane, zoom),
	_radius(radius), 
	_offset(offset) 
{}

void ThirdPersonCamera::addYaw(float degrees) {
	if (!owner) return;
	owner->addYaw(degrees);
}

glm::quat ThirdPersonCamera::orientation() const {
	return owner->transform().orientation * _pitchOrientation;
}

void ThirdPersonCamera::addPitch(float degrees) {
	float newPitch{ std::clamp(_pitch + degrees, -89.0f, 89.0f) };
	float deltaPitch{ newPitch - _pitch };
	_pitch = newPitch;
	glm::quat q{ glm::angleAxis(glm::radians(deltaPitch), C::Vec::unitX) };
	_pitchOrientation = q * _pitchOrientation;
}

glm::vec3 ThirdPersonCamera::getPos() const {
	return owner->transform().pos - getForward() * _radius + _offset;
}
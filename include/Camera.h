#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <stdexcept>

#include "Component.h"
#include "consts.h"

class Scene;

class Camera : public Component {
protected:
	float _nearPlane{};
	float _farPlane{};
	float _zoom{};
public:
	Camera(float nearPlane = C::Camera::nearPlane, float farPlane = C::Camera::farPlane, float zoom = C::Camera::zoom) :
		_nearPlane(nearPlane), _farPlane(farPlane), _zoom(zoom)
	{}

	float nearPlane() const { return _nearPlane; }
	float farPlane() const { return _farPlane; }
	float zoom() const { return _zoom; }
	void setNear(float n) { _nearPlane = n; }
	void setFar(float f) { _farPlane = f; }
	void setZoom(float z) { _zoom = z; }

	virtual glm::vec3 getForward() const {
		return orientation() * C::Vec::unitY;
	}
	virtual glm::vec3 getRight() const {
		return orientation() * C::Vec::unitX;
	}
	virtual glm::vec3 getUp() const {
		return orientation() * C::Vec::unitZ;
	}
	
	virtual glm::mat4 getProjMatrix() const {
		return glm::perspective(
			glm::radians(_zoom), 
			static_cast<float>(C::Screen::width) / static_cast<float>(C::Screen::height), 
			_nearPlane, 
			_farPlane
		);
	}

	virtual glm::mat4 getViewMatrix() const {
		if (!owner) return glm::mat4(1.0f);
		return glm::lookAt(getPos(), getPos() + getForward(), getUp());
	}
	

	virtual void addYaw(float dt) {
		throw std::logic_error("Camera: tried to call addYaw when it is not implemented.");
	}
	virtual void addPitch(float dt) {
		throw std::logic_error("Camera: tried to call addPitch when it is not implemented.");
	}
	virtual void addRoll(float dt) {
		throw std::logic_error("Camera: tried to call addRoll when it is not implemented.");
	}

	virtual glm::vec3 getPos() const = 0;
	virtual glm::quat orientation() const = 0;

	void onAttach(Scene* activeScene) override;
};
#pragma once

#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

#include "consts.h"

struct Transform {
	glm::vec3 pos{0.0f};
	glm::quat orientation{ 1.0f, 0.0f, 0.0f, 0.0f };
	glm::vec3 scale{1.0f};

	glm::mat4 matrix() const {
		glm::mat4 mat{ 1.0f };
		mat = glm::translate(mat, pos);
		mat *= glm::toMat4(orientation);
		mat = glm::scale(mat, scale);
		return mat;
	}
};
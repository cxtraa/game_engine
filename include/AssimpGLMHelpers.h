#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>
#include <assimp/scene.h>

namespace AssimpGLMHelpers {
	glm::mat4 convert4x4Matrix(aiMatrix4x4 from);
	glm::vec3 convertVec3(aiVector3D vec);
	glm::quat convertQuat(aiQuaternion pOrientation);
}
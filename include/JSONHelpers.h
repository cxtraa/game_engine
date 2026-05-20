#pragma once

#include "Object.h"
#include "json.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>

using json = nlohmann::json;

namespace JSONHelpers {
	glm::quat parseQuat(const json& j, const std::string& name);
	glm::vec3 parseVec3(const json& j, const std::string& name);
	Transform parseTransform(const json& j);
	void processModel(Object* obj, const json& data);
	void processCollider(Object* obj, const json& data);
	std::vector<std::unique_ptr<Object>> importScene(const std::string& path);
}
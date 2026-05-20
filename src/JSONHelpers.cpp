
#include "JSONHelpers.h"
#include "Collider.h"
#include "BoxCollider.h"
#include "SphereCollider.h"
#include "CapsuleCollider.h"
#include "Model.h"

glm::quat JSONHelpers::parseQuat(const json& j, const std::string& name) {
	if (!j.contains(name))
		throw std::runtime_error("parseQuat: key " + name + " was not found.");

	std::vector<float> values{ j.at(name).get<std::vector<float>>() };
	if (values.size() != 4)
		throw std::runtime_error("parseQuat: number of values != 4");

	return glm::quat{
		values[0],
		values[1],
		values[2],
		values[3]
	};
}

glm::vec3 JSONHelpers::parseVec3(const json& j, const std::string& name) {
	if (!j.contains(name))
		throw std::runtime_error("parseVec3: key " + name + " was not found.");

	std::vector<float> values{ j.at(name).get<std::vector<float>>() };
	if (values.size() != 3)
		throw std::runtime_error("parseVec3: number of values != 3");

	return glm::vec3{
		values[0],
		values[1],
		values[2]
	};
}

Transform JSONHelpers::parseTransform(const json& j) {
	glm::vec3 pos{ parseVec3(j, "position") };
	glm::quat orientation{ parseQuat(j, "rotation") };
	glm::vec3 scale{ parseVec3(j, "scale") };
	return Transform{ pos, orientation, scale };
}

void JSONHelpers::processModel(Object* obj, const json& data) {
	std::string id{ data["name"] };
	Transform t{ parseTransform(data.at("transform")) };
	obj->add<Model>(data.at("model_path").get<std::string>() + "/model.glb");
}

void JSONHelpers::processCollider(Object* obj, const json& data) {
	std::string id{ data["name"] };
	Transform t{ parseTransform(data.at("transform")) };
	std::string type{ data.at("collider_type").get<std::string>() };

	if (type == "capsule") {
		float radius{ data.at("radius").get<float>() };
		float height{ data.at("height").get<float>() };
		obj->add<CapsuleCollider>(radius, height, t);
	}
	else if (type == "box") {
		float l_x{ data.at("l_x").get<float>() };
		float l_y{ data.at("l_y").get<float>() };
		float l_z{ data.at("l_z").get<float>() };
		obj->add<BoxCollider>(l_x, l_y, l_z, t);
	}
	else if (type == "sphere") {
		float r{ data.at("radius").get<float>() };
		obj->add<SphereCollider>(r, t);
	}
}

std::vector<std::unique_ptr<Object>> JSONHelpers::importScene(const std::string& path) {
	std::vector<std::unique_ptr<Object>> objs{};
	std::ifstream sceneJsonFile{ std::filesystem::path{path} / "scene.json" };
	json d{};
	sceneJsonFile >> d;
	for (const auto& o : d) {
		std::string id{ o.at("name").get<std::string>() };
		Transform t{ parseTransform(o.at("transform")) };
		bool staticWorld{ !o.contains("dynamic") };
		auto obj{ std::make_unique<Object>(id, t, staticWorld) };

		for (const auto& c : o.at("components")) {
			std::string componentType{ c.at("component_type").get<std::string>() };
			if (componentType == "model")
				processModel(obj.get(), c);
			else if (componentType == "collider")
				processCollider(obj.get(), c);
		}

		objs.push_back(std::move(obj));
	}
	return objs;
}
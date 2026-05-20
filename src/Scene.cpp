
#include "Scene.h"
#include <fstream>
#include <stdexcept>

#include "FirstPersonCamera.h"
#include "ThirdPersonCamera.h"
#include "Collider.h"
#include "Model.h"
#include "DebugRenderer.h"
#include "Renderer.h"

Scene::Scene(const std::string& sceneJsonPath) {
	std::ifstream ifstream{ sceneJsonPath };
	json j{};
	ifstream >> j;
	for (const auto& o : j) {
		processObjectJson(o);
	}
	std::vector<Collider*> bvhColliders{};
	for (auto& [name, obj] : _objectMap) {
		if (!obj.isDynamic()) {
			for (Collider* c : obj.getAll<Collider>()) {
				bvhColliders.push_back(c);
			}
		}
	}
	_bvh.setup(bvhColliders);
}

Camera& Scene::getCurrentCamera() {
	return *gameContext().cameraTarget->get<Camera>();
}

glm::quat Scene::parseQuatFromJSON(const json& j, const std::string& name) {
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

glm::vec3 Scene::parseVec3FromJSON(const json& j, const std::string& name) {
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

Transform Scene::parseTransformFromJSON(const json& j, const std::string& keyName) {
	glm::vec3 position{ parseVec3FromJSON(j, "position") };
	glm::quat orientation{ parseQuatFromJSON(j, "rotation") };
	glm::vec3 scale{ parseVec3FromJSON(j, "scale") };
	return Transform{ position, orientation, scale };
}

void Scene::processComponentJson(Object& object, const json& j) {
	std::string componentType{ j.at("component_type").get<std::string>() };
	if (componentType == "collider")
		processColliderComponentJson(object, j);
	else if (componentType == "camera")
		processCameraComponentJson(object, j);
	else if (componentType == "model")
		processModelComponentJson(object, j);
}

void Scene::processCameraComponentJson(Object& object, const json& j) {
	std::string cameraType{ j.at("camera_type").get<std::string>() };
	float near{ j.at("near").get<float>() };
	float far{ j.at("far").get<float>() };
	float zoom{ j.at("zoom").get<float>() };
	if (cameraType == "first_person")
		object.add<FirstPersonCamera>(
			j.at("near").get<float>(),
			j.at("far").get<float>(),
			j.at("zoom").get<float>(),
			parseVec3FromJSON(j, "offset")
		);
	else if (cameraType == "third_person")
		object.add<ThirdPersonCamera>(
			j.at("radius").get<float>(),
			j.at("near").get<float>(),
			j.at("far").get<float>(),
			j.at("zoom").get<float>(),
			parseVec3FromJSON(j, "offset")
		);
}

void Scene::processColliderComponentJson(Object& object, const json& j) {
	std::string colliderType{ j.at("collider_type").get<std::string>() };
	Transform t{ parseTransformFromJSON(j, "transform") };
	if (colliderType == "capsule") {
		object.add<CapsuleCollider>(
			j.at("radius").get<float>(),
			j.at("height").get<float>(),
			t
		);
	}
	else if (colliderType == "sphere") {
		object.add<SphereCollider>(
			j.at("radius").get<float>(),
			t
		);
	}
	else if (colliderType == "box") {
		object.add<BoxCollider>(
			j.at("l_x").get<float>(),
			j.at("l_y").get<float>(),
			j.at("l_z").get<float>(),
			t
		);
	}
}

void Scene::processModelComponentJson(Object& object, const json& j) {
	std::string modelPath{ j.at("model_path").get<std::string>() };
	object.add<Model>(modelPath, parseTransformFromJSON(j, "transform"));
}

void Scene::processObjectJson(const json& j) {
	std::string name{ j.at("name").get<std::string>()};
	Transform t{ parseTransformFromJSON(j, "transform") };
	_objectMap.emplace(name, Object{ name, t });
	Object& obj{ _objectMap.at(name) };
	obj.setScene(this);
	for (const json& componentJson : j.at("components")) {
		processComponentJson(obj, componentJson);
	}
}

void Scene::draw(Renderer& renderer) {
	renderer.shaderProgram().use();
	Camera* cam{ gameContext().cameraTarget->get<Camera>() };
	if (cam) {
		renderer.shaderProgram().setMat4("projection", cam->getProjMatrix());
		renderer.shaderProgram().setMat4("view", cam->getViewMatrix());
	}
	for (auto& [name, obj] : _objectMap) {
		obj.draw(renderer);
	}
	DebugRenderer::render(*this);
}

void Scene::update(float dt) {
	_shg.update(_objectMap);
	for (auto& [name, obj] : _objectMap) {
		obj.update(dt);
	}
}
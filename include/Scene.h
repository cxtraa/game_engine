#pragma once

#include <string>
#include <unordered_map>
#include <nlohmann/json.hpp>
#include "Object.h"
#include "BVH.h"
#include "SpatialHashGrid.h"
#include "GameContext.h"

class Camera;

class Scene {
	using json = nlohmann::json;
private:
	BVH _bvh{};
	SpatialHashGrid _shg{ C::SHG::cellSize };
	std::unordered_map<std::string, Object> _objectMap{};

	GameContext _gameContext{};

	static Transform parseTransformFromJSON(const json& j, const std::string& keyName="transform");
	static glm::quat parseQuatFromJSON(const json& j, const std::string& keyName);
	static glm::vec3 parseVec3FromJSON(const json& j, const std::string& keyName);

	void processObjectJson(const json& j);
	static void processComponentJson(Object& object, const json& j);

	static void processCameraComponentJson(Object& object, const json& j);
	static void processColliderComponentJson(Object& object, const json& j);
	static void processModelComponentJson(Object& object, const json& j);
public:
	Scene(const std::string& sceneJsonPath);
	BVH& bvh() { return _bvh; }
	SpatialHashGrid& spatialHashGrid() { return _shg; }
	GameContext& gameContext() { return _gameContext; }
	Camera& getCurrentCamera();
	auto& objectMap() { return _objectMap; }

	void draw(Renderer& renderer);
	void update(float dt);
};
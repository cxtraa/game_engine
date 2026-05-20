#pragma once

#include "Object.h"
#include "InputConfig.h"
#include "Renderer.h"

#include "PhysicsManager.h"
#include "Scene.h"
#include <spdlog/spdlog.h>

#include <unordered_map>
#include <optional>
#include <string>

class Engine {
private:
	float _lastTime{ 0.0f };
	GLFWwindow* _window{};
	std::unique_ptr<InputConfig> _inputConfig{};
	Scene* _currScene{ nullptr };
	std::optional<Renderer> _renderer{};
	std::optional<PhysicsManager> _physicsManager{};

	std::unordered_map<std::string, Scene> _sceneMap{};
	std::unordered_map<std::string, Object> _persistentObjectMap{};

	static void framebufferSizeCallback(GLFWwindow* window, int width, int height);
public:
	Engine() = default;
	~Engine();

	void setup();
	void update();
	void draw(const Camera& cam);

	GLFWwindow* window() const { return _window; }

	InputConfig& inputConfig() {
		if (_inputConfig == nullptr)
			throw std::runtime_error("Engine: tried to access inputConfig before it was set.");
		return *_inputConfig;
	}

	Renderer& renderer() { return _renderer.value(); }

	PhysicsManager& physicsManager() { return _physicsManager.value(); }

	void setInputConfig(std::unique_ptr<InputConfig> inputConfig) {
		_inputConfig = std::move(inputConfig);
	}

	Scene& scene() {
		if (_currScene == nullptr)
			throw std::runtime_error("Engine: tried to access current scene before it was set.");
		return *_currScene;
	}

	void setScene(const std::string& name) {
		if (_sceneMap.find(name) == _sceneMap.end())
			throw std::runtime_error("Engine: tried to set scene to '" + name + "', which doesn't exist.");
		_currScene = &_sceneMap.at(name);
	}

	void addScene(const std::string& name, Scene scene);

	void addObj(Object object) {
		_persistentObjectMap.emplace(object.name(), std::move(object));
	}

	Object& getObj(const std::string& name) {
		if (_persistentObjectMap.find(name) == _persistentObjectMap.end())
			throw std::runtime_error("Engine: tried to get persistent object '" + name + "', which doesn't exist.");
		return _persistentObjectMap.at(name);
	}

	void clearObjs() {
		_persistentObjectMap.clear();
	}
};
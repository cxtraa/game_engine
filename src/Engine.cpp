#include "Engine.h"
#include "consts.h"
#include "Camera.h"
#include "CollisionManager.h"
#include "DebugRenderer.h"
#include <iostream>

void Engine::framebufferSizeCallback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}

void Engine::setup() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
	_window = glfwCreateWindow(C::Screen::width, C::Screen::height, C::Screen::name.c_str(), NULL, NULL);
	if (!_window) {
		std::cout << "Failed to create GLFW window" << '\n';
		glfwTerminate();
	}
	glfwMakeContextCurrent(_window);
	glfwSetInputMode(_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cerr << "Failed to initialise GLAD" << '\n';
	}
	glEnable(GL_DEPTH_TEST);
	glfwSetFramebufferSizeCallback(_window, framebufferSizeCallback);

	_renderer.emplace();
	renderer().addShaderProgram("standard", ShaderProgram{
		C::Shader::standardVertPath,
		C::Shader::standardFragPath
	});
	renderer().setShaderProgram("standard");

	_physicsManager.emplace();
	DebugRenderer::init();
}

void Engine::draw() {
	if (!_currScene) {
		std::cerr << "No scene!" << '\n';
		return;
	}
	_currScene->draw(renderer());
}

void Engine::update() {
	if (!_currScene) return;
	float dt{ static_cast<float>(glfwGetTime() - _lastTime) };
	dt = std::min(dt, 0.1f);
	_lastTime = static_cast<float>(glfwGetTime());
	if (_inputConfig) {
		_inputConfig->processInput(dt, _window);
	}
	physicsManager().update(dt, *_currScene);
	_currScene->update(dt);
}

void Engine::addScene(const std::string& name, const std::string& sceneJsonPath) {
	if (_sceneMap.find(name) != _sceneMap.end())
		std::cerr << "WARNING: Adding scene with name '" + name + "' which already exists." << '\n';
	_sceneMap.try_emplace(name, sceneJsonPath);
}

Engine::~Engine() {
	DebugRenderer::shutdown();
}

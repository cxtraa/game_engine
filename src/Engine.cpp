
#include "Engine.h"
#include "consts.h"
#include "Camera.h"
#include "CollisionManager.h"
#include "DebugRenderer.h"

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

void Engine::draw(const Camera& cam) {
	renderer().shaderProgram().use();
	renderer().shaderProgram().setMat4("projection", cam.getProjMatrix());
	renderer().shaderProgram().setMat4("view", cam.getViewMatrix());
	for (auto& pair : scene().objectMap()) {
		Object* object{ pair.second };
		object->draw(renderer());
	}
	DebugRenderer::render();
}

void Engine::update() {
	float dt{ static_cast<float>(glfwGetTime() - _lastTime) };
	dt = std::min(dt, 0.1f);
	_lastTime = static_cast<float>(glfwGetTime());
	_inputConfig->processInput(dt);
	
	physicsManager().update(dt, _currScene);
	_currScene->update(dt);
}

void Engine::addScene(const std::string& name, Scene scene) {
	if (_sceneMap.find(name) != _sceneMap.end())
		spdlog::warn("Adding scene with name '" + name + "' which already exists.");
	_sceneMap.emplace(name, scene);
}

Engine::~Engine() {
	DebugRenderer::shutdown();
}

#include "DebugRenderer.h"
#include "consts.h"
#include "ShaderProgram.h"
#include "Camera.h"
#include "Scene.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

std::optional<ShaderProgram> DebugRenderer::_shader{};
std::vector<DebugRenderer::Line> DebugRenderer::_lines{};
unsigned int DebugRenderer::_VAO{ 0 };
unsigned int DebugRenderer::_VBO{ 0 };

void DebugRenderer::line(glm::vec3 a, glm::vec3 b, glm::vec3 color) {
	_lines.push_back(Line{ a, b, color });
}

void DebugRenderer::circleXY(float radius, glm::vec3 pos, int segments) {
	for (int i = 0; i < segments; i++) {
		float theta_1{ 2 * PI * i / segments };
		float theta_2{ 2 * PI * ((i + 1) % segments) / segments };
		glm::vec3 p1{ pos + glm::vec3{radius * cos(theta_1), radius * sin(theta_1), 0 } };
		glm::vec3 p2{ pos + glm::vec3{radius * cos(theta_2), radius * sin(theta_2), 0 } };
		line(p1, p2, { 1.0f, 1.0f, 1.0f });
	}
}

void DebugRenderer::circleXZ(float radius, glm::vec3 pos, int segments) {
	for (int i = 0; i < segments; i++) {
		float theta_1{ 2 * PI * i / segments };
		float theta_2{ 2 * PI * ((i + 1) % segments) / segments };
		glm::vec3 p1{ pos + glm::vec3{radius * cos(theta_1), 0, radius * sin(theta_1)} };
		glm::vec3 p2{ pos + glm::vec3{radius * cos(theta_2), 0, radius * sin(theta_2) } };
		line(p1, p2, { 1.0f, 1.0f, 1.0f });
	}
}

void DebugRenderer::circleYZ(float radius, glm::vec3 pos, int segments) {
	for (int i = 0; i < segments; i++) {
		float theta_1{ 2 * PI * i / segments };
		float theta_2{ 2 * PI * ((i + 1) % segments) / segments };
		glm::vec3 p1{ pos + glm::vec3{0, radius * cos(theta_1), radius * sin(theta_1)} };
		glm::vec3 p2{ pos + glm::vec3{0, radius * cos(theta_2), radius * sin(theta_2)} };
		line(p1, p2, { 1.0f, 1.0f, 1.0f });
	}
}

void DebugRenderer::init() {
	glGenVertexArrays(1, &_VAO);
	glGenBuffers(1, &_VBO);

	glBindVertexArray(_VAO);
	glBindBuffer(GL_ARRAY_BUFFER, _VBO);
	
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 2*sizeof(glm::vec3), (void*)0);
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 2*sizeof(glm::vec3), (void*)(sizeof(glm::vec3)));
	glEnableVertexAttribArray(1);

	_shader.emplace(C::Shader::debugVertPath.c_str(), C::Shader::debugFragPath.c_str());
}

void DebugRenderer::clear() {
	_lines.clear();
}

void DebugRenderer::render(Scene& activeScene) {
	if (!C::Debug::showWireframe) return;

	Camera* cam{ activeScene.gameContext().cameraTarget->get<Camera>() };
	_shader->use();
	_shader->setMat4("projection", cam->getProjMatrix());
	_shader->setMat4("view", cam->getViewMatrix());
	std::vector<float> data{};
	data.reserve(_lines.size() * 12);
	for (const Line& line : _lines) {
		data.push_back(line.a.x);
		data.push_back(line.a.y);
		data.push_back(line.a.z);
		data.push_back(line.color.x);
		data.push_back(line.color.y);
		data.push_back(line.color.z);

		data.push_back(line.b.x);
		data.push_back(line.b.y);
		data.push_back(line.b.z);
		data.push_back(line.color.x);
		data.push_back(line.color.y);
		data.push_back(line.color.z);
	}
	glBindVertexArray(_VAO);
	glBindBuffer(GL_ARRAY_BUFFER, _VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * data.size(), data.data(), GL_DYNAMIC_DRAW);
	glLineWidth(2.0f);
	glDrawArrays(GL_LINES, 0, static_cast<GLsizei>(_lines.size() * 2));
	clear();
}

void DebugRenderer::shutdown() {
	glDeleteBuffers(1, &_VBO);
	glDeleteVertexArrays(1, &_VAO);
}
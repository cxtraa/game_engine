#pragma once

#include <vector>
#include <optional>
#include <glm/glm.hpp>
#include <glad/glad.h>

class ShaderProgram;
class Scene;

class DebugRenderer {
public:
	struct Line {
		glm::vec3 a{};
		glm::vec3 b{};
		glm::vec3 color{};
	};
	static void init();
	static void line(glm::vec3 a, glm::vec3 b, glm::vec3 color);
	static void circleXY(float radius, glm::vec3 pos, int segments = 32);
	static void circleXZ(float radius, glm::vec3 pos, int segments = 32);
	static void circleYZ(float radius, glm::vec3 pos, int segments = 32);
	static void render(Scene& activeScene);
	static void clear();
	static void shutdown();
private:
	static std::vector<Line> _lines;
	static GLuint _VAO;
	static GLuint _VBO;
	static std::optional<ShaderProgram> _shader;
};
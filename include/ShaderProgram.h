#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/ext.hpp>
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

class ShaderProgram {
private:
	GLuint ID{};
public:
	ShaderProgram(const std::string& vertexPath, const std::string& fragmentPath);

	ShaderProgram(const ShaderProgram& other) = delete;
	ShaderProgram& operator=(const ShaderProgram& other) = delete;

	ShaderProgram(ShaderProgram&& other) noexcept : ID(other.ID) {
		other.ID = 0;
	}

	ShaderProgram& operator=(ShaderProgram&& other) noexcept {
		if (this == &other)
			return *this;
		glDeleteProgram(ID);
		ID = other.ID;
	}

	~ShaderProgram() noexcept {
		glDeleteProgram(ID);
	}

	void use();
	void setBool(const std::string& uniformName, bool value);
	void setInt(const std::string& uniformName, int value);
	void setFloat(const std::string& uniformName, float value);
	void setVec4(const std::string& uniformName, glm::vec4 value);
	void setMat4(const std::string& uniformName, glm::mat4 value);
	void checkCompileErrors(GLuint shader, const std::string& type) const;
};
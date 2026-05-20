#pragma once

#include "ShaderProgram.h"
#include <vector>
#include <unordered_map>

class Model;

class Renderer {
private:
	std::unordered_map<std::string, ShaderProgram> _shaderProgramMap{};
	ShaderProgram* _shaderProgram{ nullptr };
public:
	Renderer() = default;
	ShaderProgram& shaderProgram();
	void setShaderProgram(const std::string& name);
	void addShaderProgram(const std::string& name, ShaderProgram shaderProgram);
};
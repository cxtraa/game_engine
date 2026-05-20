
#include "Renderer.h"
#include "Model.h"
#include "Object.h"

ShaderProgram& Renderer::shaderProgram() {
    if (_shaderProgram == nullptr)
		throw std::runtime_error("Renderer: tried to get shader program before setting it.");
    return *_shaderProgram;
}

void Renderer::setShaderProgram(const std::string& name) {
    if (_shaderProgramMap.find(name) == _shaderProgramMap.end()) {
        throw std::runtime_error("Renderer: tried to set shader program that doesn't exist: " + name);
    }
    _shaderProgram = &_shaderProgramMap.at(name);
}

void Renderer::addShaderProgram(const std::string& name, ShaderProgram shaderProgram) {
    _shaderProgramMap.emplace(name, std::move(shaderProgram));
}
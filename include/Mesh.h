#pragma once

#include "Texture.h"
#include "Vertex.h"
#include "ShaderProgram.h"

#include <array>
#include <vector>

class Mesh {
protected:
    GLenum _drawMode{};
    GLuint _VAO{};
    GLuint _VBO{};
    GLuint _EBO{};
    std::vector<Vertex> _vertices{};
    std::vector<unsigned int> _indices{};
    std::vector<Texture> _textures{};
    void setupMesh();
public:
    Mesh(const std::vector<Vertex>& vertices, const std::vector<unsigned int>& indices, const std::vector<Texture>& textures, GLenum drawMode = GL_TRIANGLES);
    Mesh() = default;

    Mesh(const Mesh& other) = delete;
    Mesh& operator=(const Mesh& other) = delete;

    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(Mesh&& other) noexcept;

    ~Mesh() noexcept;
    
    void draw(ShaderProgram& shaderProgram);
};
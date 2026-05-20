#include "Mesh.h"
#include "consts.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

Mesh::Mesh(const std::vector<Vertex>& _vertices, const std::vector<unsigned int>& _indices, const std::vector<Texture>& _textures, GLenum _drawMode)
    : _vertices(_vertices), _indices(_indices), _textures(_textures), _drawMode(_drawMode)
{
    setupMesh();
}

Mesh::~Mesh() noexcept {
	if (_VAO) glDeleteVertexArrays(1, &_VAO);
	if (_VBO) glDeleteBuffers(1, &_VBO);
	if (_EBO) glDeleteBuffers(1, &_EBO);
}

Mesh::Mesh(Mesh&& other) noexcept :
    _drawMode(other._drawMode),
    _VAO(other._VAO),
	_VBO(other._VBO),
	_EBO(other._EBO),
    _vertices(std::move(other._vertices)),
    _indices(std::move(other._indices)),
	_textures(std::move(other._textures))
{
    other._VAO = 0;
    other._VBO = 0;
    other._EBO = 0;
}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
    if (this != &other) {
        if (_VAO) glDeleteVertexArrays(1, &_VAO);
        if (_VBO) glDeleteBuffers(1, &_VBO);
        if (_EBO) glDeleteBuffers(1, &_EBO);
        _drawMode = other._drawMode;
        _VAO = other._VAO;
        _VBO = other._VBO;
        _EBO = other._EBO;
        _vertices = std::move(other._vertices);
        _indices = std::move(other._indices);
        _textures = std::move(other._textures);
        other._VAO = 0;
        other._VBO = 0;
        other._EBO = 0;
    }
    return *this;
}

void Mesh::setupMesh() {
    glGenVertexArrays(1, &_VAO);
    glGenBuffers(1, &_VBO);
    glGenBuffers(1, &_EBO);

    glBindVertexArray(_VAO);

    glBindBuffer(GL_ARRAY_BUFFER, _VBO);
    glBufferData(GL_ARRAY_BUFFER, _vertices.size() * sizeof(Vertex), &_vertices[0], GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, _EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, _indices.size() * sizeof(unsigned int), &_indices[0], GL_STATIC_DRAW);

    // Vertex positions
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)0);

    // Texture coordinates
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, texUVCoords));

    // Bone IDs
    glEnableVertexAttribArray(2);
    glVertexAttribIPointer(2, C::Anim::maxBonesInfluence, GL_INT, sizeof(Vertex), (void*)offsetof(Vertex, boneIds));

    // Weights
    glEnableVertexAttribArray(3);
	glVertexAttribPointer(3, C::Anim::maxBonesInfluence, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, weights));
}

void Mesh::draw(ShaderProgram& shaderProgram) {
    unsigned int texNum{ 0 };
	int numTextures{ std::min(C::Shader::maxTextures, static_cast<int>(_textures.size())) };
    shaderProgram.setInt("numTextures", numTextures);
    for (int i{ 0 }; i < numTextures; ++i) {
        glActiveTexture(GL_TEXTURE0 + i);
        shaderProgram.setInt("textures[" + std::to_string(texNum++) + "]", i);
        glBindTexture(GL_TEXTURE_2D, _textures[i].id);
    }

    glBindVertexArray(_VAO);
    glDrawElements(_drawMode, static_cast<GLsizei>(_indices.size()), GL_UNSIGNED_INT, 0);
    glBindVertexArray(0);
}
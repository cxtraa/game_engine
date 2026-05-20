#include "Model.h"
#include "stb_image.h"
#include "Renderer.h"
#include "AssimpGLMHelpers.h"
#include "Bone.h"
#include "Object.h"

#include <iostream>

Model::Model(const std::string& path, Transform transform) : _transform(transform) {
    loadModel(path);
    std::cout << "Successfully loaded the model at " << path << '\n';
}

void Model::setAnimation(const std::string& animationName) {
    if (_animationsMap.find(animationName) == _animationsMap.end()) {
        std::cerr << "Model: tried to set animation that doesn't exist." << '\n';
        return;
    }
    _currAnimation = _animationsMap[animationName].get();
}

void Model::draw(Renderer& renderer) {
    renderer.setShaderProgram("standard");
    ShaderProgram& shaderProgram{ renderer.shaderProgram() };
    shaderProgram.use();
    
    // Apply Y-to-Z rotation correction for GLB models
    glm::mat4 yToZ{ glm::rotate(glm::mat4{1.0f}, glm::radians(90.0f), C::Vec::unitX) };
    
    const std::vector<glm::mat4>& boneMatrices{
        _currAnimation ? _currAnimation->finalBoneMatrices() : std::vector<glm::mat4>{}
    };
    for (int i{ 0 }; i < boneMatrices.size(); ++i) {
        shaderProgram.setMat4("finalBonesMatrices[" + std::to_string(i) + "]", boneMatrices[i]);
    }
    for (int i{ 0 }; i < _meshes.size(); ++i) {
        shaderProgram.setMat4("model", owner->transform().matrix() * yToZ * _meshes[i].transform);
        _meshes[i].mesh.draw(shaderProgram);
    }
}

void Model::update(float dt) {
    if (_currAnimation != nullptr)
		_currAnimation->update(dt);
}

void Model::setVertexBoneDataDefault(Vertex& vertex) {
    for (int i{ 0 }; i < C::Anim::maxBonesInfluence; ++i) {
        vertex.boneIds[i] = -1;
        vertex.weights[i] = 0.0f;
    }
}

void Model::setVertexBoneData(Vertex& vertex, int boneID, float weight) {
    for (int i{0}; i < C::Anim::maxBonesInfluence; ++i) {
        if (vertex.boneIds[i] < 0) {
            vertex.boneIds[i] = boneID;
            vertex.weights[i] = weight;
            return;
        }
	}
}

void Model::extractBoneWeightForVertices(std::vector<Vertex>& vertices, const aiMesh* mesh, const aiScene* scene) {
    for (unsigned int boneIdx{ 0 }; boneIdx < mesh->mNumBones; ++boneIdx) {
        int boneID{ -1 };
        std::string boneName{ mesh->mBones[boneIdx]->mName.C_Str() };
        if (_boneInfoMap.find(boneName) == _boneInfoMap.end()) {
            Bone::Info bi{};
            bi.id = _boneNum;
            bi.offset = AssimpGLMHelpers::convert4x4Matrix(mesh->mBones[boneIdx]->mOffsetMatrix);
            _boneInfoMap[boneName] = bi;
            boneID = _boneNum;
            _boneNum++;
        }
        else {
            boneID = _boneInfoMap[boneName].id;
        }
        auto weights{ mesh->mBones[boneIdx]->mWeights };
        int numWeights{ static_cast<int>(mesh->mBones[boneIdx]->mNumWeights) };

        for (int weightIdx{ 0 }; weightIdx < numWeights; ++weightIdx) {
            int vertexId{ static_cast<int>(weights[weightIdx].mVertexId) };
            float weight{ weights[weightIdx].mWeight };
            setVertexBoneData(vertices[vertexId], boneID, weight);
        }
    }

    for (Vertex& vertex : vertices) {
        float totalWeight{ 0.0f };
        for (int i{ 0 }; i < C::Anim::maxBonesInfluence; ++i) {
            if (vertex.boneIds[i] >= 0) {
                totalWeight += vertex.weights[i];
            }
        }
        if (totalWeight > 0.0f) {
            for (int i{ 0 }; i < C::Anim::maxBonesInfluence; ++i) {
                if (vertex.boneIds[i] >= 0) {
                    vertex.weights[i] /= totalWeight;
                }
            }
        }
    }
}

void Model::loadModel(const std::string& path) {
    Assimp::Importer importer{};

    const aiScene* scene = importer.ReadFile(path,
        aiProcess_Triangulate |
        aiProcess_FlipUVs
    );

    if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode) {
        std::cerr << "Assimp: " << importer.GetErrorString() << '\n';
        return;
    }

    _directory = path.substr(0, path.find_last_of('/'));

    processNode(scene->mRootNode, scene, glm::mat4{ 1.0f });

    for (unsigned int i{ 0 }; i < scene->mNumAnimations; ++i) {
        aiAnimation* aiAnim{ scene->mAnimations[i] };
        std::string name{ aiAnim->mName.C_Str() };
        _animationsMap.emplace(name, std::make_unique<Animation>(scene, aiAnim, *this));
        if (i == 0) {
            _currAnimation = _animationsMap.at(name).get();
        }
    }
}

void Model::processNode(const aiNode* node, const aiScene* scene, glm::mat4 parentTransform) {
    glm::mat4 nodeLocalTransform{ AssimpGLMHelpers::convert4x4Matrix(node->mTransformation) };
    glm::mat4 transform{ parentTransform * nodeLocalTransform };

    _meshes.reserve(_meshes.size() + node->mNumMeshes);
    for (unsigned int i{ 0 }; i < node->mNumMeshes; ++i) {
        aiMesh* mesh{ scene->mMeshes[node->mMeshes[i]] };
        _meshes.push_back(MeshInstance{ processMesh(mesh, scene), transform });
    }
    for (unsigned int i{ 0 }; i < node->mNumChildren; ++i) {
        processNode(node->mChildren[i], scene, transform);
    }
}

Mesh Model::processMesh(const aiMesh* mesh, const aiScene* scene) {

    std::vector<Vertex> vertices{};
    std::vector<unsigned int> indices{};
    std::vector<Texture> textures{};

    vertices.reserve(mesh->mNumVertices);
    unsigned int totalIndices{ 0 };
    for (unsigned int i{ 0 }; i < mesh->mNumFaces; ++i) {
        totalIndices += mesh->mFaces[i].mNumIndices;
    }
	indices.reserve(totalIndices);
        
    for (unsigned int i{ 0 }; i < mesh->mNumVertices; ++i) {
        Vertex vertex{};
        setVertexBoneDataDefault(vertex);
        glm::vec3 pos{
            mesh->mVertices[i].x,
            mesh->mVertices[i].y,
            mesh->mVertices[i].z
        };
        vertex.position = pos;
        
        // Safe texture coordinate access
        if (mesh->HasTextureCoords(0)) {
            vertex.texUVCoords = {
                mesh->mTextureCoords[0][i].x,
                mesh->mTextureCoords[0][i].y,
            };
        }
        else {
            vertex.texUVCoords = { 0.0f, 0.0f };
        }
        
        vertices.push_back(vertex);
    }

    for (unsigned int i{ 0 }; i < mesh->mNumFaces; ++i) {
        for (unsigned int j{ 0 }; j < mesh->mFaces[i].mNumIndices; ++j) {
            indices.push_back(mesh->mFaces[i].mIndices[j]);
        }
    }

    if (mesh->mMaterialIndex >= 0) {
        aiMaterial* material{ scene->mMaterials[mesh->mMaterialIndex] };
        std::vector<Texture> diffuseTextures{ loadMaterialTextures(material, aiTextureType_DIFFUSE, scene) };
        textures.insert(textures.end(), diffuseTextures.begin(), diffuseTextures.end());
    }

    extractBoneWeightForVertices(vertices, mesh, scene);

    return Mesh{ vertices, indices, textures };
}

std::vector<Texture> Model::loadMaterialTextures(const aiMaterial* mat, aiTextureType type, const aiScene* scene) {
    std::vector<Texture> textures{};

    for (unsigned int i{ 0 }; i < mat->GetTextureCount(type); ++i) {
        aiString str{};
        mat->GetTexture(type, i, &str);
        bool skip{ false };
        for (std::size_t j{ 0 }; j < _cachedTextures.size(); ++j) {
            if (_cachedTextures[j].path == str.C_Str()) {
                textures.push_back(_cachedTextures[j]);
                skip = true;
                break;
            }
        }
        if (!skip) {
            GLuint textureId{};
			const aiTexture* embeddedTex{ scene->GetEmbeddedTexture(str.C_Str()) };
            if (embeddedTex) {
                textureId = textureFromEmbedded(embeddedTex);
            }
            else {
                textureId = textureFromFile(str.C_Str(), _directory);
			}
            Texture newTex{textureId, str.C_Str()};
            textures.push_back(newTex);
            _cachedTextures.push_back(newTex);
        }
    }
    return textures;
}

GLuint Model::textureFromFile(const std::string& path, const std::string& directory) {
    std::string filename{ directory + '/' + path };
    unsigned int textureID;
    glGenTextures(1, &textureID);
    int width, height, nChannels;
    unsigned char* data{ stbi_load(filename.c_str(), &width, &height, &nChannels, 0) };
    if (!data) {
        std::cerr << "Texture failed to load from path: " << filename << '\n';
        stbi_image_free(data);
        return textureID;
    }

    GLenum format{};
    switch (nChannels) {
    case 1:
        format = GL_RED;
        break;
    case 3:
        format = GL_RGB;
        break;
    case 4:
        format = GL_RGBA;
        break;
    default:
        format = GL_RGB;
        break;
    }

    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    return textureID;
}

GLuint Model::textureFromEmbedded(const aiTexture* aiTex) {
    GLuint textureID;
    glGenTextures(1, &textureID);

    int width, height, nChannels;
    unsigned char* data{ nullptr };

    if (aiTex->mHeight == 0) {
        data = stbi_load_from_memory(
            reinterpret_cast<unsigned char*>(aiTex->pcData),
            aiTex->mWidth,
            &width, &height, &nChannels, 0
        );
    }
    else {
        width = aiTex->mWidth;
        height = aiTex->mHeight;
        nChannels = 4;
        data = reinterpret_cast<unsigned char*>(aiTex->pcData);
    }

    if (!data) {
        std::cerr << "Model: failed to decode embedded texture." << '\n';
        return textureID;
    }

    GLenum format{};
    switch (nChannels) {
    case 1:
        format = GL_RED;
        break;
    case 3:
        format = GL_RGB;
        break;
    case 4:
        format = GL_RGBA;
        break;
    default:
        format = GL_RGB;
        break;
    }

    glBindTexture(GL_TEXTURE_2D, textureID);
    glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    if (aiTex->mHeight == 0) {
        stbi_image_free(data);
    }
    return textureID;
}
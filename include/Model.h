#pragma once

#include <string>
#include "Component.h"
#include "Mesh.h"
#include "Animation.h"
#include "Bone.h"
#include "Transform.h"

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

class Animation;
class Renderer;

class Model : public Component {
    friend class Animation;

    struct MeshInstance {
        Mesh mesh{};
        glm::mat4 transform{};
    };
private:
    std::unordered_map<std::string, std::unique_ptr<Animation>> _animationsMap{};
    Animation* _currAnimation{};
    Transform _transform{};

    std::vector<MeshInstance> _meshes{};
    std::vector<Texture> _cachedTextures{};
    std::string _directory{};

    void loadModel(const std::string& path);
    void processNode(const aiNode* node, const aiScene* scene, glm::mat4 transform);
    Mesh processMesh(const aiMesh* mesh, const aiScene* scene);
    std::vector<Texture> loadMaterialTextures(const aiMaterial* mat, aiTextureType type, const aiScene* scene);

    static GLuint textureFromFile(const std::string& path, const std::string& directory);
    static GLuint textureFromEmbedded(const aiTexture* tex);

    std::unordered_map<std::string, Bone::Info> _boneInfoMap{};
    int _boneNum{ 0 };

    void setVertexBoneDataDefault(Vertex& vertex);
    void extractBoneWeightForVertices(std::vector<Vertex>& vertices, const aiMesh* mesh, const aiScene* scene);
    void setVertexBoneData(Vertex& vertex, int boneID, float weight);
public:
	Model(const std::string& path, Transform transform={});

    void draw(Renderer& renderer) override;
    void update(float dt) override;

    void setAnimation(const std::string& animationName);
};
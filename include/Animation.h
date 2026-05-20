#pragma once

#include <glm/glm.hpp>
#include <string>
#include <vector>
#include <unordered_map>

#include "Bone.h"

class Renderer;
class Model;


class Animation {
public:
	struct AssimpNode {
		std::string name{};
		int numChildren{};
		glm::mat4 transformation{};
		std::vector<AssimpNode> children{};
	};
private:
	std::string _name{};
	float _duration{};
	float _ticksPerSecond{};
	std::vector<Bone> _bones{};
	AssimpNode _rootNode{};
	std::unordered_map<std::string, Bone::Info> _boneInfoMap{};
	float _currTime{};
	std::vector<glm::mat4> _finalBoneMatrices{};

	void readMissingBones(const aiAnimation* animation, Model& model);
	void readHierarchyData(AssimpNode& dest, aiNode* src);
	void calculateBoneTransform(AssimpNode* node, glm::mat4 parentTransform);
	Bone* findBone(const std::string& name);
public:
	Animation() = default;
	Animation(const aiScene* scene, const aiAnimation* animation, Model& model);

	void update(float dt);

	const std::vector<glm::mat4>& finalBoneMatrices() const { return _finalBoneMatrices; }
};
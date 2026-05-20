
#include "Animation.h"
#include "AssimpGLMHelpers.h"
#include "Object.h"
#include "Model.h"

#include <cmath>

Animation::Animation(const aiScene* scene, const aiAnimation* animation, Model& model) {
	if (scene != nullptr && animation != nullptr) {
		_name = animation->mName.C_Str();
		_duration = static_cast<float>(animation->mDuration);
		_ticksPerSecond = static_cast<float>(animation->mTicksPerSecond);
		_finalBoneMatrices.resize(C::Anim::maxBones, glm::mat4{ 1.0f });
		readMissingBones(animation, model);
		readHierarchyData(_rootNode, scene->mRootNode);
	}
}

void Animation::update(float dt) {
	_currTime = std::fmod(_currTime + _ticksPerSecond * dt, _duration);
	calculateBoneTransform(&_rootNode, glm::mat4{ 1.0f });
}

void Animation::calculateBoneTransform(AssimpNode* node, glm::mat4 parentTransform) {
	std::string nodeName{ node->name };
	glm::mat4 nodeTransform{ node->transformation };
	Bone* bone{ findBone(nodeName) };
	if (bone) {
		bone->update(_currTime);
		nodeTransform = bone->localTransform();
	}
	glm::mat4 globalTransformation{ parentTransform * nodeTransform };
	if (_boneInfoMap.find(nodeName) != _boneInfoMap.end()) {
		int idx{ _boneInfoMap[nodeName].id };
		glm::mat4 offset{ _boneInfoMap[nodeName].offset };
		_finalBoneMatrices[idx] = globalTransformation * offset;
	}

	for (int i{ 0 }; i < node->numChildren; ++i)
		calculateBoneTransform(&node->children[i], globalTransformation);
}

Bone* Animation::findBone(const std::string& name) {
	for (int i{ 0 }; i < _bones.size(); ++i) {
		if (_bones[i].name() == name)
			return &_bones[i];
	}
	return nullptr;
}

void Animation::readMissingBones(const aiAnimation* animation, Model& model) {
	int numChannels{ static_cast<int>(animation->mNumChannels) };
	_bones.reserve(numChannels);

	auto& modelBoneInfoMap{ model._boneInfoMap };
	int& boneNum{ model._boneNum };
	for (int i{ 0 }; i < numChannels; ++i) {
		aiNodeAnim* channel{ animation->mChannels[i] };
		std::string boneName{ channel->mNodeName.C_Str() };
		if (modelBoneInfoMap.find(boneName) == modelBoneInfoMap.end()) {
			modelBoneInfoMap[boneName].id = boneNum;
			boneNum++;
		}
		_bones.push_back(Bone{ boneName, modelBoneInfoMap[boneName].id, channel });
	}

	_boneInfoMap = modelBoneInfoMap;
}

void Animation::readHierarchyData(Animation::AssimpNode& dest, aiNode* src) {
	dest.name = src->mName.C_Str();
	dest.transformation = AssimpGLMHelpers::convert4x4Matrix(src->mTransformation);
	dest.numChildren = static_cast<int>(src->mNumChildren);
	for (int i{ 0 }; i < dest.numChildren; ++i) {
		AssimpNode newData{};
		readHierarchyData(newData, src->mChildren[i]);
		dest.children.push_back(newData);
	}
}
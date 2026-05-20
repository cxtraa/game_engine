
#include "Bone.h"
#include "AssimpGLMHelpers.h"

#include <glm/ext.hpp>

Bone::Bone(const std::string& name, int ID, const aiNodeAnim* channel) :
	_name(name),
	_id(ID),
	_localTransform(1.0f)
{
	_numPositions = channel->mNumPositionKeys;
	for (int posIdx{ 0 }; posIdx < _numPositions; ++posIdx) {
		aiVector3D aiPos{ channel->mPositionKeys[posIdx].mValue };
		float timeStamp{ static_cast<float>(channel->mPositionKeys[posIdx].mTime) };
		_positions.push_back({ AssimpGLMHelpers::convertVec3(aiPos), timeStamp });
	}
	_numRotations = channel->mNumRotationKeys;
	for (int rotIdx{ 0 }; rotIdx < _numRotations; ++rotIdx) {
		aiQuaternion aiRot{ channel->mRotationKeys[rotIdx].mValue };
		float timeStamp{ static_cast<float>(channel->mRotationKeys[rotIdx].mTime) };
		_rotations.push_back({ AssimpGLMHelpers::convertQuat(aiRot), timeStamp });
	}
	_numScales = channel->mNumScalingKeys;
	for (int sclIdx{ 0 }; sclIdx < _numScales; ++sclIdx) {
		aiVector3D aiScl{ channel->mScalingKeys[sclIdx].mValue };
		float timeStamp{ static_cast<float>(channel->mScalingKeys[sclIdx].mTime) };
		_scales.push_back({ AssimpGLMHelpers::convertVec3(aiScl), timeStamp });
	}
}

void Bone::update(float t) {
	glm::mat4 translation{ interpolatePosition(t) };
	glm::mat4 rotation{ interpolateRotation(t) };
	glm::mat4 scale{ interpolateScale(t) };
	_localTransform =  translation * rotation * scale;
}

int Bone::positionKeyFrameIdx(float t) const {
	for (int i{ 0 }; i < _numPositions - 1; ++i) {
		if (t < _positions[i + 1].timeStamp) {
			return i;
		}
	}
	return _numPositions - 2;
}

int Bone::rotationKeyFrameIdx(float t) const {
	for (int i{ 0 }; i < _numRotations - 1; ++i) {
		if (t < _rotations[i + 1].timeStamp) {
			return i;
		}
	}
	return _numRotations - 2;
}

int Bone::scaleKeyFrameIdx(float t) const {
	for (int i{ 0 }; i < _numScales - 1; ++i) {
		if (t < _scales[i + 1].timeStamp) {
			return i;
		}
	}
	return _numScales - 2;
}

float Bone::getScaleFactor(float t1, float t2, float t) {
	return (t - t1) / (t2 - t1);
}

glm::mat4 Bone::interpolatePosition(float t) const {
	if (_numPositions == 1) {
		return glm::translate(glm::mat4(1.0f), _positions[0].position);
	}
	int p0Idx{ positionKeyFrameIdx(t) };
	int p1Idx{ p0Idx + 1 };
	float scaleFactor{ getScaleFactor(_positions[p0Idx].timeStamp, _positions[p1Idx].timeStamp, t) };
	glm::vec3 finalPos{ glm::mix(_positions[p0Idx].position, _positions[p1Idx].position, scaleFactor) };
	return glm::translate(glm::mat4(1.0f), finalPos);
}

glm::mat4 Bone::interpolateRotation(float t) const {
	if (_numRotations == 1) {
		return glm::toMat4( glm::quat{_rotations[0].orientation} );
	}
	int r0Idx{ rotationKeyFrameIdx(t) };
	int r1Idx{ r0Idx + 1 };
	float scaleFactor{ getScaleFactor(_rotations[r0Idx].timeStamp, _rotations[r1Idx].timeStamp, t) };
	glm::quat finalRot{ glm::slerp(_rotations[r0Idx].orientation, _rotations[r1Idx].orientation, scaleFactor) };
	return glm::toMat4(finalRot);
}

glm::mat4 Bone::interpolateScale(float t) const {
	if (_numScales == 1) {
		return glm::scale(glm::mat4(1.0f), _scales[0].scale);
	}
	int s0Idx{ scaleKeyFrameIdx(t) };
	int s1Idx{ s0Idx + 1 };
	float scaleFactor{ getScaleFactor(_scales[s0Idx].timeStamp, _scales[s1Idx].timeStamp, t) };
	glm::vec3 finalScale{ glm::mix(_scales[s0Idx].scale, _scales[s1Idx].scale, scaleFactor) };
	return glm::scale(glm::mat4(1.0f), finalScale);
}
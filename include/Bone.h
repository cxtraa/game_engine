#pragma once

#include <vector>
#include <string>
#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <glm/gtx/quaternion.hpp>

#include <assimp/scene.h>

class Bone {
public:
	struct KeyPosition {
		glm::vec3 position{};
		float timeStamp{};
	};

	struct KeyRotation {
		glm::quat orientation{};
		float timeStamp{};
	};

	struct KeyScale {
		glm::vec3 scale{};
		float timeStamp{};
	};

	struct Info {
		int id;
		glm::mat4 offset;
	};
private:
	std::vector<KeyPosition> _positions{};
	std::vector<KeyRotation> _rotations{};
	std::vector<KeyScale> _scales{};

	int _numPositions{};
	int _numRotations{};
	int _numScales{};

	glm::mat4 _localTransform{ 1.0f };
	std::string _name{};
	int _id{};

	int positionKeyFrameIdx(float t) const;
	int rotationKeyFrameIdx(float t) const;
	int scaleKeyFrameIdx(float t) const;

	glm::mat4 interpolatePosition(float t) const;
	glm::mat4 interpolateRotation(float t) const;
	glm::mat4 interpolateScale(float t) const;
	static float getScaleFactor(float t1, float t2, float t);
public:
	Bone(const std::string& name, int ID, const aiNodeAnim* channel);
	void update(float t);

	glm::mat4 localTransform() const { return _localTransform; }
	std::string name() const { return _name; }
	int id() const { return _id; }
};
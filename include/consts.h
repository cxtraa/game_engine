#pragma once

#include <glm/glm.hpp>
#include <string>

extern const float PI;

namespace C {
	namespace Vec {
		extern const glm::vec3 unitX;
		extern const glm::vec3 unitY;
		extern const glm::vec3 unitZ;
	}
	namespace Screen {
		inline constexpr int width{ 1920 };
		inline constexpr int height{ 1080 };
		extern const std::string name;
	}
	namespace Shader {
		extern const std::string standardFragPath;
		extern const std::string standardVertPath;
		extern const std::string debugFragPath;
		extern const std::string debugVertPath;
		inline constexpr int maxTextures{ 5 };
	}
	namespace Player {
		extern const float forwardSpeed;
		extern const float sidewaysSpeed;
		extern const float backwardsSpeed;
		extern const float jumpSpeed;
	}
	namespace Camera {
		extern const float zoom;
		extern const float nearPlane;
		extern const float farPlane;
	}
	namespace Debug {
		extern const glm::vec3 wireframeColor;
		extern const bool showWireframe;
	}
	namespace SHG {
		inline constexpr float cellSize{ 1.0f };
	}
	namespace Physics {
		extern const glm::vec3 gravity;
	}
	namespace Anim {
		inline constexpr int maxBonesInfluence{ 4 };
		inline constexpr int maxBones{ 100 };
	}
}
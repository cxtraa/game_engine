#include "consts.h"

const float PI{ 3.14159f };

namespace C {
	namespace Vec {
		const glm::vec3 unitX{ 1.0f, 0.0f, 0.0f };
		const glm::vec3 unitY{ 0.0f, 1.0f, 0.0f };
		const glm::vec3 unitZ{ 0.0f, 0.0f, 1.0f };
	}
	namespace Screen {
		const std::string name{ "Game" };
	}
	namespace Shader {
		const std::string standardFragPath{ "./shaders/standardFrag.frag" };
		const std::string standardVertPath{ "./shaders/standardVert.vert" };
		const std::string debugFragPath{ "./shaders/wireframeFrag.frag" };
		const std::string debugVertPath{ "./shaders/wireframeVert.vert" };
	}
	namespace Player {
		const float forwardSpeed{ 3.0f };
		const float sidewaysSpeed{ 2.0f };
		const float backwardsSpeed{ 2.0f };
		const float jumpSpeed{ 3.0f };
	}
	namespace Camera {
		const float zoom{ 80.0f };
		const float nearPlane{ 0.1f };
		const float farPlane{ 100.0f };
	}
	namespace Debug {
		const glm::vec3 wireframeColor{ 1.0f, 1.0f, 1.0f };
		const bool showWireframe{ true };
	}
	namespace Physics {
		const glm::vec3 gravity{ 0.0f, 0.0f, -9.81f };
	}
}
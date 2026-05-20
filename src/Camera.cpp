
#include <spdlog/spdlog.h>
#include "Camera.h"
#include "Component.h"
#include "Scene.h"

void Camera::onAttach(Scene& activeScene) {
	if (activeScene.gameContext().cameraTarget) {
		spdlog::warn("Overriding camera target.");
	}
	activeScene.gameContext().cameraTarget = owner;
}
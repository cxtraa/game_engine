
#include "Camera.h"
#include "Component.h"
#include "Scene.h"

void Camera::onAttach(Scene* activeScene) {
	if (!activeScene) {
		return;
	}
	if (activeScene->gameContext().cameraTarget) {
		std::cerr << "Overriding camera target." << '\n';
	}
	activeScene->gameContext().cameraTarget = owner;
}
#pragma once

class Object;

struct GameContext {
	Object* player{};
	Object* cameraTarget{}; // Must have Camera attached to it!
};
#pragma once

class Object;
class Renderer;
class Scene;

class Component {
public:
	Object* owner{ nullptr };
	virtual void update(float deltaTime) {}
	virtual void draw(Renderer& renderer) {}
	virtual void onAttach(Scene* activeScene) {}

	virtual ~Component() = default;
};
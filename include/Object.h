#pragma once

#include <string>
#include <vector>
#include <memory>

#include "Transform.h"
#include "Component.h"
#include "Renderer.h"

class Scene;

class Object {
private:
	std::string _name{};
	Transform _transform{};
	bool _dynamic{ false }; // Does the object move or is it static?
	Scene* _scene{ nullptr };
	std::vector<std::unique_ptr<Component>> _components{};
public:
	Object(const std::string& id, const Transform & transform, bool staticWorld=false);

	virtual void update(float dt);
	virtual void draw(Renderer& renderer);

	Transform transform() const { return _transform; }
	std::string name() const { return _name; }
	bool isDynamic() const { return _dynamic; }
	void setScene(Scene* scene) { _scene = scene; }

	void move(glm::vec3 ds);
	void addYaw(float degrees);
	void addPitch(float degrees);
	void addRoll(float degrees);

	template<typename T>
	T* get() {
		for (auto& c : _components) {
			if (auto comp{ dynamic_cast<T*>(c.get()) }) {
				return comp;
			}
		}
		return nullptr;
	}

	template<typename T>
	std::vector<T*> getAll() {
		std::vector<T*> comps{};
		for (auto& c : _components) {
			if (auto comp{ dynamic_cast<T*>(c.get()) }) {
				comps.push_back(comp);
			}
		}
		return comps;
	}

	template<typename T, typename... Args>
	T* add(Args&&... args) {
		auto comp{ std::make_unique<T>(std::forward<Args>(args)...) };
		comp->owner = this;
		T* raw{ comp.get() };
		_components.push_back(std::move(comp));
		raw->onAttach(_scene);
		return raw;
	}
};
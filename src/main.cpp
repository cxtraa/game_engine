


#include "Object.h"
#include "SphereCollider.h"
#include "BoxCollider.h"
#include "FirstPersonCamera.h"
#include "ThirdPersonCamera.h"
#include "DefaultInputConfig.h"
#include "GravityInputConfig.h"
#include "Engine.h"
#include "Model.h"
#include "CollisionManager.h"
#include "JSONHelpers.h"
#include "RigidBody.h"
#include "CharacterAnimationController.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#ifndef UNIT_TESTING
int main() {
	Engine engine{};
	engine.setup();
	engine.setInputConfig(std::make_unique<GravityInputConfig>());

	engine.addScene("main", "./scenes/main_scene/scene.json");
	engine.setScene("main");

	Object player{ "player", Transform{glm::vec3{0.0f, 0.0f, 1.0f}}, false };
	// engine.ctx.player = &player;
	player.add<Model>("./models/animated_player/model.glb");
	player.add<ThirdPersonCamera>(10.0f, 0.1f, 100.0f, 1.0f, glm::vec3{0.0f, 0.0f, 1.5f});
	player.add<CapsuleCollider>(0.2f, 1.5f, Transform{ glm::vec3{0.0f, 0.0f, 0.8f} });
	player.add<RigidBody>(1.0f);
	player.add<CharacterAnimationController>();

	while (!glfwWindowShouldClose(engine.window())) {
		glClearColor(0.0f / 255.0f, 0.0f / 255.0f, 0.0f / 255.0f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

		engine.update();
		engine.draw();

		glfwSwapBuffers(engine.window());
		glfwPollEvents();
	}

	return 0;
}
#endif
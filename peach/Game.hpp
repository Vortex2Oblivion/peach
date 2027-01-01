#pragma once

#include "Scene.hpp"
#include "Sprite.hpp"
#include "eventpp/callbacklist.h"
#include "ui/Window.hpp"
#include "ui/Text.hpp"

namespace peach {

	class Game final {
	public:
		static void start(const std::shared_ptr<Scene> &initialScene);
		static void switchScene(const std::shared_ptr<Scene> &newScene);

		template<typename T = Sprite>
		static void add(const std::shared_ptr<T> &object) {
			scene->add(std::shared_ptr<Sprite>(object));
		}

		static void update(float delta);

		static void shutdown();

		static bool isSwitching();

		static std::shared_ptr<Scene> scene;
		static std::vector<std::shared_ptr<Camera>> cameras;
		static std::shared_ptr<Camera> defaultCamera;

		static eventpp::CallbackList<void(std::shared_ptr<Scene>)> preSceneCreate;
		static eventpp::CallbackList<void(std::shared_ptr<Scene>)> postSceneCreate;

	private:
		static void _switchScene(const std::shared_ptr<Scene> &newScene);

		static bool switching;
		static std::shared_ptr<Scene> nextScene;
		static ui::Window debugWindow;
		static std::shared_ptr<ui::Text> debugText;
	};
} // namespace peach

#pragma once

#include "Sprite.hpp"
#include "Scene.hpp"

namespace peach {
	class Game final {
	public:
		static void start(std::unique_ptr<Scene> initialScene);
		static void switchScene(std::unique_ptr<Scene> newScene);

		template<typename T = Sprite>
		static void add(const std::shared_ptr<T> &object) {
			scene->add(std::shared_ptr<Sprite>(object));
		}

		static void update(float delta);

		static void shutdown();

		static bool isSwitching();

		static std::unique_ptr<Scene> scene;
		static std::vector<std::shared_ptr<Camera>> cameras;
		static std::shared_ptr<Camera> defaultCamera;
	private:

		static void _switchScene(std::unique_ptr<Scene> newScene);

		static bool switching;
		static std::unique_ptr<Scene> nextScene;
	};
} // namespace peach

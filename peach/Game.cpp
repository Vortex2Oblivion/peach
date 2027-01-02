#include "Game.hpp"

#include <cfloat>
#include <format>

#include "Sprite.hpp"
#include "Text.hpp"
#include "imgui.h"
#include "math/Vector2.hpp"
#include "rlImGui.h"
#include "rlgl.h"
#include "sound/SoundManager.hpp"
#include "system/ProcessInfo.hpp"
#include "system/Window.hpp"
#include "ui/Text.hpp"
#include "utilities/Timer.hpp"
#include "utilities/Tween.hpp"
#include "utilities/Utilities.hpp"

namespace peach {
	std::shared_ptr<Scene> Game::scene;
	std::shared_ptr<Camera> Game::defaultCamera = nullptr;
	std::vector<std::shared_ptr<Camera>> Game::cameras = {};

	std::shared_ptr<Scene> Game::nextScene = nullptr;
	bool Game::switching = false;

	eventpp::CallbackList<void(std::shared_ptr<Scene>)> Game::preSceneCreate = eventpp::CallbackList<void(std::shared_ptr<Scene>)>();
	eventpp::CallbackList<void(std::shared_ptr<Scene>)> Game::postSceneCreate = eventpp::CallbackList<void(std::shared_ptr<Scene>)>();

	ui::Window Game::debugWindow = ui::Window(10, 10, "Debug");
	std::shared_ptr<ui::Text> Game::debugText = std::make_shared<ui::Text>();

	void Game::start(const std::shared_ptr<Scene> &initialScene) {
		rlImGuiSetup(true);
#ifdef IMGUI_HAS_DOCK
		ImGui::GetIO().ConfigFlags |= ImGuiConfigFlags_DockingEnable;
#endif
		scene = initialScene;
		defaultCamera = std::make_shared<Camera>();
		cameras = {defaultCamera};

		debugWindow.add(debugText);

		preSceneCreate(scene);
		scene->create();
		postSceneCreate(scene);

		while (!system::Window::shouldClose()) {
			update(GetFrameTime());
		}
	}

	void Game::switchScene(const std::shared_ptr<Scene> &newScene) {
		nextScene = newScene;
		switching = true;
	}

	void Game::_switchScene(const std::shared_ptr<Scene> &newScene) {
		scene->alive = false;
		scene->initialized = false;

		utilities::Timer::timers.clear();
		utilities::Tween::tweens.clear();

		Sprite::clearTextureCache();
		animation::AnimationController::clearFramesDataCache();
		sound::SoundManager::clearCache();

		cameras.clear();
		defaultCamera = std::make_shared<Camera>();
		cameras = {defaultCamera};

		scene = newScene;

		preSceneCreate(scene);
		scene->create();
		postSceneCreate(scene);

		switching = false;
		nextScene = nullptr;
	}

	void Game::shutdown() {
		scene->alive = false;

		nextScene.reset();
		scene.reset();
		cameras.clear();
		defaultCamera.reset();

		switching = false;

		Sprite::clearTextureCache();
		animation::AnimationController::clearFramesDataCache();
		sound::SoundManager::clearCache();

		rlImGuiShutdown();
	}

	bool Game::isSwitching() { return switching; }

	void Game::update(const float delta) {
		if (!scene->initialized || !scene->alive || switching) {
			return;
		}

		for (auto timer = utilities::Timer::timers.begin(); timer != utilities::Timer::timers.end();) {
			if ((*timer)->isRunning()) {
				(*timer)->update(delta);
			}
			if ((*timer)->isFinished()) {
				timer = utilities::Timer::timers.erase(timer);
			} else {
				++timer;
			}
		}

		for (auto tween = utilities::Tween::tweens.begin(); tween != utilities::Tween::tweens.end();) {
			if ((*tween)->isRunning()) {
				(*tween)->update(delta);
			}
			if ((*tween)->isFinished()) {
				tween = utilities::Tween::tweens.erase(tween);
			} else {
				++tween;
			}
		}

		sound::SoundManager::update(delta);
		scene->update(delta);

		rlImGuiBegin();

		for (const auto &camera: cameras) {
			if (camera == nullptr) {
				continue;
			}

			camera->update(delta);

			BeginTextureMode(camera->getRenderTexture());
			ClearBackground(camera->backgroundColor);
			BeginMode2D(camera->getCamera());
			for (const auto &member: scene->members) {
				if (!member->alive || member->camera != camera) {
					continue;
				}

				rlSetBlendFactorsSeparate(RL_SRC_ALPHA, RL_ONE_MINUS_SRC_ALPHA, RL_ONE, RL_ONE, RL_BLEND_EQUATION, RL_BLEND_EQUATION_ALPHA);
				BeginBlendMode(BLEND_CUSTOM_SEPARATE);
				member->draw(0.0f, 0.0f, camera);
				EndBlendMode();
			}

			if (camera->flashAlpha > 0.0f) {
				DrawTexturePro(camera->flashTexture, Rectangle{.x = 0.0f, .y = 0.0f, .width = 1.0f, .height = 1.0f},
							   Rectangle{.x = camera->target.x,
										 .y = camera->target.y,
										 .width = static_cast<float>(GetRenderWidth()),
										 .height = static_cast<float>(GetRenderHeight())},
							   math::Vector2::zero(), 0.0f, ColorAlpha(camera->flashColor, camera->flashAlpha));
			}

			EndMode2D();
			EndTextureMode();
		}

		BeginDrawing();
		ClearBackground(scene->backgroundColor);

#ifdef IMGUI_HAS_DOCK
		ImGui::DockSpaceOverViewport(0, nullptr, ImGuiDockNodeFlags_PassthruCentralNode);
#endif

		for (const auto &camera: cameras) {
			if (camera == nullptr) {
				continue;
			}


			BeginBlendMode(BLEND_ALPHA_PREMULTIPLY);
			for (const auto &shader: camera->shaders) {
				BeginShaderMode(shader->getShader());
				shader->updateSampler2DS();
			}
			DrawTextureRec(camera->getRenderTexture().texture,
						   Rectangle{.x = 0,
									 .y = 0,
									 .width = static_cast<float>(camera->getRenderTexture().texture.width),
									 .height = static_cast<float>(-camera->getRenderTexture().texture.height)},
						   Vector2Zero(), camera->color);
			for (size_t i = 0; i < camera->shaders.size(); i++) {
				EndShaderMode();
			}
			EndBlendMode();
		}

		debugText->setText(std::format(
				"FPS: {}\nDRAM: {} / {}\nVRAM: {}", GetFPS(), Utilities::formatBytes(system::ProcessInfo::getMemoryUsage()),
				Utilities::formatBytes(system::ProcessInfo::getMemoryPeak()), Utilities::formatBytes(Sprite::getEstimatedVRAMUsage())));
		debugWindow.update(delta);
		debugWindow.draw(0, 0, nullptr);

		rlImGuiEnd();

		EndDrawing();

		if (nextScene != nullptr) {
			_switchScene(nextScene);
		}
	}
} // namespace peach

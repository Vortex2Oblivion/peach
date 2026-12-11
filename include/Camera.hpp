#pragma once

#include <memory>
#include <vector>


#include "graphics/Shader.hpp"
#include "raylib.h"
#include "raymath.h"
#include "math/Vector2.hpp"

namespace peach {
	class Camera {
		friend class Sprite;
		friend class Game;

	public:
		Camera();
		~Camera();

		float angle = 0.0f;
		float zoom = 1.0f;
		float flashAlpha = 0.0f;
		float flashDuration = 0.0f;
		Color flashColor = BLANK;

		math::Vector2 target = math::Vector2::zero();
		math::Vector2 position = math::Vector2::zero();

		math::Vector2 follow = math::Vector2::zero();

		BlendMode blend = BLEND_ALPHA;

		Color backgroundColor = BLANK;
		Color color = WHITE;

		std::vector<std::shared_ptr<graphics::Shader>> shaders = {};

		void flash(Color col = WHITE, float duration = 1.0f);

		[[nodiscard]] bool containsPoint(float x, float y, float width, float height) const;

		[[nodiscard]] math::Vector2 getScreenToWorld(math::Vector2 pos) const;
		[[nodiscard]] math::Vector2 getWorldToScreen(math::Vector2 pos) const;

		[[nodiscard]] Camera2D getCamera() const;
		[[nodiscard]] RenderTexture getRenderTexture() const;

		void update(float delta);
	private:
		bool flashIn = false;
		Camera2D camera{};
		RenderTexture renderTexture{};
		Texture flashTexture{};
	};
} // namespace peach

#pragma once

#include <string>
#include <unordered_map>

#include "Camera.hpp"
#include "animation/AnimationController.hpp"
#include "graphics/Shader.hpp"
#include "math/Axes.hpp"
#include "math/Vector2.hpp"

namespace peach {
	class Object {
	public:
		explicit Object(float x = 0.0f, float y = 0.0f);
		virtual ~Object();

		bool drawHitbox = false;

		bool flipX = false;
		bool flipY = false;

		bool visible = true;

		float angle = 0.0f;
		float alpha = 1.0f;

		BlendMode blend = BLEND_ALPHA;

		bool alive = false;

		size_t ID = 0;
		math::Vector2 position = math::Vector2::zero();

		std::shared_ptr<Camera> camera = nullptr;

		Color color = WHITE;
		Color hitboxColor = BLUE;

		math::Vector2 origin = math::Vector2::zero();
		math::Vector2 offset = math::Vector2::zero();
		math::Vector2 scale = math::Vector2::one();
		math::Vector2 scrollFactor = math::Vector2::one();

		math::Vector2 velocity = math::Vector2::zero();
		math::Vector2 acceleration = math::Vector2::zero();
		math::Vector2 drag = math::Vector2::zero();
		math::Vector2 maxVelocity = math::Vector2(10000.0f, 10000.0f);

		Matrix matrix = MatrixIdentity();

		float angularVelocity = 0.0f;
		float angularAcceleration = 0.0f;
		float angularDrag = 0.0f;
		float maxAngular = 0.0f;

		Rectangle source = {};
		Rectangle dest = {};
		Rectangle hitbox = {};

		std::vector<std::shared_ptr<graphics::Shader>> shaders = {};


		[[nodiscard]] bool isOnScreen(const std::shared_ptr<Camera> &cam) const;
		[[nodiscard]] math::Vector2 getMidpoint() const;

		virtual void updateHitbox();
		void centerOrigin();
		void screenCenter(math::Axes axes = math::Axes::XY);
		void centerOn(Rectangle rect, math::Axes axes = math::Axes::XY);
		void centerOn(const std::shared_ptr<Object> &Object, math::Axes axes = math::Axes::XY);

		virtual void draw(float x, float y, const std::shared_ptr<Camera> &cam);
		virtual void update(float delta);
	protected:
		math::Vector2 rawPos = math::Vector2::zero();
		void updateMotion(float delta);
		virtual void prepareMatrix();
		virtual void drawToScreen();
		virtual void prepareToDraw();
	};
} // namespace peach

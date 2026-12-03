#pragma once

#include <string>
#include <unordered_map>

#include "Camera.hpp"
#include "animation/AnimationController.hpp"
#include "graphics/Shader.hpp"
#include "math/Axes.hpp"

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
		Vector2 position = Vector2Zero();

		std::shared_ptr<Camera> camera = nullptr;

		Color color = WHITE;
		Color hitboxColor = BLUE;

		Vector2 origin = Vector2Zero();
		Vector2 offset = Vector2Zero();
		Vector2 scale = Vector2One();
		Vector2 scrollFactor = Vector2One();

		Vector2 velocity = Vector2Zero();
		Vector2 acceleration = Vector2Zero();
		Vector2 drag = Vector2Zero();
		Vector2 maxVelocity = Vector2{.x = 10000.0f, .y = 10000.0f};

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
		[[nodiscard]] Vector2 getMidpoint() const;

		virtual void updateHitbox();
		void centerOrigin();
		void screenCenter(math::Axes axes = math::Axes::XY);
		void centerOn(Rectangle rect, math::Axes axes = math::Axes::XY);
		void centerOn(const std::shared_ptr<Object> &Object, math::Axes axes = math::Axes::XY);

		virtual void draw(float x, float y, const std::shared_ptr<Camera> &cam);
		virtual void update(float delta);
	protected:
		Vector2 rawPos = Vector2Zero();
		void updateMotion(float delta);
		virtual void prepareMatrix();
		virtual void drawToScreen() = 0;
		virtual void prepareToDraw() = 0;
	};
} // namespace peach

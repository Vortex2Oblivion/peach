#pragma once
#include <vector>

#include "peach/Object.hpp"

namespace peach::ui {
	class Object : public peach::Object {
	public:
		Object(float x, float y);

		~Object() override;

		virtual void add(const std::shared_ptr<Object> &child);

	protected:
		std::vector<std::shared_ptr<Object>> children = {};

		virtual bool begin();

		virtual void end();

		void drawToScreen() override;
	};
}

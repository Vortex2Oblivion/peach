#pragma once

#include "Object.hpp"
#include "eventpp/callbacklist.h"

namespace peach::ui {
	class Window : public Object {
	public:
		Window(float x, float y, const std::string &title, ImGuiWindowFlags flags = ImGuiWindowFlags_None);

		~Window() override;

		bool open = true;
		ImGuiWindowFlags flags = ImGuiWindowFlags_None;
		std::string title;
		eventpp::CallbackList<void(bool)> onVisibilityChange;

	protected:
		bool begin() override;
	};
}

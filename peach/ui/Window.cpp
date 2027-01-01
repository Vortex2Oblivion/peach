#include "Window.hpp"

namespace peach::ui {
	Window::Window(const float x, const float y, const std::string &title,
	               const ImGuiWindowFlags flags) : Object(x, y) {
		this->flags = flags;
		this->title = title;
	}

	Window::~Window() = default;

	bool Window::begin() {
		ImGui::SetNextWindowPos(static_cast<ImVec2>(position), ImGuiCond_FirstUseEver);
		const bool wasOpen = open;
		const bool begin = ImGui::Begin(title.c_str(), &open, flags);
		if (open != wasOpen) {
			onVisibilityChange(open);
		}
		return begin;
	}
}

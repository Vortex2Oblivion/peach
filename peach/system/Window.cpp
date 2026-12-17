#include "peach/system/Window.hpp"
#include "peach/system/OS.hpp"

#include "raylib.h"

namespace peach::system::Window {
	void open(const int width, const int height, const std::string &title) {
		InitWindow(width, height, title.c_str());
#ifdef PEACH_MACOS
		OS::fixWindowColorSpace();
#elif PEACH_WINDOWS
		OS::setDarkMode();
#endif
	}

	void close() {
		CloseWindow();
	}

	bool shouldClose() {
		return WindowShouldClose();
	}

	bool isReady() {
		return IsWindowReady();
	}

	bool isFullscreen() {
		return IsWindowFullscreen();
	}

	bool isMaximized() {
		return IsWindowMaximized();
	}

	bool isMinimized() {
		return IsWindowMinimized();
	}

	bool isFocused() {
		return IsWindowFocused();
	}

	bool isResized() {
		return IsWindowResized();
	}

	bool isState(const ConfigFlags flag) {
		return IsWindowState(flag);
	}

	void setState(const ConfigFlags flags) {
		SetWindowState(flags);
	}

	void clearState(const ConfigFlags flags) {
		ClearWindowState(flags);
	}

	void toggleFullscreen() {
		ToggleFullscreen();
	}

	void toggleBorderless() {
		ToggleBorderlessWindowed();
	}

	void maximize() {
		MaximizeWindow();
	}

	void minimize() {
		MinimizeWindow();
	}

	void restore() {
		RestoreWindow();
	}

	void setIcon(const Image &icon) {
		SetWindowIcon(icon);
	}

	void setIcon(std::vector<Image> icon) {
		SetWindowIcons(icon.data(), static_cast<int>(icon.size()));
	}

	void setTitle(const std::string &title) {
		SetWindowTitle(title.c_str());
	}

	void setPosition(const int x, const int y) {
		SetWindowPosition(x, y);
	}

	void setMonitor(const int monitor) {
		SetWindowMonitor(monitor);
	}

	void setMinSize(const int width, const int height) {
		SetWindowMinSize(width, height);
	}

	void setMaxSize(const int width, const int height) {
		SetWindowMaxSize(width, height);
	}

	void setSize(const int width, const int height) {
		SetWindowSize(width, height);
	}

	void setOpacity(const float opacity) {
		SetWindowOpacity(opacity);
	}

	void setFocused() {
		SetWindowFocused();
	}

	void *getHandle() {
		return GetWindowHandle();
	}
}

#pragma once

#include <string>
#include <vector>

#include "raylib.h"

namespace peach::system::Window {
	void open(int width, int height, const std::string &title);

	void close();

	bool shouldClose();

	bool isReady();

	bool isFullscreen();

	bool isHidden();

	bool isMinimized();

	bool isMaximized();

	bool isFocused();

	bool isResized();

	bool isState(ConfigFlags flag);

	void setState(ConfigFlags flags);

	void clearState(ConfigFlags flags);

	void toggleFullscreen();

	void toggleBorderless();

	void maximize();

	void minimize();

	void restore();

	void setIcon(const Image &icon);

	void setIcon(std::vector<Image> icon);

	void setTitle(const std::string &title);

	void setPosition(int x, int y);

	void setMonitor(int monitor);

	void setMinSize(int width, int height);

	void setMaxSize(int width, int height);

	void setSize(int width, int height);

	void setOpacity(float opacity);

	void setFocused();

	void *getHandle();
}

#include "peach/Game.hpp"
#include "MyScene.hpp"
#include "peach/system/Window.hpp"

using namespace peach;

int main() {
	system::Window::open(1280, 720, "Peach Test");
	Game::start(std::make_unique<MyScene>());
	system::Window::close();
	return 0;
}

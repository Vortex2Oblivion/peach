#include "Game.hpp"
#include "MyScene.hpp"
#include "system/AudioDevice.hpp"
#include "system/Window.hpp"

using namespace peach;


int main() {
	system::Window::open(1280, 720, "Peach Test");
	system::AudioDevice::open();
	Game::start(std::make_unique<MyScene>());
	return 0;
}

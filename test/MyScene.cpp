#include "MyScene.hpp"

#include "peach/ui/Object.hpp"
#include "peach/ui/Window.hpp"


void MyScene::create() {
	Scene::create();

	const auto test = std::make_shared<ui::Window>(0, 0, "Window");
	test->angle = 45.0f;
	add(test);

}

void MyScene::update(float delta)
{
}

#include "MyScene.hpp"

void MyScene::create() {
	Scene::create();
	const auto mySprite = std::make_shared<Sprite>();
	mySprite->makeTexture(200, 200, RED);
	mySprite->screenCenter();
	add(mySprite);
}

#include "MyScene.hpp"

#include "Text.hpp"

void MyScene::create() {
	Scene::create();
	const auto mySprite = std::make_shared<Sprite>();
	mySprite->makeTexture(200, 200, RED);
	mySprite->screenCenter();
	mySprite->drawHitbox = true;
	add(mySprite);

	text = std::make_shared<Text>(0.0, 0.0, "hi text");
	text->screenCenter();
	text->drawHitbox = true;
	add(text);

}

void MyScene::update(float delta)
{
	text->scale.x = cos(GetTime()) + 1.5;
	text->scale.y = sin(GetTime()) + 1.5;
	text->angle = tan(GetTime()) * 15.0f;

}

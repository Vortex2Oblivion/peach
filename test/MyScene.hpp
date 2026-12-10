#pragma once

#include "Scene.hpp"
#include "Text.hpp"

using namespace peach;

class MyScene : public Scene
{
public:
    void update(float delta) override;
protected:
    std::shared_ptr<Text> text = nullptr;
    void create() override;
};

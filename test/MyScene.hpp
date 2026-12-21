#pragma once

#include "peach/Scene.hpp"
#include "peach/Text.hpp"

using namespace peach;

class MyScene : public Scene
{
public:
    void update(float delta) override;
protected:
    std::shared_ptr<Text> text = nullptr;
    void create() override;
};

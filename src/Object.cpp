#include "Object.hpp"

#include "Game.hpp"
#include "rlgl.h"

namespace peach
{
    Object::Object(const float x, const float y)
    {
        position = Vector2{.x = x, .y = y};
        camera = Game::defaultCamera;
        alive = true;
    }

    Object::~Object()
    {
        alive = false;
    };


    void Object::updateHitbox()
    {
        hitbox.width = abs(dest.width == 0 ? source.width : dest.width);
        hitbox.height = abs(dest.height == 0 ? source.height : dest.height);


        hitbox.width *= abs(scale.x);
        hitbox.height *= abs(scale.y);

        centerOrigin();
    }

    void Object::centerOrigin()
    {
        origin.x = (hitbox.width / scale.x / 2.0f);
        origin.y = (hitbox.height / scale.y / 2.0f);
    }

    void Object::update(const float delta)
    {
        updateMotion(delta);
    }

    bool Object::isOnScreen(const std::shared_ptr<Camera>& cam) const
    {
        const auto [x, y] = cam->getWorldToScreen(Vector2{.x = rawPos.x, .y = rawPos.y});
        return cam->containsPoint(x, y, dest.width * scale.x, dest.height * scale.y);
    }

    void Object::screenCenter(const math::Axes axes)
    {
        switch (axes)
        {
        case math::Axes::X:
            position.x = (static_cast<float>(GetRenderWidth()) - hitbox.width) / 2.0f;
            break;
        case math::Axes::Y:
            position.y = (static_cast<float>(GetRenderHeight()) - hitbox.height) / 2.0f;
            break;
        default:
            screenCenter(math::Axes::X);
            screenCenter(math::Axes::Y);
            break;
        }
    }

    void Object::centerOn(const Rectangle rect, const math::Axes axes)
    {
        switch (axes)
        {
        case math::Axes::X:
            position.x = rect.x + (rect.width - hitbox.width) / 2.0f;
            break;
        case math::Axes::Y:
            position.y = rect.y + (rect.height - hitbox.height) / 2.0f;
            break;
        default:
            centerOn(rect, math::Axes::X);
            centerOn(rect, math::Axes::Y);
            break;
        }
    }


    void Object::centerOn(const std::shared_ptr<Object>& Object, const math::Axes axes)
    {
        centerOn(
            Rectangle{
                .x = Object->position.x, .y = Object->position.y, .width = Object->hitbox.width,
                .height = Object->hitbox.height
            },
            axes);
    }

    Vector2 Object::getMidpoint() const
    {
        return position + offset + Vector2{.x = hitbox.width / 2.0f, .y = hitbox.height / 2.0f} -
            Vector2{.x = 1280.0 / 2.0f, .y = 720.0f / 2.0f};
    }

    void Object::prepareMatrix()
    {
        matrix *= MatrixTranslate(-origin.x, -origin.y, 0.0f);
        matrix *= MatrixScale(scale.x, scale.y, 1.0f);
        matrix *= MatrixRotateZ(angle * DEG2RAD);
        matrix *= MatrixTranslate(rawPos.x, rawPos.y, 0.0f);

        if (flipX)
        {
            matrix *= MatrixTranslate(origin.x * 2.0f, 0.0f, 0.0f);
        }
        if (flipY)
        {
            matrix *= MatrixTranslate(0.0f, origin.y * 2.0f, 0.0f);
        }
    }


    void Object::draw(const float x, const float y, const std::shared_ptr<Camera>& cam)
    {
        if (!visible)
        {
            return;
        }

        auto [offsetX, offsetY] = Vector2Rotate(offset * scale, angle * DEG2RAD);
        rawPos = Vector2{.x = position.x + offsetX + x + origin.x, .y = position.y + offsetY + y + origin.y};

        prepareToDraw();

        rawPos.x += -cam->target.x * (scrollFactor.x - 1.0f);
        rawPos.y += -cam->target.y * (scrollFactor.y - 1.0f);

        if (!isOnScreen(cam))
        {
            return;
        }

        if (blend != BLEND_ALPHA)
        {
            BeginBlendMode(blend);
        }
        for (const auto& shader : shaders)
        {
            BeginShaderMode(shader->getShader());
        }


        rlPushMatrix();

        if (flipX || flipY)
        {
            rlDrawRenderBatchActive();
            rlDisableBackfaceCulling();
        }

        matrix = MatrixIdentity();
        prepareMatrix();

        rlMultMatrixf(MatrixToFloat(matrix));

        drawToScreen();

        if (flipX || flipY)
        {
            rlDrawRenderBatchActive();
            rlEnableBackfaceCulling();
        }

        for (size_t i = 0; i < shaders.size(); i++)
        {
            EndShaderMode();
        }
        if (blend != BLEND_ALPHA)
        {
            EndBlendMode();
        }
        rlPopMatrix();

        if (drawHitbox)
        {
            DrawRectanglePro(Rectangle{
                                 .x = rawPos.x + hitbox.x,
                                 .y = rawPos.y  + hitbox.y,
                                 .width = hitbox.width,
                                 .height = hitbox.height
                             },
                             origin, angle, ColorAlpha(hitboxColor, 0.5f * alpha));
        }
    }


    void Object::updateMotion(const float delta)
    {
        float velocityDelta =
            0.5f * (utilities::CoolUtil::computeVelocity(angularVelocity, angularAcceleration, angularDrag, maxAngular,
                                                         delta) -
                angularVelocity);
        angularVelocity += velocityDelta;
        angle += angularVelocity * delta;
        angularVelocity += velocityDelta;

        velocityDelta =
            0.5f * (utilities::CoolUtil::computeVelocity(velocity.x, acceleration.x, drag.x, maxVelocity.x, delta) -
                velocity.x);
        velocity.x += velocityDelta;
        float _delta = velocity.x * delta;
        velocity.x += velocityDelta;
        position.x += _delta;

        velocityDelta =
            0.5f * (utilities::CoolUtil::computeVelocity(velocity.y, acceleration.y, drag.y, maxVelocity.y, delta) -
                velocity.y);
        velocity.y += velocityDelta;
        _delta = velocity.y * delta;
        velocity.y += velocityDelta;
        position.y += _delta;
    }

    void Object::drawToScreen()
    {

    }

    void Object::prepareToDraw()
    {

    }
} // namespace peach

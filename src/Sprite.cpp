#include "Sprite.hpp"

#include <ranges>

namespace peach
{
    std::unordered_map<std::string, Texture> Sprite::textureCache = {};

    Sprite::Sprite(const float x, const float y) : Object(x, y), animation(this)
    {
    }

    Sprite::~Sprite() = default;


    bool Sprite::loadTexture(const std::string &path) {
        if (textureCache.contains(path)) {
            texture = textureCache[path];
            source = {.x = 0.0f, .y = 0.0f, .width = static_cast<float>(texture.width), .height = static_cast<float>(texture.height)};
            updateHitbox();
            return true;
        }
        if (FileExists(path.c_str())) {
            textureCache[path] = LoadTexture(path.c_str());
            loadTexture(path);
            setAntialiasing(antialiasing);
            setTextureWrap(TEXTURE_WRAP_CLAMP);
            return true;
        }
        return false;
    }

    void Sprite::makeTexture(const int width, const int height, const Color textureColor) {
        const std::string imageKey = TextFormat("%d,%d,%d", width, height, ColorToInt(textureColor));

        if (textureCache.contains(imageKey)) {
            texture = textureCache[imageKey];
            source = {.x = 0.0f, .y = 0.0f, .width = static_cast<float>(texture.width), .height = static_cast<float>(texture.height)};
            updateHitbox();
            setAntialiasing(antialiasing);
            return;
        }
        const Image image = GenImageColor(width, height, textureColor);
        const auto _texture = LoadTextureFromImage(image);
        textureCache[imageKey] = _texture;
        UnloadImage(image);
        makeTexture(width, height, textureColor);
    }

    void Sprite::centerOffsets()
    {
        if (getCurrentAnimation() != nullptr && !getCurrentAnimation()->frames.empty())
        {
            const auto _dest = getCurrentAnimation()->frames[getCurrentAnimation()->currentFrame].dest;
            offset.x = -(_dest.width - hitbox.width) / 2.0f;
            offset.y = -(_dest.height - hitbox.height) / 2.0f;
        }
    }

    void Sprite::updateHitbox()
    {
        if (getCurrentAnimation() != nullptr && !getCurrentAnimation()->frames.empty()) {
            hitbox.width = getCurrentAnimation()->frames[getCurrentAnimation()->currentFrame].dest.width;
            hitbox.height = getCurrentAnimation()->frames[getCurrentAnimation()->currentFrame].dest.height;
        } else {
            hitbox.width = abs(dest.width == 0 ? source.width : dest.width);
            hitbox.height = abs(dest.height == 0 ? source.height : dest.height);
        }

        hitbox.width *= abs(scale.x);
        hitbox.height *= abs(scale.y);

        centerOrigin();
    }

    std::shared_ptr<animation::Animation> Sprite::getCurrentAnimation() const
    {
        std::vector<animation::Frame> blankFrames = {};
        return animation.currentAnimation == nullptr
                   ? std::make_shared<animation::Animation>(blankFrames, "", 0)
                   : animation.currentAnimation;
    }

    void Sprite::setAntialiasing(const bool enable)
    {
        this->antialiasing = enable;
        if (enable)
        {
            SetTextureFilter(texture, TEXTURE_FILTER_BILINEAR);
        }
        else
        {
            SetTextureFilter(texture, TEXTURE_FILTER_POINT);
        }
    }

    bool Sprite::getAntialiasing() const { return antialiasing; }

    void Sprite::setTextureWrap(const TextureWrap wrap)
    {
        textureWrap = wrap;
        SetTextureWrap(texture, wrap);
    }

    TextureWrap Sprite::getTextureWrap() const { return textureWrap; }

    void Sprite::update(const float delta)
    {
        animation.update(delta);
        Object::update(delta);
    }

    void Sprite::draw(const float x, const float y, const std::shared_ptr<Camera>& cam)
    {
        if (!IsTextureValid(texture))
        {
            return;
        }
        Object::draw(x, y, cam);
    }

    void Sprite::drawToScreen()
    {
        DrawTexturePro(texture, source, dest, Vector2Zero(), 0.0f, ColorAlpha(color, alpha));
    }

    void Sprite::prepareToDraw()
    {
        dest = {.x = 0.0f, .y = 0.0f, .width = source.width, .height = source.height};
        if (getCurrentAnimation() != nullptr && !getCurrentAnimation()->frames.empty())
        {
            auto [_source, _dest, _name, rotated] = getCurrentAnimation()->frames[getCurrentAnimation()->currentFrame];
            this->source = _source;
            dest.width = source.width;
            dest.height = source.height;
            auto [destX, destY] = Vector2Rotate(Vector2{.x = _dest.x, .y = _dest.y}, angle * DEG2RAD) * scale;
            rawPos.x += destX;
            rawPos.y += destY;
            auto [frameOffsetX, frameOffsetY] = Vector2Rotate(Vector2{
                                                                  .x = animation.animationOffsets[getCurrentAnimation()
                                                                      ->name].x,
                                                                  .y = animation.animationOffsets[getCurrentAnimation()
                                                                      ->name].y
                                                              },
                                                              angle * DEG2RAD) *
                scale;
            rawPos.x -= flipX ? -frameOffsetX : frameOffsetX;
            rawPos.y -= flipY ? -frameOffsetY : frameOffsetY;
        }
    }

    void Sprite::prepareMatrix()
    {
        animation.getCurrentFrame().prepareMatrix(matrix, angle, flipX, flipY);
        Object::prepareMatrix();
    }

    void Sprite::precacheTexture(const std::string& path)
    {
        if (!textureCache.contains(path))
        {
            textureCache[path] = LoadTexture(path.c_str());
        }
    }


    void Sprite::clearTextureCache()
    {
        for (const auto& val : textureCache | std::views::values)
        {
            UnloadTexture(val);
        }
        textureCache.clear();
    }

    size_t Sprite::getEstimatedVRAMUsage()
    {
        size_t vram = 0;
        for (const auto& val : textureCache | std::views::values)
        {
            vram += GetPixelDataSize(val.width, val.height, val.format);
        }
        return vram;
    }
} // namespace peach

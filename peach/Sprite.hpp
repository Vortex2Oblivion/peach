#pragma once
#include "Object.hpp"

namespace peach
{
    class Sprite : public Object
    {
    public:
        explicit Sprite(float x = 0.0f, float y = 0.0f);
        ~Sprite() override;

        animation::AnimationController animation;

        Texture texture = {};

        static size_t getEstimatedVRAMUsage();

        bool loadTexture(const std::string& path);
        void makeTexture(int width, int height, Color textureColor);

        void centerOffsets();
        void updateHitbox() override;

        [[nodiscard]] std::shared_ptr<animation::Animation> getCurrentAnimation() const;

        void setTextureWrap(TextureWrap wrap);
        [[nodiscard]] TextureWrap getTextureWrap() const;

        void setAntialiasing(bool enable);
        [[nodiscard]] bool getAntialiasing() const;

        static void clearTextureCache();
        static void precacheTexture(const std::string& path);

        void update(float delta) override;
        void draw(float x, float y, const std::shared_ptr<Camera>& cam) override;

    protected:
        static std::unordered_map<std::string, Texture> textureCache;
        bool antialiasing = true;
        TextureWrap textureWrap = TEXTURE_WRAP_CLAMP;
        void prepareMatrix() override;
        void drawToScreen() override;
        void prepareToDraw() override;
    };
} // namespace peach

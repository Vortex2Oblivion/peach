#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "Animation.hpp"
#include "raylib.h"
#include "peach/math/Vector2.hpp"

namespace peach
{
    class Sprite;
}

namespace peach::animation
{
    class AnimationController
    {
    public:
        explicit AnimationController(Sprite* parent);
        ~AnimationController();

        std::unordered_map<std::string, std::shared_ptr<Animation>> animations = {};
        std::unordered_map<std::string, Vector2> animationOffsets = {};
        std::shared_ptr<Animation> currentAnimation = nullptr;

        void loadSparrow(const std::string& path);
        void loadPacker(const std::string& path);
        void addByRects(const std::string& name, const std::vector<Rectangle>& rects, uint8_t framerate = 24,
                        bool looped = false);
        void addByPrefix(const std::string& name, const std::string& prefix, uint8_t framerate = 24,
                         bool looped = false,
                         const std::vector<uint8_t>& indices = {});
        void addOffset(const std::string& name, float x, float y);
        void addOffset(const std::string& name, math::Vector2 offset);
        void swap(const std::string& a, const std::string& b);

        void play(const std::string& name, bool force = false);
        void update(float delta) const;

        bool isFinished() const;

        Frame getCurrentFrame() const;

        static void clearFramesDataCache();

    protected:
        std::vector<Frame> framesData = {};
        static std::unordered_map<std::string, std::vector<Frame>> framesDataCache;
        Sprite* parent = nullptr;

        void updateParentHitbox() const;
    };
} // namespace peach::game

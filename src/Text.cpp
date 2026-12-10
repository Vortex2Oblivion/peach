#include "Text.hpp"

#include <ranges>

namespace peach
{
    std::unordered_map<std::filesystem::path, Font> Text::fontCache = {};

    Text::Text(const float x, const float y, const std::string& text) : Object(x, y) { setText(text); }

    Text::~Text() = default;

    std::string Text::getText() { return text; }

    void Text::setText(const std::string& newText)
    {
        this->text = newText;
        const auto [x, y] = MeasureTextEx(font, getText().c_str(), size, spacing);
        source.width = x;
        source.height = y;
        updateHitbox();
    }

    void Text::loadFont(const std::filesystem::path& path)
    {
        if (fontCache.contains(path))
        {
            font = fontCache[path];
            return;
        }
        if (FileExists(path.string().c_str()))
        {
            fontCache[path] = LoadFont(path.string().c_str());
            loadFont(path);
            updateHitbox();
        }
    }

    void Text::prepareToDraw()
    {
        const auto [x, y] = MeasureTextEx(font, getText().c_str(), size, spacing);
        dest = Rectangle{.x = 0.0f, .y = 0.0f, .width = x, .height = y};
    }

    void Text::drawToScreen()
    {
        if (borderSize != 0.0f)
        {
            for (uint8_t i = 0; i < 8; i++)
            {
                auto _borderSize = borderSize;

                if (i % 2 == 1)
                {
                    _borderSize = hypot(borderSize, borderSize);
                }

                const float rad = static_cast<float>(i) / 8.0f * PI * 2.0f;

                DrawTextPro(font, text.c_str(), Vector2{.x = cos(rad) * _borderSize, .y = sin(rad) * _borderSize},
                            Vector2Zero(), 0.0f, size,
                            spacing, borderColor);
            }
        }

        DrawTextPro(font, text.c_str(), Vector2Zero(), Vector2Zero(), 0.0f, size, spacing, color);
    }

    void Text::clearFontCache()
    {
        for (const auto& val : fontCache | std::views::values)
        {
            UnloadFont(val);
        }
        fontCache.clear();
    }
} // namespace peach

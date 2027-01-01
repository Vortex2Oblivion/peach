#pragma once

#include "Sprite.hpp"

namespace peach {
	class Text : public Object {
	public:
		static std::unordered_map<std::filesystem::path, Font> fontCache;
		explicit Text(float x = 0.0f, float y = 0.0f, const std::string &text = "");
		~Text() override;

		float size = 24.0f;
		float spacing = 1.0f;
		float borderSize = 0.0f;

		Color borderColor = BLACK;

		void loadFont(const std::filesystem::path &path);
		std::string getText();
		virtual void setText(const std::string &newText);

		static void clearFontCache();

	protected:
		void drawToScreen() override;
		void prepareToDraw() override;
		std::string text;
		Font font = GetFontDefault();
		static std::unordered_map<std::string, Texture> textureCache;
	};
} // namespace peach

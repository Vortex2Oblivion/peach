#pragma once

#include "Object.hpp"

#ifndef FONT_TTF_DEFAULT_SIZE
#define FONT_TTF_DEFAULT_SIZE 32 // TTF font generation default char size (char-height)
#endif
#ifndef FONT_TTF_DEFAULT_NUMCHARS
#define FONT_TTF_DEFAULT_NUMCHARS 95 // TTF font generation default charset: 95 glyphs (ASCII 32..126)
#endif

namespace peach {
	class Text : public Object {
	public:
		explicit Text(float x = 0.0f, float y = 0.0f, const std::string &text = "");
		~Text() override;

		float size = 24.0f;
		float spacing = 1.0f;
		float borderSize = 0.0f;

		Color borderColor = BLACK;

		std::string getText();
		virtual void setText(const std::string &newText);

		void loadFont(const std::filesystem::path &path, int fontSize = FONT_TTF_DEFAULT_SIZE);
		void loadCodepoints(const std::string &codepoints);

	protected:
		void drawToScreen() override;
		void prepareToDraw() override;
		std::string text;
		Font font = GetFontDefault();
		int *codepoints = nullptr;
		int codepointCount = FONT_TTF_DEFAULT_NUMCHARS;
	};
} // namespace peach

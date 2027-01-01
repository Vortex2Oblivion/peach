#include "Text.hpp"

#include <ranges>

namespace peach {
	Text::Text(const float x, const float y, const std::string &text) : Object(x, y) { Text::setText(text); }

	Text::~Text() { UnloadFont(font); };

	std::string Text::getText() { return text; }

	void Text::setText(const std::string &newText) {
		this->text = newText;
		const auto [x, y] = MeasureTextEx(font, getText().c_str(), size, spacing);
		source.width = x;
		source.height = y;
		updateHitbox();
	}

	void Text::loadFont(const std::filesystem::path &path, const int fontSize) {
		font = LoadFontEx(path.string().c_str(), fontSize, codepoints, codepointCount);
		setText(text);
	}

	static int *codepointRemoveDuplicates(const int *codepoints, const int codepointCount, int *codepointsResultCount) {
		int codepointsNoDupsCount = codepointCount;
		const auto codepointsNoDups = static_cast<int *>(RL_CALLOC(codepointCount, sizeof(int)));
		memcpy(codepointsNoDups, codepoints, codepointCount * sizeof(int));

		// Remove duplicates
		for (int i = 0; i < codepointsNoDupsCount; i++) {
			for (int j = i + 1; j < codepointsNoDupsCount; j++) {
				if (codepointsNoDups[i] == codepointsNoDups[j]) {
					for (int k = j; k < codepointsNoDupsCount - 1; k++)
						codepointsNoDups[k] = codepointsNoDups[k + 1];

					codepointsNoDupsCount--;
					j--;
				}
			}
		}

		// NOTE: The size of codepointsNoDups is the same as original array but
		// only required positions are filled (codepointsNoDupsCount)

		*codepointsResultCount = codepointsNoDupsCount;
		return codepointsNoDups;
	}

	void Text::loadCodepoints(const std::string &codepointsStr) {
		int *_codepoints = LoadCodepoints(codepointsStr.c_str(), &codepointCount);

		int codepointsNoDupsCount = 0;
		int *codepointsNoDups = codepointRemoveDuplicates(_codepoints, codepointCount, &codepointsNoDupsCount);
		UnloadCodepoints(_codepoints);
		this->codepoints = codepointsNoDups;
	}

	void Text::prepareToDraw() {
		const auto [x, y] = MeasureTextEx(font, getText().c_str(), size, spacing);
		dest = Rectangle{.x = 0.0f, .y = 0.0f, .width = x, .height = y};
	}

	void Text::drawToScreen() {
		if (borderSize != 0.0f) {
			for (uint8_t i = 0; i < 8; i++) {
				auto _borderSize = borderSize;

				if (i % 2 == 1) {
					_borderSize = hypot(borderSize, borderSize);
				}

				const float rad = static_cast<float>(i) / 8.0f * PI * 2.0f;

				DrawTextPro(font, text.c_str(), Vector2{.x = cos(rad) * _borderSize, .y = sin(rad) * _borderSize}, Vector2Zero(), 0.0f,
							size, spacing, borderColor);
			}
		}

		DrawTextPro(font, text.c_str(), Vector2Zero(), Vector2Zero(), 0.0f, size, spacing, color);
	}
} // namespace peach

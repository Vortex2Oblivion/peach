#include "Text.hpp"

namespace peach::ui {
	TextImpl::TextImpl(const float x, const float y, const std::string &text) : Text(x, y, text) {}
	TextImpl::~TextImpl() = default;

	void TextImpl::drawToScreen() {
		ImGui::Text(text.c_str(), "");
	}

	void TextImpl::setText(const std::string &text) {
		this->text = text;
	}

	Text::Text(const float x, const float y, const std::string &text) : Object(x, y), _text(x, y, text) {
		setText(text);
	}

	Text::~Text() = default;

	void Text::setText(const std::string &text) {
		_text.setText(text);
	}

	bool Text::begin() {
		_text.draw(0, 0, nullptr);
		return true;
	}

	void Text::end() {}
} // namespace peach::ui

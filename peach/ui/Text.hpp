#pragma once

#include "Object.hpp"
#include "peach/Text.hpp"

namespace peach::ui {

	class TextImpl : public Text {
	public:
		explicit TextImpl(float x = 0.0f, float y = 0.0f, const std::string &text = "");
		~TextImpl() override;

		void setText(const std::string &text) override;

	protected:
		void drawToScreen() override;
	};

	class Text : public Object {
	public:
		explicit Text(float x = 0.0f, float y = 0.0f, const std::string &text = "");
		~Text() override;

		void setText(const std::string &text);

	protected:
		bool begin() override;
		void end() override;

	private:
		TextImpl _text;
	};

} // namespace peach::ui

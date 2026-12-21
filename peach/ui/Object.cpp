#include "Object.hpp"

namespace peach::ui {
	Object::Object(const float x, const float y) : peach::Object(x, y) {
	}

	Object::~Object() = default;

	void Object::add(const std::shared_ptr<Object> &child) {
		children.push_back(child);
	}

	bool Object::begin() {
		return false;
	}

	void Object::end() {
		ImGui::End();
	}

	void Object::drawToScreen() {
		if (begin()) {
			for (const auto &child: children) {
				if (child->begin()) {
					child->end();
				}
			}
			end();
		}
	}
}

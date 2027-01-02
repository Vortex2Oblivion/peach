#include "peach/graphics/Shader.hpp"


namespace peach::graphics {
	Shader::Shader(const std::filesystem::path &fragmentPath) { shader = LoadShader(nullptr, fragmentPath.string().c_str()); }

	Shader::Shader(const std::filesystem::path &fragmentPath, const std::filesystem::path &vertexPath) {
		shader = LoadShader(vertexPath.string().c_str(), fragmentPath.string().c_str());
	}

	Shader::~Shader() {
		if (!WindowShouldClose()) {
			UnloadShader(shader);
		}
	}
	void Shader::updateSampler2DS() {
		if (sampler2DTextures.empty()) {
			return;
		}
		for (auto const &[key, val]: sampler2DTextures) {
			SetShaderValueTexture(shader, key, val);
		}
	}


	::Shader Shader::getShader() const { return shader; }
} // namespace peach::graphics

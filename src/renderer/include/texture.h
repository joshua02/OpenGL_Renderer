#ifndef TEXTURE_H
#define TEXTURE_H

#include <string>
#include <iostream>

#include <stb_image.h>
#include <glad/glad.h>

enum class TextureFilter {
	LINEAR,
	NEAREST
};

// TODO: add setting for incrementing along row or column?
struct TextureAtlasSettings {
	int rows{1};
	int columns{1};
};

struct TextureLoadSettings {
	TextureFilter filter{TextureFilter::NEAREST};
	TextureAtlasSettings atlasInfo{};
};

class Texture {
public:

	GLuint id{};
	TextureAtlasSettings atlasInfo;

	Texture(std::string_view texturePath, TextureLoadSettings loadSettings) : atlasInfo{ loadSettings.atlasInfo } {
		glGenTextures(1, &id);
		glBindTexture(GL_TEXTURE_2D, id);

		//TODO: filtering options...
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

		switch (loadSettings.filter) {
		case TextureFilter::LINEAR:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
			break;
		case TextureFilter::NEAREST:
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
			break;
		}

		int width{};
		int height{};
		int nrChannels{};
		unsigned char* data = stbi_load(texturePath.data(), &width, &height, &nrChannels, 4);
		if (data) {
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
			glGenerateMipmap(GL_TEXTURE_2D);
		}
		else {
			throw std::runtime_error("texture file " + std::string{ texturePath } + " failed to load");
		}
		stbi_image_free(data);
		//std::cout << "successfully loaded " << texturePath << " at id: " << id << '\n';
	}

	void use() const {
		glBindTexture(GL_TEXTURE_2D, id);
	}

	~Texture() {
		//std::cout << "texture deconstructor\n";
		//glDeleteTextures(1, &id);
	}
};







#endif
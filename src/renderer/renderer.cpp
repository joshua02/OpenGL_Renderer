#include "renderer.h"

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "imgui_menu.h"

#include <iostream>

Renderer::Renderer() {

}

void Renderer::init() {
	initWindow();
	imguiMenu.imguiInit(window, &context);

	spriteShader = AssetLoader::getInstance().getShader("shaders/textureShader.vert", "shaders/textureShader.frag");

	setupGeometry();

}

void Renderer::initWindow(std::uint32_t width, std::uint32_t height) {
	if (SDL_Init(SDL_INIT_VIDEO) != 1) {
		throw std::runtime_error(SDL_GetError());
	}

	//4x MSAA
	SDL_GL_SetAttribute(SDL_GL_MULTISAMPLEBUFFERS, 1);
	SDL_GL_SetAttribute(SDL_GL_MULTISAMPLESAMPLES, 4);

	window = SDL_CreateWindow(
		"OpenGL Window",
		width,
		height,
		SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE
	);
	if (!window) {
		throw std::runtime_error(SDL_GetError());
	}
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
	SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);


	context = SDL_GL_CreateContext(window);
	SDL_GL_SetSwapInterval(1); //disable vsync with 0, enable with 1

	if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
		throw std::runtime_error("Failed to initialize GLAD");
	}

	glViewport(0, 0, width, height);
	projMatrix = glm::ortho(0.0f, static_cast<float>(width), 0.0f, static_cast<float>(height), -100.0f, 100.0f);
	viewMatrix = glm::translate(glm::mat4{1.0f}, glm::vec3(0.0f, 0.0f, -3.0f));

	glEnable(GL_MULTISAMPLE);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

void Renderer::renderLoop(float dt) {
	//Poll events
	//TODO: does it make sense to move this to game class?
	while (SDL_PollEvent(&event)) {
		imguiMenu.processEvent(&event);
		
		switch (event.type) {
		case SDL_EVENT_QUIT:
			running = false;
			break;
		case SDL_EVENT_WINDOW_RESIZED:
			if (SDL_GetWindowID(window) == event.window.windowID) {
				glViewport(0, 0, event.window.data1, event.window.data2);
				projMatrix = glm::ortho(0.0f, static_cast<float>(event.window.data1), 0.0f, static_cast<float>(event.window.data2), -100.0f, 100.0f);
			}
			break;
		}
	}
	//rendering
	drawFrame();
	imguiMenu.imguiFrame();

	//swap buffers
	SDL_GL_SwapWindow(window);

}

void Renderer::cleanup() {
	SDL_GL_DestroyContext(context);
	SDL_DestroyWindow(window);
	SDL_Quit();
}

void Renderer::drawFrame() {
	glClearColor(imguiMenu.clear_color.x, imguiMenu.clear_color.y, imguiMenu.clear_color.z, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	//TODO: store command queue describing what needs to be drawn this frame, iterate through this instead of drawables


	//TODO: sort

	int i{};
	for (SpriteRenderCommand& src : commands) {
		spriteShader->use();

		spriteShader->setUniformMatrix4fv("transform", src.transform);
		spriteShader->setUniformMatrix4fv("proj", projMatrix);
		spriteShader->setUniformMatrix4fv("view", viewMatrix);
		spriteShader->setUniform4f("tintColor", 1.0f, 1.0f, 1.0f, 1.0f);

		// Handle texture atlas TODO: better to handle in shader?

		glm::vec3 position = glm::vec3(src.transform[3]);
		//std::cout << "Command: "  << position.x << ", " << position.y << '\n';

		TextureAtlasSettings tas;
		// TODO: change this
		for (const Texture& texture : textures) {
			if (texture.id == sprites.at(src.sprite.id).id) {
				texture.use();
				tas = texture.atlasInfo;
				break;
			}
		}



		float frameWidth{ 1.0f / tas.columns };
		float frameHeight{ 1.0f / tas.rows };

		int atlasColumn{ src.frame % tas.columns };
		int atlasRow{ static_cast<int>(std::floor(src.frame / tas.columns)) };

		spriteShader->setUniform2f("TexSize", frameWidth, frameHeight);
		spriteShader->setUniform2f("TexOffset", frameWidth*atlasColumn, frameHeight*atlasRow);

		//std::cout << "Texture id: " << sprites.at(src.sprite.id).id << '\n';
		
		//sprites.at(src.sprite.id).use();

		glBindVertexArray(spriteGeometry.VAO);
		glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
		glBindVertexArray(0);

		//std::cout << "Render command " << i << '\n';
		i++;


	}

	//// Draw all opaque objects first
	//for (Drawable* drawable : opaqueDrawables) {
	//	drawable->draw(projMatrix, viewMatrix);
	//}

	////Draw transparent objects, should already be sorted based on zIndex
	//for (auto it{ drawables.begin() }; it != drawables.end(); ++it) {
	//	it->second->draw(projMatrix, viewMatrix);
	//}

	// Reset render commands
	commands.clear();
	
}

void Renderer::addDrawable(Drawable* drawable) {
	drawable->setupGeometry();
	if (drawable->opaque) {
		opaqueDrawables.push_back(drawable);
	}
	else {
		drawables.insert(std::make_pair(drawable->zIndex, drawable));
	}
}

SpriteHandle Renderer::createSprite(TextureHandle texture) {
	static int index{};
	//TODO: make sure texture is loaded

	sprites.push_back(texture);

	SpriteHandle sh{ index++ };

	return sh;
}

void Renderer::destroySprite(SpriteHandle sprite) {
	//TODO
}

void Renderer::submitCommand(SpriteRenderCommand src) {
	commands.push_back(src);
}


TextureHandle Renderer::createTexture(std::string_view texturePath, TextureLoadSettings settings) {
	Texture texture{ RESOURCES_PATH + std::string{ texturePath }, settings };
	textures.push_back(texture);
	return TextureHandle{static_cast<int>(texture.id)};
}

void Renderer::destroyTexture(Texture texture) {

}

void Renderer::setupGeometry() {
	// Sprite Geometry
	std::array<float, 32> vertices{
		//positions			//texture coords
		-0.5f, 0.5f, 0,		0.0f, 0.0f,
		-0.5f, -0.5f, 0,	0.0f, 1.0f,
		0.5f, -0.5f, 0,		1.0f, 1.0f,
		0.5f, 0.5f, 0,		1.0f, 0.0f
	};
	std::array<unsigned int, 6> indices{
		0, 1, 3,
		1, 2, 3
	};

	glGenVertexArrays(1, &spriteGeometry.VAO);
	glGenBuffers(1, &spriteGeometry.VBO);
	glGenBuffers(1, &spriteGeometry.EBO);

	glBindVertexArray(spriteGeometry.VAO);

	glBindBuffer(GL_ARRAY_BUFFER, spriteGeometry.VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(float) * vertices.size(), vertices.data(), GL_STATIC_DRAW);


	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, spriteGeometry.EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(float) * indices.size(), indices.data(), GL_STATIC_DRAW);


	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));

	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);
}
#ifndef RENDERER_H
#define RENDERER_H

#include <vector>
#include <memory>
#include <flat_map>
#include <SDL3/SDL.h>

#include "imgui_menu.h"
#include "vec2.h"
#include "drawable.h"
#include "texture.h"


// TODO: move asset loading from engine to renderer
struct TextureHandle {
	int id{};
};

struct SpriteHandle {
	int id{};
};

struct SpriteRenderCommand {
	SpriteHandle sprite;
	glm::mat4 transform;
	int zIndex;
	int frame{ 0 };
};

class Renderer {
public:
	Renderer();
	void init();
	void renderLoop(float dt);
	void cleanup();

	bool running{ true };
	ImGuiMenu imguiMenu{};

	void addDrawable(Drawable* drawable);

	static Renderer& getInstance() {
		static Renderer instance{};

		return instance;
	}

	SpriteHandle createSprite(TextureHandle texture);
	void destroySprite(SpriteHandle sprite);
	Drawable spriteGeometry;
	Shader* spriteShader;

	TextureHandle createTexture(std::string_view texturePath, TextureLoadSettings settings);
	void destroyTexture(Texture texture);

	Shader createShader();
	void destroyShader();

	void submitCommand(SpriteRenderCommand src);

	void setupGeometry();

private:
	//SDL
	SDL_Window* window{ nullptr };
	SDL_Event event{};
	SDL_GLContext context{};
	
	//Renderer
	glm::mat4 projMatrix{};
	glm::mat4 viewMatrix{};

	std::flat_multimap<int, Drawable*> drawables;
	std::vector<Drawable*> opaqueDrawables;

	std::vector<SpriteRenderCommand> commands;
	std::vector<Texture> textures;
	std::vector<TextureHandle> sprites;

	

	void initWindow(std::uint32_t width = 800, std::uint32_t height = 600);
	void drawFrame();


};


#endif
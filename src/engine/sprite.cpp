#include "sprite.h"
#include "asset_loader.h"
#include "renderer.h"

Sprite::Sprite(Vec2 pos, Vec2 size, TextureHandle texture, int zIndex) : pos{ pos }, size{ size }, texture{ texture } {

	//rendererQuad.shader = AssetLoader::getInstance().getShader("shaders/textureShader.vert", "shaders/textureShader.frag");

	transform.mat = glm::translate(transform.mat, glm::vec3{ pos.x, pos.y, zIndex });
	transform.mat = glm::scale(transform.mat, glm::vec3{size.x, size.y, 0.0f});

	//Renderer::getInstance().addDrawable(&rendererQuad);
	//std::cout << "texture id at sprite: " << texture->id << '\n';
	spriteHandle = Renderer::getInstance().createSprite(texture);


}

Sprite::~Sprite() {

}

void Sprite::renderFrame() {
	Renderer::getInstance().submitCommand(SpriteRenderCommand{ spriteHandle, transform.mat, zIndex });
}

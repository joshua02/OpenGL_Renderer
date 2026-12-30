#include "animated_sprite.h"
#include "renderer.h"

AnimatedSprite::AnimatedSprite(Vec2 pos, Vec2 size, TextureHandle texture, int zIndex) : Sprite{pos, size, texture, zIndex} {
	
}

AnimatedSprite::~AnimatedSprite() {

}

void AnimatedSprite::renderFrame() {
	Renderer::getInstance().submitCommand(SpriteRenderCommand{ spriteHandle, transform.mat, zIndex, frame });
}

void AnimatedSprite::process(float dt) {
	static float count{};

	count += dt;

	if (count > 1.0f) {
		count = 0;
		frame = (frame + 1) % 4;
	}
}
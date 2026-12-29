#include "animated_sprite.h"
#include "renderer.h"

AnimatedSprite::AnimatedSprite(Vec2 pos, Vec2 size, Texture* texture, TextureAtlasSettings tas, int zIndex) : tas{ tas }, Sprite{pos, size, texture, zIndex} {
	
}

AnimatedSprite::~AnimatedSprite() {

}

void AnimatedSprite::renderFrame() {
	Renderer::getInstance().submitCommand(SpriteRenderCommand{ spriteHandle, transform.mat, zIndex, tas, frame });
}

void AnimatedSprite::process(float dt) {
	static float count{};

	count += dt;

	if (count > 1.0f) {
		count = 0;
		frame = (frame + 1) % 4;
	}
}
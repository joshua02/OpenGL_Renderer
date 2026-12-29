#ifndef ANIMATED_SPRITE_H
#define ANIMATED_SPRITE_H


#include "gameObject.h"
#include "vec2.h"
#include "transform.h"
#include "renderer.h"
#include "sprite.h"

class AnimatedSprite : public Sprite {
public:

	AnimatedSprite(Vec2 pos, Vec2 size, Texture* texture, TextureAtlasSettings tas, int zIndex);
	~AnimatedSprite();

	TextureAtlasSettings tas{};
	int frame{};

	void renderFrame() override;

	void process(float dt) override;
};

#endif
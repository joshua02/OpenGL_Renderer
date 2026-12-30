#ifndef SPRITE_H
#define SPRITE_H


#include "gameObject.h"
#include "vec2.h"
#include "transform.h"
#include "renderer.h"

class Sprite : public GameObject {
public:
	TextureHandle texture{};

	Transform transform{};
	Vec2 pos{};
	Vec2 size{};
	int zIndex{};

	SpriteHandle spriteHandle;

	Sprite(Vec2 pos, Vec2 size, TextureHandle texture, int zIndex);
	~Sprite();

	void renderFrame() override;
};

#endif
#ifndef TILEMAP_H
#define TILEMAP_H

#include <vector>
#include <optional>

#include "gameObject.h"
#include "transform.h"
#include "renderer.h"

class Tile {
public:
	int getFrame() const {
		return frame;
	};
	int frame{};
};

class Tilemap : public GameObject {
public:
	Transform transform{};
	int zIndex{};

	TextureHandle textureAtlas;
	SpriteHandle spriteHandle;

	int rows{};
	int cols{};
	float stride{};
	std::array<std::optional<Tile>, 100> tiles{};

	Tilemap(TextureHandle texture, float stride);
	void renderFrame() override;

	

};



#endif
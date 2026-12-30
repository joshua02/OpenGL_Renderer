#include "tilemap.h"
#include "renderer.h"

#include <iostream>

Tilemap::Tilemap(TextureHandle texture, float stride) : textureAtlas{ texture }, stride{ stride } {
	//transform.mat = glm::translate(transform.mat, glm::vec3{ 600.0f, 300.0f, zIndex });
	transform.mat = glm::scale(transform.mat, glm::vec3{ stride, stride, 0.0f });
	
	spriteHandle = Renderer::getInstance().createSprite(texture);
}

void Tilemap::renderFrame() {
	for (size_t i = 0; i < tiles.size(); i++) {
		const auto& tile = tiles[i];
		if (tile.has_value()) {
			
			// Create copy of transform matrix and apply offsets directly to the x and y components of it
			// Can't use glm::translate because scale messes with the offset
			glm::mat4 tf = transform.mat;
			tf[3][0] += stride * (i % cols);
			tf[3][1] += stride * std::floor(i / cols);

			// TODO: use instance rendering on renderer side?
			Renderer::getInstance().submitCommand(SpriteRenderCommand{ spriteHandle, tf, zIndex, (*tile).getFrame()});
		}
	}
};
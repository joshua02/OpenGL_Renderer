#include "game.h"

#include <chrono>
#include <thread>

#include "renderer.h"
#include "sprite.h"
#include "animated_sprite.h"
#include "scene.h"
#include "player_character.h"
#include "canvas.h"
#include "rng.h"
#include "tilemap.h"

void Game::init() {
	renderer.init();

	// Register actions

	inputManager.setActionKeys(Action::MoveLeft, { SDL_SCANCODE_A, SDL_SCANCODE_LEFT });
	inputManager.setActionKeys(Action::MoveRight, { SDL_SCANCODE_D, SDL_SCANCODE_RIGHT });
	inputManager.setActionKeys(Action::MoveUp, { SDL_SCANCODE_W, SDL_SCANCODE_UP });
	inputManager.setActionKeys(Action::MoveDown, { SDL_SCANCODE_S, SDL_SCANCODE_DOWN });

	// Seed RNG

	RNG::setSeed(0x00);

	// Add sprites to the scene

	TextureLoadSettings defaultLoad{ TextureFilter::NEAREST, TextureAtlasSettings{ 1,1 } };

	TextureHandle animated_th = Renderer::getInstance().createTexture("images/animated_test.png", TextureLoadSettings{ TextureFilter::NEAREST, TextureAtlasSettings{ 2,2 } });


	std::unique_ptr<Sprite> cat = std::make_unique<Sprite>(
		Vec2{ 100.0f, 100.0f },
		Vec2{ 200.0f, 200.0f },
		Renderer::getInstance().createTexture("images/dog6.jpg", defaultLoad),
		5
	);
	scene.getRoot()->addChild(std::move(cat));

	std::unique_ptr<Sprite> pixelArt = std::make_unique<Sprite>(
		Vec2{ 300.0f, 300.0f },
		Vec2{ 200.0f, 200.0f },
		Renderer::getInstance().createTexture("images/pixel_test.png", defaultLoad),
		10
	);
	scene.getRoot()->addChild(std::move(pixelArt));

	std::unique_ptr<AnimatedSprite> animatedTest = std::make_unique<AnimatedSprite>(
		Vec2{ 600.0f, 300.0f },
		Vec2{ 32.0f, 32.0f },
		animated_th,
		10
	);
	scene.getRoot()->addChild(std::move(animatedTest));

	std::unique_ptr<PlayerCharacter> pika = std::make_unique<PlayerCharacter>(
		Vec2{ 300.0f, 300.0f },
		Vec2{ 100.0f, 100.0f },
		Renderer::getInstance().createTexture("images/Pikachu.png", defaultLoad),
		20);
	scene.getRoot()->addChild(std::move(pika));

	std::unique_ptr<Tilemap> tilemap = std::make_unique<Tilemap>(
		animated_th,
		32
	);
	tilemap.get()->rows = 20;
	tilemap.get()->cols = 5;

	Tile frame1 = Tile{};
	frame1.frame = 1;
	Tile frame2 = Tile{};
	frame2.frame = 2;

	for (int i = 0; i < 100; i++) {
		tilemap.get()->tiles.at(i) = (i % 2 == 0) ? frame1 : frame2;
	}
	tilemap.get()->tiles.at(15).reset();

	tilemap.get()->transform.position.x = 650.0f;
	tilemap.get()->transform.position.y = 50.0f;
	
	scene.getRoot()->addChild(std::move(tilemap));
	
	//TODO: scene swapping
	//TODO: add dummy game object to hold lines, renderer holds list of pointers, so object needs to persist
	//TODO: handle deleting objects, need to make sure renderer doesn't try to dereference pointer after deletion

	// test draw lines
	std::unique_ptr<Canvas> canvas{ std::make_unique<Canvas>() };

	for (int i = 0; i < 20; i++) {
		std::unique_ptr<Line> line = std::make_unique<Line>( Vec2{ i * 20.0f, 20.0f }, Vec2{ i * 40.0f, 600.0f }, i );
		line->width = 3.0f;
		line->colB = i * 0.02f;
		canvas->addDrawable(std::move(line));
	}
	scene.getRoot()->addChild(std::move(canvas));
}

void Game::run() {
	//TODO: run render loop and game loop in seperate threads
	using ms = std::chrono::duration<float, std::milli>;
	using namespace std::chrono_literals;

	auto lastFrameTime{ std::chrono::steady_clock::now() };

	while (running) {
		ms dt{ std::chrono::steady_clock::now() - lastFrameTime };
		lastFrameTime = std::chrono::steady_clock::now();
		float dtSeconds{ dt.count() / 1000.0f };

		inputManager.process();
		renderer.renderLoop(dtSeconds);
		process(dtSeconds);
		running = renderer.running;
	}

	renderer.cleanup();
}

// Game objects are processed starting at scene root node and recursively called down to each child

void Game::process(float dt) {
	for (std::unique_ptr<GameObject>& go : scene.getRoot()->getChildren()) {
		go->process(dt);
		go->renderFrame();
		go->processChildren(dt);
	}
}
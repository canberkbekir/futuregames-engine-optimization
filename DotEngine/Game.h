// Game.h
#pragma once

#include <vector>
#include "Dot.h"
#include "GridHash.h"

static const int SCREEN_WIDTH = 1000;
static const int SCREEN_HEIGHT = 800;

class DotRenderer;

class Game {
public:
	Game(DotRenderer* aRenderer);
	~Game();

	void Update(double deltaTime);
	void Render(double deltaTime);
	void CleanUp();

	int  GetAliveCount()    const;
	int  GetTotalDestroyed() const;

private:
	void HandleCollisions();
	void HandleCollision(Dot* d1, Dot* d2);
	void SpawnDotAt(size_t index);
	void DrawDebugGrid();

	DotRenderer* renderer;
	GridHash* grid;

	std::vector<Dot*> dots;
	std::vector<Dot*> toDestroy;
	bool showGrid = false;
	int  totalDestroyed = 0; 
};

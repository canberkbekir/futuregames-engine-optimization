#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <string>
#include "Game.h"
#include "DotRenderer.h"


int main(int argc, char* args[])
{
	if (SDL_Init(SDL_INIT_VIDEO) == false)
	{
		return 1;
	}

	if (!TTF_Init())
	{
		SDL_Quit();
		return 1;
	}

	SDL_Window* window = SDL_CreateWindow("Game", SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_OPENGL);

	DotRenderer* renderer = new DotRenderer(window);
	if (!renderer->GetSDLRenderer())
	{
		delete renderer;
		SDL_DestroyWindow(window);
		TTF_Quit();
		SDL_Quit();
		return 1;
	}

	TTF_Font* font = TTF_OpenFont("fonts/arial.ttf", 24);
	if (font == nullptr)
	{
		const char* err = SDL_GetError();
		TTF_Quit();
		SDL_Quit();
		return 1;
	}

	renderer->SetDrawColor(0x00, 0x00, 0x00, 0xFF);

	Game* game = new Game(renderer);

	bool quit = false;
	SDL_Event e;

	Uint64 lastTick = SDL_GetPerformanceCounter();
	Uint64 currentTick;
	double deltaTime = 0;
	double fps = 0;
	int frameCount = 0;
	double fpsAccumulator = 0.0;
	const double FPS_UPDATE_INTERVAL = 0.2f;

	while (!quit)
	{
		currentTick = SDL_GetPerformanceCounter();
		deltaTime = static_cast<double>(currentTick - lastTick) / SDL_GetPerformanceFrequency();
		lastTick = currentTick;

		frameCount++;
		fpsAccumulator += deltaTime;

		if (fpsAccumulator >= FPS_UPDATE_INTERVAL)
		{
			fps = frameCount / fpsAccumulator;
			frameCount = 0;
			fpsAccumulator = 0.0;
		}

		while (SDL_PollEvent(&e) != 0)
		{
			if (e.type == SDL_EVENT_QUIT)
			{
				quit = true;
			}
		}

		renderer->SetDrawColor(0x00, 0x00, 0x00, 0xFF); 
		renderer->Clear();

		game->Update(deltaTime);


		// - FPS COUNTER -
		{
			std::string fpsText = "FPS: " + std::to_string(int(fps));
			SDL_Color white{255, 255, 255, 255};
			SDL_Surface* surf = TTF_RenderText_Solid(font, fpsText.c_str(), 0, white);
			if (surf) {
				SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer->GetSDLRenderer(), surf);
				if (tex) {
					SDL_FRect dst{ 0.f, 0.f, float(surf->w), float(surf->h) };
					renderer->RenderTexture(tex, nullptr, &dst);
					SDL_DestroyTexture(tex);
				}
				SDL_DestroySurface(surf);
			}
		}

		// 6f) Draw dot stats
		{
			int alive     = game->GetAliveCount();
			int destroyed = game->GetTotalDestroyed();
			std::string statsText =
				  "Dots: "        + std::to_string(alive)
				+ "   Destroyed: " + std::to_string(destroyed);

			SDL_Color white{255, 255, 255, 255};
			SDL_Surface* surf = TTF_RenderText_Solid(font, statsText.c_str(), 0, white);
			if (surf) {
				SDL_Texture* tex = SDL_CreateTextureFromSurface(renderer->GetSDLRenderer(), surf);
				if (tex) {
					// place it just below the FPS line
					SDL_FRect dst{ 0.f, float(surf->h + 5), float(surf->w), float(surf->h) };
					renderer->RenderTexture(tex, nullptr, &dst);
					SDL_DestroyTexture(tex);
				}
				SDL_DestroySurface(surf);
			}
		}
		// - FPS COUNTER -

		renderer->Present();
	}

	delete game;
	delete renderer;
	TTF_CloseFont(font);
	SDL_DestroyWindow(window);
	TTF_Quit();
	SDL_Quit();

	return 0;
}
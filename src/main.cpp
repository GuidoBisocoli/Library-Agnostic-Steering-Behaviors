#include "Globals.h"
#include "Texture.h"
#include "Agent.h"
#include "Button.h"

#include <SDL3/SDL_main.h>

#include <vector>

// background
Texture bgTexture;

// buttons
std::vector<Button*> buttons;

// target for the Steering Behaviors
struct Target {
	bool active = false; // if active go to target, otherwise go to mouse position
	Texture texture;
	SDL_FRect rect{ 0.f, 0.f, 0.f, 0.f };
};
Target target;

// agents
Texture agentTexture;
SDL_FRect agentRectOnScreen;
constexpr int agentsAmount = 10;

bool init()
{
	// SDL
	if (SDL_Init(SDL_INIT_VIDEO) == false) {
		SDL_Log("Error initializing SDL - SDL error: %s\n", SDL_GetError());
		return false;
	}
	if (SDL_CreateWindowAndRenderer("Steering Behaviors", screenWidth, screenHeight, 0, &Window, &Renderer) == false) {
		SDL_Log("Window could not be created - SDL error: %s\n", SDL_GetError());
		return false;
	}
	if (bgTexture.loadFromFile("images/background.png") == false) {
		SDL_Log("Unable to load background image\n");
		return false;
	}
	if (target.texture.loadFromFile("images/target.png") == false) {
		SDL_Log("Unable to load target image\n");
		return false;
	}
	
	target.rect.x = 0.f;
	target.rect.y = 0.f;
	target.rect.w = target.texture.getWidth() / 6.f;
	target.rect.h = target.texture.getHeight() / 6.f;

	if (agentTexture.loadFromFile("images/man.png") == false) {
		SDL_Log("Unable to load agent image\n");
		return false;
	}

	agentRectOnScreen.x = 0.f;
	agentRectOnScreen.y = 0.f;
	agentRectOnScreen.w = agentTexture.getWidth();
	agentRectOnScreen.h = agentTexture.getHeight();

	if (TTF_Init() == false)
	{
		SDL_Log("Error initializing SDL_ttf - SDL_ttf error: %s\n", SDL_GetError());
		return false;
	}
	std::string fontPath{ "arial.ttf" };
	if (Font = TTF_OpenFont(fontPath.c_str(), 20); Font == nullptr)
	{
		SDL_Log("Could not load %s SDL_ttf - Error: %s\n", fontPath.c_str(), SDL_GetError());
		return false;
	}

	// agents
	for (int i = 1; i <= agentsAmount; i++) {
		agents.push_back(new Agent(Vector2{ (float)screenWidth, (float)screenHeight }));
	}

	// buttons
	int y_spacing = 30; int aux = 2;
	buttons.push_back(new Button(SB::seek, SDL_Point{ 10, 10 }));
	buttons.push_back(new Button(SB::arrive, SDL_Point{ 10, 10 + y_spacing }));
	buttons.push_back(new Button(SB::flee, SDL_Point{ 10, 10 + y_spacing * aux++ }));
	buttons.push_back(new Button(SB::separation, SDL_Point{ 10, 10 + y_spacing * aux++ }));
	buttons.push_back(new Button(SB::cohesion, SDL_Point{ 10, 10 + y_spacing * aux++ }));

	return true;
}

void destroy()
{
	for (Agent* a : agents)
		delete a;

	target.texture.destroy();
	bgTexture.destroy();

	TTF_CloseFont(Font);
	Font = nullptr;

	SDL_DestroyRenderer(Renderer);
	Renderer = nullptr;
	SDL_DestroyWindow(Window);
	Window = nullptr;

	TTF_Quit();
	SDL_Quit();
}

int main( int argc, char* args[] )
{
	if (!init()) return EXIT_FAILURE;

	bool running = true;

	// main loop
	while (running) {
		SDL_Event e;
		SDL_zero(e);

		// time
		now = SDL_GetPerformanceCounter();
		deltaTime = (double)(now - last) / (double)freq;
		last = now;
		elapsed += deltaTime;

		// input
		while (SDL_PollEvent(&e) == true)
		{
			// keyboard
			if (e.type == SDL_EVENT_QUIT)
				running = false;

			if (e.type == SDL_EVENT_KEY_DOWN) {
				if (e.key.key == SDLK_ESCAPE) running = false;
			}

			// mouse (select behavior or place target)
			if ((e.type == SDL_EVENT_MOUSE_BUTTON_DOWN) && (e.button.button == SDL_BUTTON_LEFT)) {
				float x, y;
				SDL_GetMouseState(&x, &y);
				Vector2 mousePos{ x,y };

				SB::behaviorType bt = SB::behaviorType::none;

				// change behavior...
				for (Button* b : buttons) {
					bt = b->checkClick(mousePos);

					if (bt != SB::none) {
						for (Agent* a : agents)
							a->flip(bt);
						break;
					}
				}

				// ... or set target
				if (bt == SB::none) {
					SDL_Point clickSDL{ mousePos.x, mousePos.y };
					SDL_Rect rect{ target.rect.x, target.rect.y, target.rect.w, target.rect.h };

					if (SDL_PointInRect(&clickSDL, &rect)) // deactivate target
						target.active = false;
					else {
						target.active = true;
						// set target at the mouse position
						target.rect.x = x - target.texture.getWidth() / 6.f / 2.f;
						target.rect.y = y - target.texture.getHeight() / 6.f / 2.f;
					}
				}
			}
		}

		// update movement 60 times per seconds
		if (elapsed >= timeStep) {
			Vector2 t{ 0.f, 0.f };

			if (target.active) {
				t.x = target.rect.x;
				t.y = target.rect.y;
			}
			else {
				float x, y;
				SDL_GetMouseState(&x, &y);
				Vector2 mousePos{ x,y };
				t.x = x;
				t.y = y;
			}

			for (Agent* a : agents) a->update(t, timeStep);

			elapsed = 0.0;
		}

		if (running) {
			SDL_RenderClear(Renderer);

			// draw background
			bgTexture.renderAsBackground(screenWidth, screenHeight);

			// draw target
			if (target.active) target.texture.render(target.texture.getFRect(), target.rect, 0.0);

			// draw agents
			for (Agent* a : agents) {
				agentRectOnScreen.x = a->getPosition().x;
				agentRectOnScreen.y = a->getPosition().y;
				agentTexture.render(agentTexture.getFRect(), agentRectOnScreen, a->getAngle());
			}

			// draw buttons
			for (Button* b : buttons) b->draw();

			SDL_RenderPresent(Renderer);
		}
	}

	destroy();

	return EXIT_SUCCESS;
}

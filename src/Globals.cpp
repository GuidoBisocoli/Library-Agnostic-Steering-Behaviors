#include "Globals.h"
#include "Agent.h"

// constants
SDL_Window* Window{ nullptr };
SDL_Renderer* Renderer{ nullptr };
TTF_Font* Font{ nullptr };
const int screenWidth = 1600;
const int screenHeight = 900;
const double timeStep = 1.0 / 60.0;

// time & fps
Uint64 freq = SDL_GetPerformanceFrequency();
Uint64 last = SDL_GetPerformanceCounter();
Uint64 now = 0;
double deltaTime = 0.0;
double elapsed = 0.0;

// agents
std::vector<Agent*> agents;
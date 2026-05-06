#pragma once

#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <vector>

class Agent;

// constants
extern SDL_Window* Window;
extern SDL_Renderer* Renderer;
extern TTF_Font* Font;
extern const int screenWidth;
extern const int screenHeight;
extern const double timeStep;

// time & fps
extern Uint64 freq;
extern Uint64 last;
extern Uint64 now;
extern double deltaTime;
extern double elapsed;

// agents
extern std::vector<Agent*> agents;
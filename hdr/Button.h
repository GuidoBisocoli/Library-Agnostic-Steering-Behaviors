#pragma once

#include "Texture.h"

#include "SDL3/SDL_log.h"
#include "SDL3/SDL_main.h"

#include <string>

class Button
{
public:
	Button(SB::behaviorType bt, SDL_Point position) : action(bt), selected(false)
	{
		if (textTexture.loadFromRenderedText(SB::behaviorToString(action), baseColor) == false)
			SDL_Log("Could not load text texture %s - SDL_ttf Error \n", SDL_GetError());

		onScreenRect.x = position.x;
		onScreenRect.y = position.y;
		onScreenRect.w = textTexture.getWidth();
		onScreenRect.h = textTexture.getHeight();
	}
	~Button() {}
	
	SB::behaviorType checkClick(Vector2 click) {
		SDL_Point clickSDL{ click.x, click.y };
		SDL_Rect rect{ onScreenRect.x, onScreenRect.y, onScreenRect.w, onScreenRect.h };

		if (SDL_PointInRect(&clickSDL, &rect)) {
			selected = !selected;

			(selected)
				? textTexture.setColor(selectedColor)
				: textTexture.setColor(baseColor);

			return action;
		}
		return SB::behaviorType::none;
	}

	void draw() {
		textTexture.render(textTexture.getFRect(), onScreenRect,  0.f);
	}
private:
	SB::behaviorType action;
	Texture textTexture;
	SDL_FRect onScreenRect{ };

	bool selected;

	SDL_Color baseColor{ 255, 255, 255, 0 }; // white
	SDL_Color selectedColor{ 0, 255, 0, 0 }; // green
};
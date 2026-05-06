#pragma once

#include "Vector2.h"
#include "SteeringBehaviors.h"

#include <random>
#include <string>
#include <iostream>

#include <math.h>

// An Agent for the Steering Behaviors
class Agent
{
	public:
		const float MAXSPEED = 80.f;
		Agent(Vector2 screenSize);
		~Agent();

		Vector2 getPosition() { return Vector2{ position.x, position.y }; }
		Vector2 getVelocity() {	return velocity; }
		float getAngle() { return angle; }

		void activate(SB::behaviorType bt) { behaviors->Activate(bt); }
		void deactivate(SB::behaviorType bt) { behaviors->Deactivate(bt); }
		void flip(SB::behaviorType bt) { behaviors->Flip(bt); }

		void update(const Vector2 target, const double timeStep);
		void updateTarget(const Vector2 target);
	private:
		SDL_FPoint position{ };
		SB* behaviors;

		// physics
		const float mass = 75.f;
		Vector2 velocity{ 0.f, 0.f };
		float angle { 0.f };

		void calculateAngle(Vector2 towards) {
			float deltaX = (float)(towards.x - position.x);
			float deltaY = (float)(towards.y - position.y);

			float angleRadians = std::atan2(deltaY, deltaX);

			angle = angleRadians * (180.0f / SDL_PI_F);
		}
};

inline Agent::Agent(Vector2 screenSize) : behaviors(nullptr)
{
	// randomness (static) for all instances of Agent 
	static std::random_device rd;
	static std::mt19937 gen(rd());
	static std::uniform_int_distribution<> distr_x(0, screenSize.x);
	static std::uniform_int_distribution<> distr_y(0, screenSize.y);

	position.x = distr_x(gen);
	position.y = distr_y(gen);

	behaviors = new SB(this);
}

inline Agent::~Agent()
{
	if (behaviors) delete behaviors;
}

inline void Agent::update(const Vector2 target, const double timeStep)
{
	behaviors->SetTarget(target);

	if (!behaviors->Calculate(timeStep).isZero()) {
		Vector2 acceleration = behaviors->Force() / mass;
		velocity = (velocity + acceleration).truncate(MAXSPEED);
		Vector2 pos{ position.x, position.y };

		pos = pos + velocity * timeStep;

		position.x = pos.x;
		position.y = pos.y;

		calculateAngle(target);
	}
}

inline void Agent::updateTarget(const Vector2 target)
{
	behaviors->SetTarget(target);
}
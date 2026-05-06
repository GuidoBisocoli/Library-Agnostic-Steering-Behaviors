#pragma once

#include "Vector2.h"

#include <string>

class Agent;

#define SB SteeringBehaviors

class SteeringBehaviors
{
	public:
		SteeringBehaviors(Agent* a);
		~SteeringBehaviors() {}

		enum behaviorType
		{
			none = 0x00000,
			seek = 0x00002,
			flee = 0x00004,
			arrive = 0x00008,
			cohesion = 0x00010,
			separation = 0x00020,
		};
		static std::string behaviorToString(SteeringBehaviors::behaviorType b);

		Vector2 Calculate(float timestep);
		Vector2 Force()const { return steeringForce; }
		void SetTarget(Vector2 t) { currentTarget = t; }

		void Activate(behaviorType bt) { if (!On(bt)) flags |= bt; }
		void Deactivate(behaviorType bt) { if (On(bt)) flags ^= bt; }
		void Flip(behaviorType bt) {
			(On(bt))
				? flags ^= bt
				: flags |= bt;
		}
	private:
		Agent* agent;
		Vector2 steeringForce;
		Vector2 currentTarget;
		int flags;

		Vector2 CalculatePrioritized();
		bool AccumulateForce(Vector2& RunningTot, Vector2 ForceToAdd);

		bool On(behaviorType bt) const { return (flags & bt) == bt; }

		enum Deceleration { slow = 3, normal = 2, fast = 1 };
		Deceleration deceleration;

		// Behaviors
		Vector2 Seek(Vector2 targetPos);
		Vector2 Flee(Vector2 targetPos);
		Vector2 Arrive(Vector2 targetPos, Deceleration deceleration);
		Vector2 Cohesion();
		Vector2 Separation();
};
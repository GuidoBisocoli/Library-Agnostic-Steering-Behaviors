#include "SteeringBehaviors.h"
#include "Globals.h"

#include "Agent.h"

// Weights
constexpr float SEEKWEIGHT = 1.f;
constexpr float FLEEWEIGHT = 1.f;
constexpr float ARRIVEWEIGHT = 1.f;
constexpr float SEPARATIONWEIGHT = 2.f;
constexpr float COHESIONWEIGHT = 0.1f; // cohesion is generally stronger

SteeringBehaviors::SteeringBehaviors(Agent* a)
	: agent(a), steeringForce{ 0.f, 0.f }, currentTarget(Vector2{ 0.f,0.f }), flags(none), deceleration(normal)
{
}

std::string SteeringBehaviors::behaviorToString(SteeringBehaviors::behaviorType b)
{
	switch (b)
	{
	case SteeringBehaviors::none: return "None"; break;
	case SteeringBehaviors::seek: return "Seek"; break;
	case SteeringBehaviors::flee: return "Flee"; break;
	case SteeringBehaviors::arrive: return "Arrive"; break;
	case SteeringBehaviors::cohesion: return "Cohesion"; break;
	case SteeringBehaviors::separation: return "Separation"; break;
	default: return "ERROR incorrent behavior type"; break;
	}
	return std::string();
}

Vector2 SteeringBehaviors::Calculate(float timestep)
{
	steeringForce = Vector2{ 0.f, 0.f };

	steeringForce = CalculatePrioritized();

	return steeringForce;
}

Vector2 SteeringBehaviors::CalculatePrioritized()
{
	Vector2 force;

	if (On(separation))
	{
		force = Separation() * SEPARATIONWEIGHT;

		if (!AccumulateForce(steeringForce, force)) return steeringForce;
	}

	if (On(cohesion))
	{
		force = Cohesion() * COHESIONWEIGHT;

		if (!AccumulateForce(steeringForce, force)) return steeringForce;
	}

	if (On(flee))
	{
		force = Flee(currentTarget) * FLEEWEIGHT;

		if (!AccumulateForce(steeringForce, force)) return steeringForce;
	}

	if (On(seek))
	{
		force = Seek(currentTarget) * SEEKWEIGHT;

		if (!AccumulateForce(steeringForce, force)) return steeringForce;
	}

	if (On(arrive))
	{
		force = Arrive(currentTarget, deceleration) * ARRIVEWEIGHT;

		if (!AccumulateForce(steeringForce, force)) return steeringForce;
	}

	return steeringForce;
}

bool SteeringBehaviors::AccumulateForce(Vector2& RunningTot, Vector2 ForceToAdd)
{
	//calculate how much steering force the vehicle has used so far
	float MagnitudeSoFar = RunningTot.length();

	//calculate how much steering force remains to be used by this vehicle
	float MagnitudeRemaining = agent->MAXSPEED - MagnitudeSoFar;

	//return false if there is no more force left to use
	if (MagnitudeRemaining <= 0.0) return false;

	//calculate the magnitude of the force we want to add
	float MagnitudeToAdd = ForceToAdd.length();

	//if the magnitude of the sum of ForceToAdd and the running total
	//does not exceed the maximum force available to this vehicle, just
	//add together. Otherwise add as much of the ForceToAdd vector is
	//possible without going over the max.
	if (MagnitudeToAdd <= MagnitudeRemaining)
	{
		RunningTot = RunningTot + ForceToAdd;
	}

	else
	{
		ForceToAdd.normalize();
		//add it to the steering force (multiply vector to a scalar)
		RunningTot.x += (ForceToAdd.x * MagnitudeRemaining);
		RunningTot.y += (ForceToAdd.y * MagnitudeRemaining);
	}

	return true;
}

Vector2 SteeringBehaviors::Seek(Vector2 targetPos)
{
	Vector2 direction = targetPos - agent->getPosition();
	direction.normalize();

	Vector2 DesiredVelocity = direction * agent->MAXSPEED;

	return DesiredVelocity - agent->getVelocity();
}

Vector2 SteeringBehaviors::Flee(Vector2 targetPos)
{
	//only flee if the target is within 'panic distance'.
	const float PanicDistSq = 192.f * 192.f; // 192 pixels

	if (agent->getPosition().distSq(targetPos) > PanicDistSq)
		return Vector2{ 0.f, 0.f };

	Vector2 normalizedVecDist = agent->getPosition() - targetPos;
	normalizedVecDist.normalize();

	Vector2 DesiredVelocity = normalizedVecDist * agent->MAXSPEED;

	return DesiredVelocity - agent->getVelocity();
}

Vector2 SteeringBehaviors::Arrive(Vector2 targetPos, Deceleration deceleration)
{
	Vector2 toTarget = targetPos - agent->getPosition();

	float dist = toTarget.length();

	if (dist > 0.f)
	{
		//because Deceleration is enumerated as an int, this value is required
		//to provide fine tweaking of the deceleration..
		const float DecelerationTweaker = 0.3;

		//calculate the speed required to reach the target given the desired deceleration
		float speed = dist / (deceleration * DecelerationTweaker);

		//make sure the velocity does not exceed the max
		speed = std::fmin(speed, agent->MAXSPEED);

		//from here proceed just like Seek except we don't need to normalize 
		//the ToTarget vector because we have already gone to the trouble
		//of calculating its length: dist. 
		Vector2 DesiredVelocity = Vector2{ toTarget.x * speed / dist, toTarget.y * speed / dist };

		return DesiredVelocity - agent->getVelocity();
	}

	return Vector2{ 0.f, 0.f };
}

Vector2 SteeringBehaviors::Cohesion()
{
	//first find the center of mass of all the agents
	Vector2 CenterOfMass{ 0.f, 0.f }, SteeringForce{ 0.f, 0.f };

	int NeighborCount = 0;

	//iterate through the neighbors and sum up all the position vectors
	for (unsigned int a = 0; a < agents.size(); ++a)
	{
		//make sure *this* agent isn't included in the calculations
		if (agents[a] != agent)
		{
			CenterOfMass = CenterOfMass + agents[a]->getPosition();

			++NeighborCount;
		}
	}

	if (NeighborCount > 0)
	{
		//the center of mass is the average of the sum of positions
		CenterOfMass = CenterOfMass / (double)NeighborCount;

		//now seek towards that position
		SteeringForce = Seek(CenterOfMass);
	}

	return SteeringForce;
}

Vector2 SteeringBehaviors::Separation()
{
	Vector2 SteeringForce{ 0.f, 0.f };

	for (unsigned int a = 0; a < agents.size(); ++a)
	{
		//make sure this agent isn't included in the calculations
		if (agents[a] != agent)
		{
			Vector2 toAgent = agent->getPosition() - agents[a]->getPosition();

			//scale the force inversely proportional to the agents distance from its neighbor.
			float toAgentLenght = toAgent.normalize();
			SteeringForce = SteeringForce + (toAgent / toAgentLenght);
		}
	}

	return SteeringForce;
}



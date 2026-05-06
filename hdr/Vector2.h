#pragma once

#include <cmath>

// simple 2D vector struct to make the Steering Behaviors, library agnostic 
struct Vector2 {
	float x;
	float y;

	Vector2 operator+(const float c) const {
		return { x + c, y + c };
	}

	Vector2 operator+(const Vector2& other) const {
		return { x + other.x, y + other.y };
	}

	Vector2 operator-(const Vector2& other) const {
		return { x - other.x, y - other.y };
	}

	Vector2 operator*(float c) {
		return { x * c, y * c };
	}

	Vector2 operator/(float c) const {
		return { x / c, y / c };
	}

	float length() const {
		return std::sqrt(x * x + y * y);
	}

	float lengthSq() const {
		return x * x + y * y;
	}

	float normalize() {
		float lngt = length();
		if (lngt > 0.f) { // Avoid division by zero
			x /= lngt;
			y /= lngt;
		}
		return lngt;
	}

	float distSq(Vector2 other) {
		float dx = other.x - x;
		float dy = other.y - y;
		return dx * dx + dy * dy;
	}

	Vector2 truncate(float limit) const {
		float magSq = lengthSq();

		if (magSq > limit * limit) {
			float mag = std::sqrt(magSq);
			return { (x / mag) * limit, (y / mag) * limit };
		}

		return *this;
	}

	bool isZero() {
		return (x == 0.f && y == 0.f);
	}

};
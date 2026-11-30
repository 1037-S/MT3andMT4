#pragma once
#include "Object.h"
#include "Vector3Mas.h"
#include <algorithm> 
#include <cmath>
#include <imgui.h>


class Slope {
public:
	float f(float x);

	float fPrime(float x);

	void Initialize();

	void ImguiUpdate();

	void Update();

	void Draw();

private:
	Vector2 WorldToScreen(const Vector2& worldPos) const;
	
	Vector3Mas vMas_;

	float x_;
	Vector2 pos_;
	float slope_;
	Vector2 forward_ ;
	const float kPixelsPerMeter_ = 200.0f;
	const Vector2 kOriginScreen_{300.0f, 600.0f};
};

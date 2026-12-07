#pragma once
#include "Object.h"
#include "Vector3Mas.h"


class Beziers {
public:

	Vector2 Bezier(const Vector2& p0, const Vector2& p1, const Vector2& p2, const Vector2& p3, float t);
	Vector2 BezierDerivative(const Vector2& p0, const Vector2& p1, const Vector2& p2, const Vector2& p3, float t);

	void Initialize();
	void Update();
	void Draw();
	void ImguiUpdate();

private:
	Vector3Mas vMas_;
	// 制御点
	Vector2 p0_;
	Vector2 p1_;
	Vector2 p2_;
	Vector2 p3_;

	// 媒介変数 t (0.0f ～ 1.0f)
	float t_;

	// 計算結果保持用（ImGui表示・描画用）
	Vector2 currentPos_;     // B(t)
	Vector2 currentTangent_; // B'(t)
};

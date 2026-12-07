#include "Beziers.h"
#include <Novice.h>
#include <imgui.h>

Vector2 Beziers::Bezier(const Vector2& p0, const Vector2& p1, const Vector2& p2, const Vector2& p3, float t) {
	float u = 1.0f - t;
	float tt = t * t;
	float uu = u * u;
	float uuu = uu * u;
	float ttt = tt * t;

	Vector2 point = p0 * uuu;
	point = point + (p1 * (3.0f * uu * t));
	point = point + (p2 * (3.0f * u * tt));
	point = point + (p3 * ttt);

	return point;
	
}

Vector2 Beziers::BezierDerivative(const Vector2& p0, const Vector2& p1, const Vector2& p2, const Vector2& p3, float t) {
	float u = 1.0f - t;
	float tt = t * t;
	float uu = u * u;

	Vector2 tangent = (p1 - p0) * (3.0f * uu);
	tangent = tangent + (p2 - p1) * (6.0f * u * t);
	tangent = tangent + (p3 - p2) * (3.0f * tt);

	return tangent;
}

void Beziers::Initialize() {
	p0_ = {200.0f, 500.0f};
	p1_ = {400.0f, 100.0f};
	p2_ = {800.0f, 100.0f};
	p3_ = {1000.0f, 500.0f};

	t_ = 0.5f;
}

void Beziers::Update() {
	currentPos_ = Bezier(p0_, p1_, p2_, p3_, t_);
	currentTangent_ = BezierDerivative(p0_, p1_, p2_, p3_, t_);
}

void Beziers::Draw() {
	const int kDivision = 100;
	for (int i = 0; i < kDivision; ++i) {
		float t0 = static_cast<float>(i) / static_cast<float>(kDivision);
		float t1 = static_cast<float>(i + 1) / static_cast<float>(kDivision);

		Vector2 start = Bezier(p0_, p1_, p2_, p3_, t0);
		Vector2 end = Bezier(p0_, p1_, p2_, p3_, t1);

		Novice::DrawLine(
		    static_cast<int>(start.x), static_cast<int>(start.y), static_cast<int>(end.x), static_cast<int>(end.y),
		    0xFFFFFFFF // 白線で曲線を描画
		);
	}

	// （補足）制御点の位置も分かりやすいように小さな円で描画
	Novice::DrawEllipse(static_cast<int>(p0_.x), static_cast<int>(p0_.y), 5, 5, 0.0f, 0x888888FF, kFillModeSolid);
	Novice::DrawEllipse(static_cast<int>(p1_.x), static_cast<int>(p1_.y), 5, 5, 0.0f, 0x00FF00FF, kFillModeSolid); // p1は緑
	Novice::DrawEllipse(static_cast<int>(p2_.x), static_cast<int>(p2_.y), 5, 5, 0.0f, 0x888888FF, kFillModeSolid);
	Novice::DrawEllipse(static_cast<int>(p3_.x), static_cast<int>(p3_.y), 5, 5, 0.0f, 0x888888FF, kFillModeSolid);

	// 3. t の位置に点を表示する（赤い円）
	Novice::DrawEllipse(static_cast<int>(currentPos_.x), static_cast<int>(currentPos_.y), 8, 8, 0.0f, 0xFF0000FF, kFillModeSolid);

	// 4. BezierDerivativeの結果を正規化して120倍し、点から線を引く（黄色い線）
	Vector2 dir = Vector3Mas::Normalize(currentTangent_);
	Vector2 lineEnd = currentPos_ + (dir * 120.0f);

	Novice::DrawLine(static_cast<int>(currentPos_.x), static_cast<int>(currentPos_.y), static_cast<int>(lineEnd.x), static_cast<int>(lineEnd.y), 0xFFFF00FF);
}

void Beziers::ImguiUpdate() {// 3. imguiでtを0～1の範囲で動かす
	ImGui::SliderFloat("t", &t_, 0.0f, 1.0f);

	// 5. imguiでp1を動かせるようにする
	ImGui::DragFloat2("p1", &p1_.x, 1.0f);

	// 5. B(t) と B'(t) の値を表示する
	ImGui::Separator();
	ImGui::Text("B(t)  : (%.2f, %.2f)", currentPos_.x, currentPos_.y);
	ImGui::Text("B'(t) : (%.2f, %.2f)", currentTangent_.x, currentTangent_.y);
}

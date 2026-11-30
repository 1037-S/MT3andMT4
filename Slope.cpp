#include "Slope.h"
#include <Novice.h>

float Slope::f(float x) { return 0.125f *x* x * x + 0.25f * x * x; }

float Slope::fPrime(float x) { return 0.375f * (x * x) + 0.5f * x; }

Vector2 Slope::WorldToScreen(const Vector2& worldPos) const { return {kOriginScreen_.x + worldPos.x * kPixelsPerMeter_, kOriginScreen_.y - worldPos.y * kPixelsPerMeter_}; }

void Slope::Initialize() {
	x_ = 0.0f;
	pos_ = {x_, f(x_)};
	slope_ = fPrime(x_);
	forward_ = vMas_.Normalize(Vector2{1.0f, slope_});
}

void Slope::ImguiUpdate() {// 5. ImGuiで x, f(x), 向きを表示
	ImGui::Begin("Slope Info");
	ImGui::Text("x     : %.3f m", x_);
	ImGui::Text("f(x)  : %.3f m", pos_.y);
	ImGui::Text("Dir   : (%.3f, %.3f)", forward_.x, forward_.y);
	ImGui::End();
}

void Slope::Update() {
	const float kMoveSpeed = 0.02f;
	if (Novice::CheckHitKey(DIK_A)) {
		x_ -= kMoveSpeed;
	}
	if (Novice::CheckHitKey(DIK_D)) {
		x_ += kMoveSpeed;
	}
	// xを0～2に収める
	x_ = std::clamp(x_, 0.0f, 2.0f);

	// ワールド座標での位置と傾き・向きを更新
	pos_ = {x_, f(x_)};
	slope_ = fPrime(x_);


	forward_ = vMas_.Normalize(Vector2{1.0f, slope_});
}

void Slope::Draw() {
	const int kDivisions = 40;
	const float kMinX = 0.0f;
	const float kMaxX = 2.0f;
	const float kStep = (kMaxX - kMinX) / kDivisions;

	for (int i = 0; i < kDivisions; ++i) {
		float x0 = kMinX + kStep * i;
		float x1 = kMinX + kStep * (i + 1);

		Vector2 p0Screen = WorldToScreen({x0, f(x0)});
		Vector2 p1Screen = WorldToScreen({x1, f(x1)});

		Novice::DrawLine(static_cast<int>(p0Screen.x), static_cast<int>(p0Screen.y), static_cast<int>(p1Screen.x), static_cast<int>(p1Screen.y), WHITE);
	}

	Vector2 up = {-forward_.y, forward_.x};

	const float wheelBase = 0.15f;   // 中心から前輪・後輪までの距離
	const float wheelRadius = 0.05f; // タイヤの半径
	const float bodyHeight = 0.12f;  // 車体の高さ

	
	Vector2 backWheelWorld = {pos_.x - forward_.x * wheelBase + up.x * wheelRadius, pos_.y - forward_.y * wheelBase + up.y * wheelRadius};
	Vector2 frontWheelWorld = {pos_.x + forward_.x * wheelBase + up.x * wheelRadius, pos_.y + forward_.y * wheelBase + up.y * wheelRadius};

	
	Vector2 seatWorld = {pos_.x - forward_.x * (wheelBase * 0.6f) + up.x * bodyHeight, pos_.y - forward_.y * (wheelBase * 0.6f) + up.y * bodyHeight};
	Vector2 handleWorld = {pos_.x + forward_.x * (wheelBase * 0.5f) + up.x * (bodyHeight * 1.2f), pos_.y + forward_.y * (wheelBase * 0.5f) + up.y * (bodyHeight * 1.2f)};
	Vector2 centerWorld = {pos_.x + up.x * wheelRadius, pos_.y + up.y * wheelRadius};
	
	Vector2 sBackWheel = WorldToScreen(backWheelWorld);
	Vector2 sFrontWheel = WorldToScreen(frontWheelWorld);
	Vector2 sSeat = WorldToScreen(seatWorld);
	Vector2 sHandle = WorldToScreen(handleWorld);
	Vector2 sCenter = WorldToScreen(centerWorld);
	int sRadius = static_cast<int>(wheelRadius * kPixelsPerMeter_);

	Novice::DrawLine(static_cast<int>(sBackWheel.x), static_cast<int>(sBackWheel.y), static_cast<int>(sFrontWheel.x), static_cast<int>(sFrontWheel.y), RED);
	
	Novice::DrawEllipse(static_cast<int>(sBackWheel.x), static_cast<int>(sBackWheel.y), sRadius, sRadius, 0.0f, WHITE, kFillModeSolid);
	Novice::DrawEllipse(static_cast<int>(sFrontWheel.x), static_cast<int>(sFrontWheel.y), sRadius, sRadius, 0.0f, WHITE, kFillModeSolid);
}



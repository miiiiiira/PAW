#include "../../Object.h"
#include "../../Component/Graphics/Render3D.h"

#include "SkyDome.h"

namespace
{
	// Šp“x‚Ì‘Œ¸’l
	constexpr float ANGLE_STEP_X = 0.02f;	// XŽ²
	constexpr float ANGLE_STEP_Y = 0.01f;	// YŽ²
	constexpr float ANGLE_MAX = 360.0f;		// Å‘å’l
}

SkyDome::SkyDome()
{
}

SkyDome::~SkyDome()
{
}

void SkyDome::Init(void)
{
	// À•W‚ÌÝ’è
	transform_ = owner_->AddComponent<Transform>();
	transform_->scale_ = { 100.0f,100.0f ,100.0f };

	// 3Dƒ‚ƒfƒ‹Ý’è
	render3D_ = owner_->AddComponent<Render3D>();
	render3D_->Init();
	render3D_->SetModel("Data/Model/Object/SkyDome/Skydome.mv1");
}

void SkyDome::Update(void)
{
	// Ž©“]‚ð‚·‚é‚æ‚¤‚ÉŠp“x‚ð•ÏX
	angle_.x += ANGLE_STEP_X;
	if (angle_.x > ANGLE_MAX)
	{
		angle_.x = angle_.x - ANGLE_MAX;
	}

	angle_.y += ANGLE_STEP_Y;
	if (angle_.y > ANGLE_MAX)
	{
		angle_.y = angle_.y - ANGLE_MAX;
	}

	// ŽÀÛ‚ÉŽg—p‚·‚éŠp“x‚ÉŠi”[
	transform_->angle_ = {
		angle_.x * DX_PI_F / 180.0f,
		angle_.y * DX_PI_F / 180.0f,
		0.0f };
}

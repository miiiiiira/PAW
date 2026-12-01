#include "../../Object.h"
#include "../../Component/Graphics/Render3D.h"
#include "../../Component/Graphics/RenderShadow.h"
#include "../../Component/Animation/Animation.h"

#include "ClearPlayer.h"

namespace
{
	// アニメーション設定
	constexpr float ANIM_SPEED_STANDING_IDLE = 0.7f;
	constexpr float ANIM_SPEED_SITTING_IDLE = 0.7f;
	constexpr float ANIM_SPEED_WALK = 0.7f;
	constexpr float ANIM_SPEED_RUN = 0.6f;
	constexpr float ANIM_SPEED_JUMP = 0.7f;
	constexpr float ANIM_SPEED_PUNCH = 0.6f;
	constexpr float ANIM_SPEED_PUNCH_2 = 0.6f;
	constexpr float ANIM_SPEED_PUNCH_3 = 0.5f;
	constexpr float ANIM_SPEED_SCRATCH = 0.7f;
	constexpr float ANIM_SPEED_LOAF = 0.7f;
	constexpr float ANIM_SPEED_GROOMING = 0.7f;
}

ClearPlayer::ClearPlayer(void)
{
}

ClearPlayer::~ClearPlayer(void)
{
}

void ClearPlayer::Init(void)
{
	// コンポーネントの追加
	AddComponets();
}

void ClearPlayer::SetParam(VECTOR pos, VECTOR angle, VECTOR scale, PLAYER_ANIMATION anim)
{
	// 座標を設定
	transform_->pos_ = pos;

	// 角度を設定
	transform_->angle_ = angle;

	// 大きさを設定
	transform_->scale_ = scale;
	MV1SetScale(render3D_->GetModel(), transform_->scale_);

	// アニメーション変更
	animation_->Play(static_cast<int>(anim));
}

void ClearPlayer::AddComponets(void)
{
	// 座標の設定
	transform_ = owner_->AddComponent<Transform>();

	// 3Dモデル設定
	render3D_ = owner_->AddComponent<Render3D>();
	render3D_->Init();
	render3D_->SetModel("Data/Model/Player/Player.mv1");
	// 3Dモデルシャドウ設定
	render3DShadow_ = owner_->AddComponent<RenderShadow>();
	render3DShadow_->Init();
	render3DShadow_->SetModel("Data/Model/Object/Shadow/Shadow.mv1", { 0.5f,1.0f,0.5f });

	// アニメーション設定
	animation_ = owner_->AddComponent<Animation>();
	animation_->Init();
	// アニメーション登録
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::STANDING_IDLE),
		ANIM_SPEED_STANDING_IDLE,
		static_cast<int>(PLAYER_ANIMATION::STANDING_IDLE));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::SITTING_IDLE),
		ANIM_SPEED_SITTING_IDLE,
		static_cast<int>(PLAYER_ANIMATION::SITTING_IDLE));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::WALK),
		ANIM_SPEED_WALK,
		static_cast<int>(PLAYER_ANIMATION::WALK));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::RUN),
		ANIM_SPEED_RUN,
		static_cast<int>(PLAYER_ANIMATION::RUN));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::JUMP),
		ANIM_SPEED_JUMP,
		static_cast<int>(PLAYER_ANIMATION::JUMP));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::PUNCH),
		ANIM_SPEED_PUNCH,
		static_cast<int>(PLAYER_ANIMATION::PUNCH));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::PUNCH_2),
		ANIM_SPEED_PUNCH_2,
		static_cast<int>(PLAYER_ANIMATION::PUNCH_2));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::PUNCH_3),
		ANIM_SPEED_PUNCH_3,
		static_cast<int>(PLAYER_ANIMATION::PUNCH_3));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::SCRATCH),
		ANIM_SPEED_SCRATCH,
		static_cast<int>(PLAYER_ANIMATION::SCRATCH));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::LOAF),
		ANIM_SPEED_LOAF,
		static_cast<int>(PLAYER_ANIMATION::LOAF));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::GROOMING),
		ANIM_SPEED_GROOMING,
		static_cast<int>(PLAYER_ANIMATION::GROOMING));
}
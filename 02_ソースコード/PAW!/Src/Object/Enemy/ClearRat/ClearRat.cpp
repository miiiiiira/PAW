#include "../../Object.h"
#include "../../Component/Graphics/Render3D.h"
#include "../../Component/Graphics/RenderShadow.h"
#include "../../Component/Animation/Animation.h"

#include "ClearRat.h"

namespace
{
	// アニメーション設定
	constexpr float ANIM_SPEED_IDLE = 0.6f;
	constexpr float ANIM_SPEED_MOVE = 0.8f;
	constexpr float ANIM_SPEED_MOVECLOSER = 0.6f;
	constexpr float ANIM_SPEED_DEAD = 0.6f;
	constexpr float ANIM_SPEED_ATTACK_START = 0.1f;
	constexpr float ANIM_SPEED_ATTACK = 0.8f;
	constexpr float ANIM_SPEED_ATTACK_END = 0.6f;
	constexpr float ANIM_SPEED_ORDER = 0.5f;
	constexpr float ANIM_SPEED_SUPPORT = 0.5f;
	constexpr float ANIM_SPEED_SUPPORT2 = 0.4f;
	constexpr float ANIM_SPEED_ESCAPE = 0.4f;
	constexpr float ANIM_SPEED_ESCAPE2 = 0.6f;
}

ClearRat::ClearRat(void)
{
}

ClearRat::~ClearRat(void)
{
}

void ClearRat::Load(void)
{
}

void ClearRat::Init(void)
{
	// コンポーネントの追加
	AddComponets();
}

void ClearRat::Update(void)
{
}

void ClearRat::Draw3D(void)
{
}

void ClearRat::SetParam(VECTOR pos, VECTOR angle, VECTOR scale, RAT_ANIMATION anim)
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

void ClearRat::AddComponets(void)
{
	// 座標の設定
	transform_ = owner_->AddComponent<Transform>();

	// 3Dモデル設定
	render3D_ = owner_->AddComponent<Render3D>();
	render3D_->Init();
	render3D_->SetModel("Data/Model/Enemy/Mouse/Mouse.mv1");
	// 3Dモデルシャドウ設定
	render3DShadow_ = owner_->AddComponent<RenderShadow>();
	render3DShadow_->Init();
	render3DShadow_->SetModel("Data/Model/Object/Shadow/Shadow.mv1", { 0.25f,1.0f,0.25f });

	// アニメーション設定
	animation_ = owner_->AddComponent<Animation>();
	animation_->Init();
	// アニメーション登録
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::IDLE),
		ANIM_SPEED_IDLE,
		static_cast<int>(RAT_ANIMATION::IDLE));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::MOVE),
		ANIM_SPEED_MOVE,
		static_cast<int>(RAT_ANIMATION::MOVE));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::MOVECLOSER),
		ANIM_SPEED_MOVECLOSER,
		static_cast<int>(RAT_ANIMATION::MOVECLOSER));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::DEAD),
		ANIM_SPEED_DEAD,
		static_cast<int>(RAT_ANIMATION::DEAD));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::ATTACK_START),
		ANIM_SPEED_ATTACK_START,
		static_cast<int>(RAT_ANIMATION::ATTACK_START));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::ATTACK),
		ANIM_SPEED_ATTACK,
		static_cast<int>(RAT_ANIMATION::ATTACK));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::ATTACK_END),
		ANIM_SPEED_ATTACK,
		static_cast<int>(RAT_ANIMATION::ATTACK_END));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::ORDER),
		ANIM_SPEED_ORDER,
		static_cast<int>(RAT_ANIMATION::ORDER));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::SUPPORT),
		ANIM_SPEED_SUPPORT,
		static_cast<int>(RAT_ANIMATION::SUPPORT));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::SUPPORT2),
		ANIM_SPEED_SUPPORT2,
		static_cast<int>(RAT_ANIMATION::SUPPORT2));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::ESCAPE),
		ANIM_SPEED_ESCAPE,
		static_cast<int>(RAT_ANIMATION::ESCAPE));
	animation_->AddInFbx(
		static_cast<int>(RAT_ANIMATION::ESCAPE2),
		ANIM_SPEED_ESCAPE2,
		static_cast<int>(RAT_ANIMATION::ESCAPE2));
}
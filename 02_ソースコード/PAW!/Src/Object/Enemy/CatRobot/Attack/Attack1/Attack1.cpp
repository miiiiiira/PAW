#include "../../../../Object.h"
#include "../../../../../Collision/3DCollider/SphereCollider.h"
#include "../../../../Component/Graphics/Render3D.h"
#include "../../../../../Audio/AudioManager.h"
#include "../../../../../Graphics/EffectResManager.h"

#include "Attack1.h"

namespace
{
	// 移動方向
	constexpr VECTOR MOVE_DIR = { 0.0f,-1.0f,0.0f };

	// 初期Y座標
	constexpr float POS_Y = 1000.0f;

	// エフェクトの大きさ
	constexpr float EFFECT_SCALE = 100.0f;
}

Attack1::Attack1(void)
{
	// 攻撃状態
	// 初期化関数
	stateCtrl_.initStateTable_[ATTACK1_STATE_IDLE] = InitIdle;
	stateCtrl_.initStateTable_[ATTACK1_STATE_MOVE] = InitMove;
	stateCtrl_.initStateTable_[ATTACK1_STATE_END] = InitEnd;
	// 更新関数
	stateCtrl_.updateStateTable_[ATTACK1_STATE_IDLE] = UpdateIdle;
	stateCtrl_.updateStateTable_[ATTACK1_STATE_MOVE] = UpdateMove;
	stateCtrl_.updateStateTable_[ATTACK1_STATE_END] = UpdateEnd;
}

Attack1::~Attack1(void)
{
}

void Attack1::Init(void)
{
	AddComponets();

	// 移動方向初期化
	info_.moveDir_ = MOVE_DIR;

	info_.isPlayEffect_ = false;
	// 終了状態へ
	ChangeState(ATTACK1_STATE_END);
}

void Attack1::Update(void)
{
	// 状態別更新処理
	UpdateState();
}

void Attack1::Draw3D(void)
{
	if (stateCtrl_.state_ == ATTACK1_STATE_END)return;

	DrawCone3D(
		{ transform_->pos_.x,-1.0f,transform_->pos_.z },
		{ transform_->pos_.x,1.0f,transform_->pos_.z },
		100.0f,
		16,
		0xff0000,
		0xff0000,
		true
	);
}

void Attack1::StartAttack(VECTOR pos, int idleCount, float speed)
{
	// 指定の座標を設定
	transform_->pos_ = pos;
	// Y座標は固定
	transform_->pos_.y = POS_Y;

	// 待機時間を設定
	info_.idleCount_ = idleCount;

	// 移動速度設定
	info_.moveSpeed_ = speed;

	// 待機状態へ
	ChangeState(ATTACK1_STATE_IDLE);
}

void Attack1::UpdateState(void)
{
	// Transformがなければ処理しない
	if (!transform_) return;

	// nullチェック
	if (stateCtrl_.updateStateTable_[stateCtrl_.state_])
	{
		// 状態別更新
		stateCtrl_.updateStateTable_[stateCtrl_.state_](*this);
	}
}

void Attack1::InitIdle(Attack1& attack1)
{
	// 描画
	attack1.render3D_->SetIsDraw(true);
}

void Attack1::InitMove(Attack1& attack1)
{
	// タグを攻撃へ
	attack1.sphereCollder_->SetCollisionTag(CollisionTag::ENEMY_ATTACK);

	// エフェクトを再生予定設定
	attack1.info_.isPlayEffect_ = true;
}

void Attack1::InitEnd(Attack1& attack1)
{
	// 攻撃として動いた後の終了時のみエフェクト再生
	if (attack1.info_.isPlayEffect_)
	{
		// エフェクト再生
		switch (attack1.info_.tag_)
		{
		case ATTACK1_TAG::APPLE:
			EffectResManager::GetInstance()->PlayEffect(
				EFFECT_SCALE,
				{},
				attack1.transform_->pos_,
				EffectResManager::TYPE::BREAK_APPLE);
			break;

		case ATTACK1_TAG::PEAR:
			EffectResManager::GetInstance()->PlayEffect(
				EFFECT_SCALE,
				{},
				attack1.transform_->pos_,
				EffectResManager::TYPE::BREAK_PEAR);
			break;

		case ATTACK1_TAG::ONION:
			EffectResManager::GetInstance()->PlayEffect(
				EFFECT_SCALE,
				{},
				attack1.transform_->pos_,
				EffectResManager::TYPE::BREAK_ONION);
			break;

		case ATTACK1_TAG::TOMATO:
			EffectResManager::GetInstance()->PlayEffect(
				EFFECT_SCALE,
				{},
				attack1.transform_->pos_,
				EffectResManager::TYPE::BREAK_TOMATO);
			break;

		case ATTACK1_TAG::PEPPER:
			EffectResManager::GetInstance()->PlayEffect(
				EFFECT_SCALE,
				{},
				attack1.transform_->pos_,
				EffectResManager::TYPE::BREAK_PEPPER);
			break;

		default:
			break;
		}
	}
	attack1.info_.isPlayEffect_ = false;

	// タグをNONEへ
	attack1.sphereCollder_->SetCollisionTag(CollisionTag::NONE);

	// 座標初期化
	attack1.transform_->pos_ = {};

	// 描画しない
	attack1.render3D_->SetIsDraw(false);
}

void Attack1::UpdateIdle(Attack1& attack1)
{
	attack1.info_.idleCount_--;

	// カウントが0になったら
	if (attack1.info_.idleCount_ <= 0)
	{
		// カウントを0に初期化
		attack1.info_.idleCount_ = 0;

		// 攻撃1落下音
		AudioManager::GetInstance()->PlaySE(SoundID::SE_ROBOT_ATTACK1);

		// 移動状態へ
		attack1.ChangeState(ATTACK1_STATE_MOVE);
	}
}

void Attack1::UpdateMove(Attack1& attack1)
{
	// 移動
	attack1.Move();

	// 地面についていたら
	if (attack1.transform_->pos_.y <= 0.0f)
	{
		// 終了状態へ
		attack1.ChangeState(ATTACK1_STATE_END);
	}
}

void Attack1::UpdateEnd(Attack1& attack1)
{
}

void Attack1::ChangeState(ATTACK1_STATE state)
{
	// 指定されたステートへ変更
	stateCtrl_.state_ = state;

	// nullチェック
	if (stateCtrl_.initStateTable_[stateCtrl_.state_])
	{
		// 状態別初期化
		stateCtrl_.initStateTable_[stateCtrl_.state_](*this);
	}
}

void Attack1::AddComponets(void)
{
	// 座標の設定
	transform_ = owner_->AddComponent<Transform>();
	transform_->pos_ = {};
	transform_->angle_ = {};
	transform_->scale_ = { 4.0f,4.0f,4.0f };

	// 3Dモデル設定
	render3D_ = owner_->AddComponent<Render3D>();
	render3D_->SetTransform(transform_);
	render3D_->SetModel(info_.modelPath_);

	// 当たり判定の設定(球)
	sphereCollder_ = owner_->AddComponent<SphereCollider>();
	sphereCollder_->SetTransform(transform_);
	// 球の設定
	sphereCollder_->SetCenterOffset({});
	sphereCollder_->SetRadius(ATTACK1_RADIUS);
	// タグの設定
	sphereCollder_->SetCollisionTag(CollisionTag::NONE);
	sphereCollder_->SetInverseMass(0.0f);
}

void Attack1::Move(void)
{
	// 移動速度が0以下であれば処理を行わない
	if (info_.moveSpeed_ <= 0.0f)return;

	// 方向×スピードで移動量を作って、座標に足して移動
	transform_->pos_ =
		VAdd(transform_->pos_,
			VScale(info_.moveDir_, info_.moveSpeed_));
}

void Attack1::OnCollision(Collider* other)
{
	// 衝突したオブジェクトをタグごとに判別
	switch (other->GetCollisionTag())
	{
	case CollisionTag::PLAYER:
		// プレイヤー本体と接触した
		// 攻撃後の隙状態へ
		ChangeState(ATTACK1_STATE_END);
		break;

	default:
		break;
	}
}

#include "../../../../Object.h"
#include "../../../../Component/Graphics/Render3D.h"
#include "../../../../../Collision/3DCollider/CylinderCollider.h"
#include "../../../../../Audio/AudioManager.h"

#include "PlateAttack.h"

namespace
{
	// Y座標
	constexpr float POS_Y = 70.0f;			

	// 振動設定
	constexpr int SHAKE_TIME = 20;			// 振動時間
	constexpr int SHAKE_LEVEL = 5;			// 振動量
	constexpr int SHAKE_INTERVAL_FRAME = 3; // 振動の向きを切り替えるフレーム間隔
}

PlateAttack::PlateAttack(void)
{
	// 攻撃状態
	// 初期化関数
	stateCtrl_.initStateTable_[PLATE_ATTACK_STATE_IDLE] = InitIdle;
	stateCtrl_.initStateTable_[PLATE_ATTACK_STATE_PREPARE] = InitPrepare;
	stateCtrl_.initStateTable_[PLATE_ATTACK_STATE_MOVE] = InitMove;
	stateCtrl_.initStateTable_[PLATE_ATTACK_STATE_END] = InitEnd;
	// 更新関数
	stateCtrl_.updateStateTable_[PLATE_ATTACK_STATE_IDLE] = UpdateIdle;
	stateCtrl_.updateStateTable_[PLATE_ATTACK_STATE_PREPARE] = UpdatePrepare;
	stateCtrl_.updateStateTable_[PLATE_ATTACK_STATE_MOVE] = UpdateMove;
	stateCtrl_.updateStateTable_[PLATE_ATTACK_STATE_END] = UpdateEnd;
}

void PlateAttack::Init(void)
{
	AddComponets();



	// 終了状態へ
	ChangeState(PLATE_ATTACK_STATE_END);
}

void PlateAttack::Update(void)
{
	// 状態別更新処理
	UpdateState();
}

void PlateAttack::StartAttack(VECTOR pos, VECTOR moveDir, float moveDistance, int idleCount, float moveSpeed)
{
	// 指定の座標を設定
	transform_->pos_ = pos;
	// Y座標は固定
	transform_->pos_.y = POS_Y;

	// 向きを設定
	info_.moveDir_ = moveDir;

	// 移動距離を設定
	info_.moveDistance_ = moveDistance;

	// 目的地を設定
	info_.goalPos_ =
		VAdd(transform_->pos_,
			VScale(info_.moveDir_, moveDistance));

	// 待機時間を設定
	info_.idleCount_ = idleCount;

	// 移動速度を設定
	info_.moveSpeed_ = moveSpeed;

	// 待機状態へ
	ChangeState(PLATE_ATTACK_STATE_IDLE);
}

void PlateAttack::UpdateState(void)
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

void PlateAttack::InitIdle(PlateAttack& plateAttack)
{
	// 描画しない
	plateAttack.render3D_->SetIsDraw(true);
}

void PlateAttack::InitPrepare(PlateAttack& plateAttack)
{
	plateAttack.info_.hitStopCounter_ = SHAKE_TIME;
}

void PlateAttack::InitMove(PlateAttack& plateAttack)
{
	// Y座標を初期化しておく
	plateAttack.transform_->pos_.y = plateAttack.info_.goalPos_.y;

	// タグを攻撃へ
	plateAttack.cylinderCollider_->SetCollisionTag(CollisionTag::ENEMY_ATTACK);
}

void PlateAttack::InitEnd(PlateAttack& plateAttack)
{
	// タグをNONEへ
	plateAttack.cylinderCollider_->SetCollisionTag(CollisionTag::NONE);

	// 座標初期化
	plateAttack.transform_->pos_ = {};

	// 描画しない
	plateAttack.render3D_->SetIsDraw(false);
}

void PlateAttack::UpdateIdle(PlateAttack& plateAttack)
{
	plateAttack.info_.idleCount_--;

	// カウントが0になったら
	if (plateAttack.info_.idleCount_ <= 0)
	{
		// カウントを0に初期化
		plateAttack.info_.idleCount_ = 0;

		// 移動状態へ
		plateAttack.ChangeState(PLATE_ATTACK_STATE_PREPARE);
	}
}

void PlateAttack::UpdatePrepare(PlateAttack& plateAttack)
{
	// 振動処理
	// 現在のカメラ座標を取得
	if (plateAttack.info_.hitStopCounter_ > 0) {

		// 振動先をカウンターから計算する----------
		// 0 or 1
		int shake = (plateAttack.info_.hitStopCounter_ / SHAKE_INTERVAL_FRAME) % 2;
		// 0 or 2　中心を作る
		shake *= 2;
		// -1 or 1　0を中心にする
		shake -= 1;
		// 振れ幅を付ける
		shake *= SHAKE_LEVEL;
		// ----------------------------------------

		plateAttack.transform_->pos_.x -= shake;
		plateAttack.transform_->pos_.y += shake;

		plateAttack.info_.hitStopCounter_--;
	}
	else
	{
		// カウントが0になったら
		plateAttack.info_.hitStopCounter_ = 0;
		// 移動状態へ
		plateAttack.ChangeState(PLATE_ATTACK_STATE_MOVE);
		// 攻撃2
		AudioManager::GetInstance()->PlaySE(SoundID::SE_ROBOT_ATTACK2);
	}
}

void PlateAttack::UpdateMove(PlateAttack& plateAttack)
{
	// 移動
	plateAttack.Move();

	// 距離を調べる
	VECTOR vec = VSub(plateAttack.transform_->pos_, plateAttack.info_.goalPos_);
	float distance = vec.x * vec.x + vec.z * vec.z;

	// 目標距離を超えていたら
	if (distance >= plateAttack.info_.moveDistance_ * plateAttack.info_.moveDistance_)
	{
		// 終了状態へ
		plateAttack.ChangeState(PLATE_ATTACK_STATE_END);
	}
}

void PlateAttack::UpdateEnd(PlateAttack& attack2)
{
}

void PlateAttack::ChangeState(PLATE_ATTACK_STATE state)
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

void PlateAttack::AddComponets(void)
{
	// 座標の設定
	transform_ = owner_->AddComponent<Transform>();
	transform_->pos_ = {};
	transform_->angle_ = {};
	transform_->scale_ = { 1.0f,1.0f,1.0f };

	// 3Dモデル設定
	render3D_ = owner_->AddComponent<Render3D>();
	render3D_->SetTransform(transform_);
	render3D_->SetModel("Data/Model/Enemy/NekoBot/Plate/Plate.mv1");

	// 当たり判定の設定(円柱)
	cylinderCollider_ = owner_->AddComponent<CylinderCollider>();
	cylinderCollider_->SetTransform(transform_);
	// 円柱の設定
	cylinderCollider_->SetCenterOffset({});
	cylinderCollider_->SetRadius(PLATE_RADIUS);
	cylinderCollider_->SetHeight(PLATE_HEIGHT);
	// タグの設定
	cylinderCollider_->SetCollisionTag(CollisionTag::NONE);
	cylinderCollider_->SetInverseMass(0.0f);
}

void PlateAttack::Move(void)
{
	// 移動速度が0以下であれば処理を行わない
	if (info_.moveSpeed_ <= 0.0f)return;

	// 方向×スピードで移動量を作って、座標に足して移動
	transform_->pos_ =
		VAdd(transform_->pos_,
			VScale(info_.moveDir_, info_.moveSpeed_));
}

void PlateAttack::OnCollision(Collider* other)
{
	// 衝突したオブジェクトをタグごとに判別
	switch (other->GetCollisionTag())
	{
	case CollisionTag::PLAYER:
		// プレイヤー本体と接触した
		break;

	default:
		break;
	}
}

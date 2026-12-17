#include "../../Object.h"
#include "../../Component/Graphics/Render3D.h"
#include "../../Component/Graphics/RenderShadow.h"
#include "../../Component/Animation/Animation.h"
#include "../../Camera/CameraUtility.h"
#include "../../../Collision/3DCollider/CapsuleCollider.h"
#include "../../Stage/Table/Table.h"
#include "../../../Math/Math.h"
#include "../../../Audio/AudioManager.h"
#include "../Wave/WaveManager.h"
#include "../../../Graphics/EffectResManager.h"
#include "../../../Input/InputManager.h"

#include "Rat.h"

namespace
{
	// リミット設定
	constexpr int INVINCIBLE_TIME = 10;		// 無敵時間
	constexpr int WAIT_TIME = 120;			// 待機時間
	constexpr int SWAY_NUM_MAX = 4;			// 揺れの最大回数
	constexpr int RANDOM_RIMIT = 1000;		// ランダム用の最大係数

	// 移動設定
	constexpr float MOVE_SPEED = 5.0f;				// 移動速度
	constexpr float DEAD_MOVE_SPEED = 15.0f;		// 死亡時の移動速度
	constexpr float MOVE_SPEED_EVENT = 5.0f;		// イベントシーンの移動速度
	constexpr float DEAD_MOVE_SPEED_EVENT = 8.0f;	// イベントシーン死亡時の移動速度
	constexpr float MIN_MOVE_SPEED = 3.0f;			// 最低移動速度
	constexpr float ATTACK_MOVE_SPEED = 12.0f;		// 攻撃時の移動速度
	constexpr float APPROACH_MOVE_SPEED = 4.0f;		// ちょっと近づく時の移動速度
	constexpr float FORWARD_OFFSET = -0.3f;			// 前方向のオフセット

	// プレイヤーとの距離設定
	constexpr float MIN_DISTANCE = 170.0f;		// プレイヤーとの最小距離
	constexpr float MAX_DISTANCE = 200.0f;		// プレイヤーとの最大距離
	constexpr float MID_DISTANCE = (MIN_DISTANCE + MAX_DISTANCE) / 2.0f; // 最小距離と最大距離の中間の距離

	// 方向設定
	constexpr float ANGLE_COEFFICIENT = 0.2f;	// 補間の係数

	// 体力設定
	constexpr int DEFAULT_HP = 5;	// 初期HP

	// 重力設定
	constexpr float JUMP_POW = 17.0f;	// ジャンプ力
	constexpr float GRAVITY = -1.98f;	// 重力加速度
	constexpr float MAX_FALL = -10.0f;	// 最大落下速度

	// ダメージ系
	constexpr float HIT_REACT_FRICTION = 0.5f;							// ダメージ時のリアクション時の摩擦
	constexpr COLOR_F COLOR_DIF_DEFAULT = { 1.0f, 1.0f, 1.0f, 1.0f };	// 標準の拡散光色
	constexpr COLOR_F COLOR_DIF_BLINK = { 1.0f, 0.2f, 0.2f, 1.0f };		// ダメージ時の拡散光色

	// ヒットリアクション時
	static constexpr float HIT_REACT_MOVE_SPEED = 7.0f;			// 移動速度
	static constexpr float HIT_REACT_VELOCITY_Y = 5.0f;			// ジャンプ力
	static constexpr float HIT_REACT_MOVE_SPEED_LONG = 15.0f;	// 移動速度
	static constexpr float HIT_REACT_VELOCITY_Y_LONG = 20.0f;	// ジャンプ力

	// アニメーション設定
	constexpr float ANIM_SPEED_IDLE = 0.6f;
	constexpr float ANIM_SPEED_MOVE = 0.7f;
	constexpr float ANIM_SPEED_MOVECLOSER = 0.6f;
	constexpr float ANIM_SPEED_DEAD = 0.5f;
	constexpr float ANIM_SPEED_ATTACK_START = 0.1f;
	constexpr float ANIM_SPEED_ATTACK = 0.8f;
	constexpr float ANIM_SPEED_ATTACK_END = 0.6f;
	constexpr float ANIM_SPEED_ORDER = 0.5f;
	constexpr float ANIM_SPEED_SUPPORT = 0.6f;
	constexpr float ANIM_SPEED_SUPPORT2 = 0.8f;
	constexpr float ANIM_SPEED_ESCAPE = 1.0f;
	constexpr float ANIM_SPEED_ESCAPE2 = 1.0f;

	// イベントシーン設定
	constexpr float EVENT_MOVE_DISTANCE = 430.0f;	// イベントシーン時の移動距離

	// 範囲外判定用座標処理
	constexpr float CLAMP_POS_RADIUS = 100.0f;

	// イベントシーン時の倒れたまでの時間
	constexpr int EVENT_DOWN_END_TIME = 140;
	// 逃げるまでの時間
	constexpr int RETREAT_TIME = 120;

	constexpr float EFFECT_POS_OFFSET_Y = 40.0f;	// エフェクトのY座標オフセット
}

Rat::Rat(void)
{
	// ネズミ状態
	// 初期化関数
	stateCtrl_.initStateTable_[RAT_STATE_EVENT_ORDER] = InitEventOrder;
	stateCtrl_.initStateTable_[RAT_STATE_EVENT_MOVE] = InitEventMove;
	stateCtrl_.initStateTable_[RAT_STATE_EVENT_IDLE] = InitEventIdle;
	stateCtrl_.initStateTable_[RAT_STATE_EVENT_DOWN] = InitEventDown;
	stateCtrl_.initStateTable_[RAT_STATE_EVENT_UP] = InitEventUp;
	stateCtrl_.initStateTable_[RAT_STATE_EVENT_RETREAT] = InitEventRetreat;
	stateCtrl_.initStateTable_[RAT_STATE_IDLE] = InitIdle;
	stateCtrl_.initStateTable_[RAT_STATE_MOVE] = InitMove;
	stateCtrl_.initStateTable_[RAT_STATE_RETREAT] = InitRetreat;
	stateCtrl_.initStateTable_[RAT_STATE_ATTACK] = InitAttack;
	stateCtrl_.initStateTable_[RAT_STATE_HIT] = InitHit;
	stateCtrl_.initStateTable_[RAT_STATE_DEAD] = InitDead;
	stateCtrl_.initStateTable_[RAT_STATE_END] = InitEnd;
	// 更新関数
	stateCtrl_.updateStateTable_[RAT_STATE_EVENT_ORDER] = UpdateEventOrder;
	stateCtrl_.updateStateTable_[RAT_STATE_EVENT_MOVE] = UpdateEventMove;
	stateCtrl_.updateStateTable_[RAT_STATE_EVENT_IDLE] = UpdateEventIdle;
	stateCtrl_.updateStateTable_[RAT_STATE_EVENT_DOWN] = UpdateEventDown;
	stateCtrl_.updateStateTable_[RAT_STATE_EVENT_UP] = UpdateEventUp;
	stateCtrl_.updateStateTable_[RAT_STATE_EVENT_RETREAT] = UpdateEventRetreat;
	stateCtrl_.updateStateTable_[RAT_STATE_IDLE] = UpdateIdle;
	stateCtrl_.updateStateTable_[RAT_STATE_MOVE] = UpdateMove;
	stateCtrl_.updateStateTable_[RAT_STATE_RETREAT] = UpdateRetreat;
	stateCtrl_.updateStateTable_[RAT_STATE_ATTACK] = UpdateAttack;
	stateCtrl_.updateStateTable_[RAT_STATE_HIT] = UpdateHit;
	stateCtrl_.updateStateTable_[RAT_STATE_DEAD] = UpdateDead;
	stateCtrl_.updateStateTable_[RAT_STATE_END] = UpdateEnd;

	// ネズミ待機状態
	// 初期化関数
	stateCtrl_.initIdleTable_[RAT_IDLE_WAIT] = InitIdleWait;
	stateCtrl_.initIdleTable_[RAT_IDLE_SWAY] = InitIdleSway;
	stateCtrl_.initIdleTable_[RAT_IDLE_APPROACH] = InitIdleApproach;
	// 更新関数
	stateCtrl_.updateIdleTable_[RAT_IDLE_WAIT] = UpdateIdleWait;
	stateCtrl_.updateIdleTable_[RAT_IDLE_SWAY] = UpdateIdleSway;
	stateCtrl_.updateIdleTable_[RAT_IDLE_APPROACH] = UpdateIdleApproach;

	// ネズミ攻撃状態
	// 初期化関数
	stateCtrl_.initAttackTable_[RAT_ATTACK_START] = InitAttackStart;
	stateCtrl_.initAttackTable_[RAT_ATTACKING] = InitAttacking;
	stateCtrl_.initAttackTable_[RAT_ATTACK_AFTER] = InitAttackAfter;
	stateCtrl_.initAttackTable_[RAT_ATTACK_END] = InitAttackEnd;
	// 更新関数
	stateCtrl_.updateAttackTable_[RAT_ATTACK_START] = UpdateAttackStart;
	stateCtrl_.updateAttackTable_[RAT_ATTACKING] = UpdateAttacking;
	stateCtrl_.updateAttackTable_[RAT_ATTACK_AFTER] = UpdateAttackAfter;
	stateCtrl_.updateAttackTable_[RAT_ATTACK_END] = UpdateAttackEnd;

	// ネズミ被ダメージ状態
	// 初期化関数
	stateCtrl_.initHitTable_[RAT_HIT_START] = InitHitStart;
	stateCtrl_.initHitTable_[RAT_HIT_STUN] = InitHitStun;
	stateCtrl_.initHitTable_[RAT_HIT_END] = InitHitEnd;
	// 更新関数
	stateCtrl_.updateHitTable_[RAT_HIT_START] = UpdateHitStart;
	stateCtrl_.updateHitTable_[RAT_HIT_STUN] = UpdateHitStun;
	stateCtrl_.updateHitTable_[RAT_HIT_END] = UpdateHitEnd;
}

Rat::~Rat(void)
{
	// 画像の解放
	DeleteGraph(exclamationMarkImage_);
}

void Rat::Load(void)
{
	// 画像の読み込み
	exclamationMarkImage_ = LoadGraph("Data/Image/Game/bikkurima-ku.png");
}

void Rat::Init(void)
{
	// コンポーネントの追加
	AddComponets();

	// ネズミの状態初期化
	ChangeState(RAT_STATE_END);
}

void Rat::Update(void)
{
	// 終了していたら処理を行わない
	if (stateCtrl_.state_ == RAT_STATE_END)	return;

#ifdef _DEBUG
	if (InputManager::GetInstance()->IsTrgDown(KEY_INPUT_K))
	{
		// 死亡させる
		ChangeState(RAT_STATE_DEAD);
	}
#endif // _DEBUG


	// 状態別更新処理
	UpdateState();

	// 重力処理
	ApplyGravity();

	// 無敵時間を更新
	UpdateInvincible();

	// エフェクトの場所を更新
	UpdateEffectPosition();

	// 座標を範囲内に収める
	ClampPosition();
}

void Rat::Draw3D(void)
{
	if (stateCtrl_.state_ != RAT_STATE_ATTACK)return;

	// 攻撃中の時だけ描画する
	if (stateCtrl_.attackState_ == RAT_ATTACK_START)
	{
		DrawBillboard3D(
			{ transform_->pos_.x, transform_->pos_.y + 130.0f, transform_->pos_.z },
			0.5f,
			0.5f,
			50.0f,
			0.0,
			exclamationMarkImage_,
			true);
	}
}

void Rat::UpdateState(void)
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

void Rat::InitEventOrder(Rat& rat)
{
	// 待機アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::IDLE));
}

void Rat::InitEventMove(Rat& rat)
{
	// 移動アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::MOVE));
}

void Rat::InitEventIdle(Rat& rat)
{
	// 待機アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::IDLE));
}

void Rat::InitEventDown(Rat& rat)
{
	// 待機アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::IDLE));
}

void Rat::InitEventUp(Rat& rat)
{
	// 待機時間初期化
	rat.info_.eventIdleTime_ = 0;
}

void Rat::InitEventRetreat(Rat& rat)
{
	// 待機時間初期化
	rat.info_.eventIdleTime_ = 0;
	// 向きを設定
	rat.info_.moveDir_ = { 0.0f,0.0f,1.0f };
	rat.transform_->angle_.y = atan2f(rat.info_.moveDir_.x, rat.info_.moveDir_.z);
	rat.transform_->angle_.y += DX_PI_F;
	// ネズミの移動速度を設定
	rat.info_.moveSpeed_ = MOVE_SPEED_EVENT;
	// 待機アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::ESCAPE));
}

void Rat::InitIdle(Rat& rat)
{
	// 待機状態を初期化
	rat.ChangeIdleState(RAT_IDLE_WAIT);
}

void Rat::InitMove(Rat& rat)
{
	// ネズミの移動速度を設定
	rat.info_.moveSpeed_ = MOVE_SPEED;
	// 移動アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::MOVE));
}

void Rat::InitRetreat(Rat& rat)
{
	// ネズミの移動速度を設定
	rat.info_.moveSpeed_ = MOVE_SPEED;
	// 移動アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::MOVE));
}

void Rat::InitAttack(Rat& rat)
{
	// 初期化
	rat.ChangeAttackState(RAT_ATTACK_START);
}

void Rat::InitHit(Rat& rat)
{
	// 最初の状態へ初期化
	rat.ChangeHitState(RAT_HIT_START);
}

void Rat::InitDead(Rat& rat)
{
	// 当たり判定を行わないようタグをNONEへ
	rat.capsuleCollder_->SetCollisionTag(CollisionTag::NONE);

	// 死亡アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::DEAD), false);

	// ネズミの移動速度を設定
	rat.info_.moveSpeed_ = DEAD_MOVE_SPEED;
}

void Rat::InitEnd(Rat& rat)
{
	rat.render3D_->SetIsDraw(false);
	// 影を消す
	rat.render3DShadow_->SetIsDraw(false);
}

void Rat::UpdateEventOrder(Rat& rat)
{
	rat.info_.eventIdleTime_++;

	if (rat.info_.eventAnimation_ != RAT_ANIMATION::MAX &&
		rat.info_.eventIdleTime_ > rat.info_.eventAnimationChangeTime_)
	{
		// 待機アニメーション再生
		rat.animation_->Play(static_cast<int>(rat.info_.eventAnimation_), rat.info_.isAnimationLoop_);
		rat.info_.eventAnimation_ = RAT_ANIMATION::MAX;
	}
	else if (rat.animation_->IsEnd())
	{
		// 待機アニメーション再生
		rat.animation_->Play(static_cast<int>(RAT_ANIMATION::IDLE));
	}
}

void Rat::UpdateEventMove(Rat& rat)
{
	// 移動処理
	rat.Move();

	// 距離を調べる
	VECTOR vec = VSub(rat.transform_->pos_, rat.info_.goalPos_);
	float distance = vec.x * vec.x + vec.z * vec.z;

	// 目標距離を超えていたら
	if (distance >= EVENT_MOVE_DISTANCE * EVENT_MOVE_DISTANCE)
	{
		// イベント時用待機状態へ
		rat.ChangeState(RAT_STATE_EVENT_IDLE);
	}
}

void Rat::UpdateEventIdle(Rat& rat)
{
	rat.info_.eventIdleTime_++;

	if (rat.info_.eventAnimation_ != RAT_ANIMATION::MAX &&
		rat.info_.eventIdleTime_ > rat.info_.eventAnimationChangeTime_)
	{
		// 待機アニメーション再生
		rat.animation_->Play(static_cast<int>(rat.info_.eventAnimation_), rat.info_.isAnimationLoop_);
		rat.info_.eventAnimation_ = RAT_ANIMATION::MAX;
	}
	else if (rat.animation_->IsEnd())
	{
		// 待機アニメーション再生
		rat.animation_->Play(static_cast<int>(RAT_ANIMATION::IDLE));
	}

	if (WaveManager::GetInstance().GetCurrentWave()->GetState() != WaveBase::WAVE_STATE::EVENT)
	{
		// 待機状態へ
		rat.ChangeState(RAT_STATE_IDLE);
	}
}

void Rat::UpdateEventDown(Rat& rat)
{
	// ぷれいやー
	rat.GetAngleToPlayer();

	// アニメーション変更時間になったら
	if (rat.info_.eventIdleTime_ < rat.info_.eventAnimationChangeTime_)
	{
		rat.info_.eventIdleTime_++;
		if (rat.info_.eventIdleTime_ >= rat.info_.eventAnimationChangeTime_)
		{
			// 死亡アニメーション再生
			rat.animation_->Play(static_cast<int>(RAT_ANIMATION::DEAD), false);
		}
		return;
	}

	// プレイヤーからネズミへの方向を算出
	VECTOR vec = VSub(rat.transform_->pos_, rat.playerTransform_->pos_);
	rat.info_.moveDir_ = VNorm(vec);

	if (rat.animation_->GetStep() < 20.0f)
	{
		// 移動処理
		rat.Move();
	}

	if (rat.animation_->IsEnd())
	{
		// 起き上がる状態へ
		rat.ChangeState(RAT_STATE_EVENT_UP);
	}
}

void Rat::UpdateEventUp(Rat& rat)
{
	// アニメーション変更時間になったら
	if (rat.info_.downTime_ < EVENT_DOWN_END_TIME)
	{
		rat.info_.downTime_++;
		if (rat.info_.downTime_ >= EVENT_DOWN_END_TIME)
		{
			// 少し跳ねさせる
			rat.info_.velocityY_ = 13.0f;
			// 待機アニメーション再生
			rat.animation_->Play(static_cast<int>(RAT_ANIMATION::IDLE));
			rat.info_.eventIdleTime_++;
		}
	}

	if (rat.info_.eventIdleTime_ > 0)
	{
		rat.info_.eventIdleTime_++;

		if (rat.info_.eventIdleTime_ > RETREAT_TIME)
		{
			// 逃亡状態へ
			rat.ChangeState(RAT_STATE_EVENT_RETREAT);
		}
	}
}

void Rat::UpdateEventRetreat(Rat& rat)
{
	rat.info_.eventIdleTime_++;

	// 砂煙エフェクトを再生
	EffectResManager::GetInstance()->PlayEffect(
		0.5f,
		{},
		rat.transform_->pos_,
		EffectResManager::TYPE::DUST_CLOUD);

	// 移動
	rat.Move();
}

void Rat::UpdateIdle(Rat& rat)
{
	// モデルがプレイヤーに向くようにする
	rat.GetAngleToPlayer();

	// nullチェック
	if (rat.stateCtrl_.updateIdleTable_[rat.stateCtrl_.idleState_])
	{
		// 状態別更新
		rat.stateCtrl_.updateIdleTable_[rat.stateCtrl_.idleState_](rat);
	}

	// 距離に応じて移動状態を更新する
	rat.UpdateMovementState();
}

void Rat::UpdateMove(Rat& rat)
{
	// ネズミからプレイヤーへの方向を算出
	rat.GetDirectionToPlayer();

	// モデルがプレイヤーに向くようにする
	rat.GetAngleToPlayer();

	// プレイヤーとの距離を詰めれたら
	if (rat.GetDistanceToPlayer() <= MAX_DISTANCE)
	{
		// 待機中へ
		rat.ChangeState(RAT_STATE_IDLE);
		return;
	}

	// 移動処理
	rat.Move();
}

void Rat::UpdateRetreat(Rat& rat)
{
	// プレイヤーから離れる方向を算出
	rat.GetDirectionToPlayer(true);

	// モデルがプレイヤーに向くようにする
	rat.GetAngleToPlayer();

	// プレイヤーと距離が取れたら
	if (rat.GetDistanceToPlayer() >= MIN_DISTANCE)
	{
		// 待機中へ
		rat.ChangeState(RAT_STATE_IDLE);
		return;
	}

	// 移動処理
	rat.Move();
}

void Rat::UpdateAttack(Rat& rat)
{
	// nullチェック
	if (rat.stateCtrl_.updateAttackTable_[rat.stateCtrl_.attackState_])
	{
		// 状態別更新
		rat.stateCtrl_.updateAttackTable_[rat.stateCtrl_.attackState_](rat);
	}
}

void Rat::UpdateHit(Rat& rat)
{
	// nullチェック
	if (rat.stateCtrl_.updateHitTable_[rat.stateCtrl_.hitState_])
	{
		// 状態別更新
		rat.stateCtrl_.updateHitTable_[rat.stateCtrl_.hitState_](rat);
	}
}

void Rat::UpdateDead(Rat& rat)
{
	if (rat.animation_->GetStep() < 20.0f)
	{
		rat.Move();
	}

	// アニメーションが終了していたら
	if (rat.animation_->IsEnd())
	{
		// 完全死亡へ
		rat.ChangeState(RAT_STATE_END);
	}
}

void Rat::UpdateEnd(Rat& rat)
{
}

void Rat::ChangeState(RAT_STATE state)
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

bool Rat::IsCanAttack(void)
{
	if (stateCtrl_.state_ == RAT_STATE_DEAD ||
		stateCtrl_.state_ == RAT_STATE_END)return false;

	bool isDistance = false;

	// プレイヤーとの距離を調べる
	float distance = GetDistanceToPlayer();

	// プレイヤーとの距離がちょうどよかったら
	if (distance < MAX_DISTANCE &&
		distance > MIN_DISTANCE)
	{
		isDistance = true;
	}

	// 待機中かつプレイヤーとの距離がちょうどよかったらtrueを返す
	return stateCtrl_.state_ == RAT_STATE_IDLE && isDistance;
}

void Rat::ResetRat(VECTOR pos, RAT_ANIMATION anim, int eventAnimationChangeTime, bool isLoop)
{
	// 指定の座標を設定
	transform_->pos_ = pos;

	// イベントシーン時の待機アニメーションを設定
	info_.eventAnimation_ = anim;

	// イベントシーン時の待機時間を設定
	info_.eventAnimationChangeTime_ = eventAnimationChangeTime;

	// アニメーションをループさせるかどうかを設定
	info_.isAnimationLoop_ = isLoop;

	// HPを初期化
	info_.hp_ = DEFAULT_HP;

	// 向きを設定
	info_.moveDir_ = { 0.0f,0.0f,-1.0f };
	transform_->angle_.y = atan2f(info_.moveDir_.x, info_.moveDir_.z);
	transform_->angle_.y += DX_PI_F;

	// 移動スピード設定
	info_.moveSpeed_ = MOVE_SPEED;

	// 目標座標を設定
	info_.goalPos_ =
		VAdd(transform_->pos_,
			VScale(info_.moveDir_, EVENT_MOVE_DISTANCE));

	// 待機時間初期化
	info_.eventIdleTime_ = 0;

	// 描画フラグをtrueにする
	render3D_->SetIsDraw(true);
	render3DShadow_->SetIsDraw(true);

	// タグの設定
	capsuleCollder_->SetCollisionTag(CollisionTag::ENEMY);

	// イベントシーン用にする
	ChangeState(RAT_STATE_EVENT_MOVE);
}

void Rat::ResetRatFirstEvent(VECTOR pos, RAT_ANIMATION anim, int eventAnimationChangeTime, bool isLoop)
{
	// 指定の座標を設定
	transform_->pos_ = pos;

	// イベントシーン時の待機アニメーションを設定
	info_.eventAnimation_ = anim;

	// イベントシーン時の待機時間を設定
	info_.eventAnimationChangeTime_ = eventAnimationChangeTime;

	// アニメーションをループさせるかどうかを設定
	info_.isAnimationLoop_ = isLoop;

	// HPを初期化
	info_.hp_ = 1;

	// 向きを設定
	info_.moveDir_ = { 0.0f,0.0f,-1.0f };
	transform_->angle_.y = atan2f(info_.moveDir_.x, info_.moveDir_.z);
	transform_->angle_.y += DX_PI_F;

	// 描画フラグをtrueにする
	render3D_->SetIsDraw(true);
	render3DShadow_->SetIsDraw(true);

	// 最終イベントシーン用にする
	ChangeState(RAT_STATE_EVENT_ORDER);
}

void Rat::ResetRatEvent(VECTOR pos)
{
	// 指定の座標を設定
	transform_->pos_ = pos;

	// イベントシーン時の待機時間を設定
	info_.eventAnimationChangeTime_ = EVENT_DOWN_TIME;

	// HPを初期化
	info_.hp_ = 1;

	// ネズミの移動速度を設定
	info_.moveSpeed_ = DEAD_MOVE_SPEED_EVENT;

	// 向きを設定
	info_.moveDir_ = { 0.0f,0.0f,-1.0f };
	transform_->angle_.y = atan2f(info_.moveDir_.x, info_.moveDir_.z);
	transform_->angle_.y += DX_PI_F;

	// 倒れた後の時間カウント初期化
	info_.downTime_ = 0;

	// 待機時間初期化
	info_.eventIdleTime_ = 0;

	// 描画フラグをtrueにする
	render3D_->SetIsDraw(true);
	render3DShadow_->SetIsDraw(true);

	// 最終イベントシーン用にする
	ChangeState(RAT_STATE_EVENT_DOWN);
}

void Rat::SetEventEndPos(VECTOR pos)
{
	// 指定の座標を設定
	transform_->pos_ =
		VAdd(pos,
			VScale(info_.moveDir_, EVENT_MOVE_DISTANCE));

	// 待機状態へ
	ChangeState(RAT_STATE_IDLE);
}

void Rat::InitIdleWait(Rat& rat)
{
	// ネズミの移動速度を設定
	rat.info_.moveSpeed_ = 0.0f;

	// 待機時間の初期化
	rat.info_.waitTime_ = 0;

	// 待機アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::IDLE));
}

void Rat::InitIdleSway(Rat& rat)
{
	// 揺れ時間初期化
	rat.info_.swayTime_ = 0;
	// 実際に揺れた回数初期化
	rat.info_.swayTotalNum_ = 0;
	// 指定されたジャンプ力を設定
	rat.info_.velocityY_ = JUMP_POW;
	// 待機時の揺れ処理用のランダム系の初期化
	rat.InitSwayRandom();
	// 移動方向を算出
	rat.GetDirectionLR(rat.info_.isRightSway_);
	// 待機アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::MOVECLOSER));
}

void Rat::InitIdleApproach(Rat& rat)
{
	// ネズミの移動速度を設定
	rat.info_.moveSpeed_ = APPROACH_MOVE_SPEED;

	// ちょっと近づく時の距離を算出
	rat.SetApproachDistance();

	// 近づき中に設定
	rat.info_.isApproaching_ = true;

	// 待機アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::MOVE));
}

void Rat::UpdateIdleWait(Rat& rat)
{
	rat.info_.waitTime_++;

	if (rat.info_.waitTime_ >= WAIT_TIME)
	{
		// 乱数を取得
		int random = GetRand(RANDOM_RIMIT);

		// 0～1にする
		random %= 2;
		// 1～2にする
		random++;

		// 待機状態の動きを変更
		rat.ChangeIdleState(static_cast<RAT_IDLE_STATE>(random));
	}
}

void Rat::UpdateIdleSway(Rat& rat)
{
	rat.info_.swayTime_++;

	// 移動方向を算出
	rat.GetDirectionLR(rat.info_.isRightSway_);

	if (rat.transform_->pos_.y > 0.0f)
	{
		// 移動させる
		rat.Move();
	}

	if (rat.info_.swayTime_ > 30)
	{
		// ジャンプ力を設定
		rat.info_.velocityY_ = JUMP_POW;
		rat.info_.swayTime_ = 0;
		rat.info_.swayTotalNum_++;
		rat.info_.isRightSway_ = !rat.info_.isRightSway_;
	}

	// 指定の回数分飛んでいたら
	if (rat.info_.swayNum_ <= rat.info_.swayTotalNum_)
	{
		// 重力初期化
		rat.info_.velocityY_ = -0.1f;

		// 待機中へ
		rat.ChangeIdleState(RAT_IDLE_WAIT);
		return;
	}
}

void Rat::UpdateIdleApproach(Rat& rat)
{
	if (rat.info_.isApproaching_)
	{
		// ネズミからプレイヤーへの方向を算出
		rat.GetDirectionToPlayer();
	}
	else
	{
		// プレイヤーから離れる方向を算出
		rat.GetDirectionToPlayer(true);
	}

	// 移動処理
	rat.Move();

	// 指定の距離まで近づいたら
	if (rat.GetDistanceToPlayer() <= rat.info_.approachDistance_)
	{
		rat.info_.isApproaching_ = false;
	}

	// プレイヤーと距離が取れたら
	if (!rat.info_.isApproaching_ &&
		rat.GetDistanceToPlayer() >= MIN_DISTANCE)
	{
		// 待機中へ
		rat.ChangeIdleState(RAT_IDLE_WAIT);
		return;
	}
}

void Rat::ChangeIdleState(RAT_IDLE_STATE state)
{
	// 指定されたステートへ変更
	stateCtrl_.idleState_ = state;

	// nullチェック
	if (stateCtrl_.initIdleTable_[stateCtrl_.idleState_])
	{
		// 状態別初期化
		stateCtrl_.initIdleTable_[stateCtrl_.idleState_](*this);
	}
}

void Rat::InitAttackStart(Rat& rat)
{
	// 攻撃始めアニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::ATTACK_START), false);
}

void Rat::InitAttacking(Rat& rat)
{
	// ネズミからプレイヤーへの方向を算出
	rat.GetDirectionToPlayer();

	// モデルがプレイヤーに向くようにする
	rat.GetAngleToPlayer();

	// 指定された移動速度を設定
	rat.info_.moveSpeed_ = ATTACK_MOVE_SPEED;

	// 指定されたジャンプ力を設定
	rat.info_.velocityY_ = JUMP_POW;

	// 攻撃アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::ATTACK), false);

	// カプセルの種類を攻撃状態へ
	rat.capsuleCollder_->SetCollisionTag(CollisionTag::ENEMY_ATTACK);
}

void Rat::InitAttackAfter(Rat& rat)
{
	// モデルがプレイヤーに向くようにする
	rat.GetAngleToPlayer();

	// 攻撃後アニメーション再生
	rat.animation_->Play(static_cast<int>(RAT_ANIMATION::ATTACK_END), false);

	// カプセルの種類を敵に戻す
	rat.capsuleCollder_->SetCollisionTag(CollisionTag::ENEMY);
}

void Rat::InitAttackEnd(Rat& rat)
{
}

void Rat::UpdateAttackStart(Rat& rat)
{
	// モデルがプレイヤーに向くようにする
	rat.GetAngleToPlayer();

	if (rat.animation_->IsEnd())
	{
		// 攻撃中へ
		rat.ChangeAttackState(RAT_ATTACKING);
	}
}

void Rat::UpdateAttacking(Rat& rat)
{
	// 移動処理
	rat.Move();

	// アニメーションが終わっているかつ、床についたら
	if (rat.animation_->IsEnd()
		&& rat.transform_->pos_.y <= 0.0f)
	{
		// 攻撃後の隙状態へ
		rat.ChangeAttackState(RAT_ATTACK_AFTER);
	}
}

void Rat::UpdateAttackAfter(Rat& rat)
{
	if (rat.animation_->IsEnd())
	{
		// 攻撃終了へ
		rat.ChangeAttackState(RAT_ATTACK_END);
	}
}

void Rat::UpdateAttackEnd(Rat& rat)
{
	// 後退中へ
	rat.ChangeState(RAT_STATE_RETREAT);
}

void Rat::ChangeAttackState(RAT_ATTACK_STATE state)
{
	// 指定されたステートへ変更
	stateCtrl_.attackState_ = state;

	// nullチェック
	if (stateCtrl_.initAttackTable_[stateCtrl_.attackState_])
	{
		// 状態別初期化
		stateCtrl_.initAttackTable_[stateCtrl_.attackState_](*this);
	}
}

void Rat::InitHitStart(Rat& rat)
{
}

void Rat::InitHitStun(Rat& rat)
{
}

void Rat::InitHitEnd(Rat& rat)
{
}

void Rat::UpdateHitStart(Rat& rat)
{
	rat.ChangeHitState(RAT_HIT_STUN);
}

void Rat::UpdateHitStun(Rat& rat)
{
	// 移動速度が0より大きく移動している場合
	if (rat.info_.moveSpeed_ > 0.0f)
	{
		// だんだん移動量を少なくする
		rat.info_.moveSpeed_ =
			Math::SubtractClampZero(rat.info_.moveSpeed_, HIT_REACT_FRICTION);

		// 指定された方向と移動速度を使用し座標に反映
		rat.Move();
	}
	else
	{
		// 地面に足が付いていなかったら処理を行わない
		if (rat.transform_->pos_.y > 0.0f)return;

		// 吹き飛びリアクション終了へ
		rat.ChangeHitState(RAT_HIT_END);
	}
}

void Rat::UpdateHitEnd(Rat& rat)
{
	// 待機状態へ
	rat.ChangeState(RAT_STATE_IDLE);
}

void Rat::ChangeHitState(RAT_HIT_STATE state)
{
	// 指定されたステートへ変更
	stateCtrl_.hitState_ = state;

	// nullチェック
	if (stateCtrl_.initHitTable_[stateCtrl_.hitState_])
	{
		// 状態別初期化
		stateCtrl_.initHitTable_[stateCtrl_.hitState_](*this);
	}
}

void Rat::AddComponets(void)
{
	// 座標の設定
	transform_ = owner_->AddComponent<Transform>();
	transform_->angle_ = {};
	transform_->scale_ = { 2.0f,2.0f,2.0f };

	// 当たり判定の設定(カプセル)
	capsuleCollder_ = owner_->AddComponent<CapsuleCollider>();
	capsuleCollder_->Init();

	// カプセルの設定
	capsuleCollder_->AddCapsule(
		VGet(0.0f, 90.0f, 0.0f),
		VGet(0.0f, 30.0f, 0.0f),
		40.0f);

	// タグの設定
	capsuleCollder_->SetCollisionTag(CollisionTag::NONE);
	capsuleCollder_->SetInverseMass(1.0f);

	// 3Dモデル設定
	render3D_ = owner_->AddComponent<Render3D>();
	render3D_->Init();
	render3D_->SetModel("Data/Model/Enemy/Mouse/Mouse.mv1");
	render3D_->SetIsDraw(false);
	// 3Dモデルシャドウ設定
	render3DShadow_ = owner_->AddComponent<RenderShadow>();
	render3DShadow_->Init();
	render3DShadow_->SetModel("Data/Model/Object/Shadow/Shadow.mv1", { 0.25f,1.0f,0.25f });
	render3DShadow_->SetIsDraw(false);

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

void Rat::ApplyGravity(void)
{
	// ステージコライダが無ければ処理を行わない
	//if (!stageColl_) return;
	// Y座標へ反映
	transform_->pos_.y += info_.velocityY_;
	// 接地判定

	// 空中
	//if (!stageColl_->IsGround())
	if (transform_->pos_.y > 0.0f)
	{
		// 重力加算
		info_.velocityY_ += GRAVITY;

		// 最大落下速度
		if (info_.velocityY_ < MAX_FALL)
			info_.velocityY_ = MAX_FALL;
	}
	else
	{
		transform_->pos_.y = 0.0f;

		// 地面上なら少し下方向に押す
		// 0だと浮く場合があるため
		info_.velocityY_ = -0.1f;
	}
}

void Rat::UpdateInvincible(void)
{
	// 無敵時間を減らす
	if (info_.invincibleTime_ > 0)
	{
		--info_.invincibleTime_;
		if (info_.invincibleTime_ % INVINCIBLE_TIME > (INVINCIBLE_TIME / 2 - 1))
		{
			MV1SetMaterialDifColor(render3D_->GetHandle(), 0, COLOR_DIF_BLINK);

		}
		else
		{
			MV1SetMaterialDifColor(render3D_->GetHandle(), 0, COLOR_DIF_DEFAULT);
		}
	}
}

void Rat::UpdateEffectPosition(void)
{
	if (info_.effectId_ == -1)return;

	// エフェクトが再生中であれば
	if (IsEffekseer3DEffectPlaying(info_.effectId_) == 0)
	{
		// エフェクトの位置を更新
		SetPosPlayingEffekseer3DEffect(
			info_.effectId_,
			transform_->pos_.x,
			transform_->pos_.y + EFFECT_POS_OFFSET_Y,
			transform_->pos_.z);
	}
	else
	{
		info_.effectId_ = -1;
	}
}

void Rat::Move(void)
{
	// 移動速度が0以下であれば処理を行わない
	if (info_.moveSpeed_ <= 0.0f)return;

	// 方向×スピードで移動量を作って、座標に足して移動
	transform_->pos_ =
		VAdd(transform_->pos_,
			VScale(info_.moveDir_, info_.moveSpeed_));
}

void Rat::UpdateMovementState(void)
{
	// 横揺れ時は距離によって動くのをやめる
	if (stateCtrl_.state_ == RAT_STATE_IDLE && stateCtrl_.idleState_ == RAT_IDLE_SWAY)return;

	// プレイヤーとの距離を調べる
	float distance = GetDistanceToPlayer();

	// プレイヤーが遠かったら
	if (distance > MAX_DISTANCE)
	{
		// 近づき処理へ
		ChangeState(RAT_STATE_MOVE);
		return;
	}

	// 待機中のちょっと近づく処理の場合処理を行わない
	if (stateCtrl_.state_ == RAT_STATE_IDLE && stateCtrl_.idleState_ == RAT_IDLE_APPROACH)return;

	// プレイヤーが近かったら
	if (distance < MIN_DISTANCE)
	{
		// 後退中へ
		ChangeState(RAT_STATE_RETREAT);
		return;
	}
}

void Rat::GetDirectionToPlayer(bool isRetreat)
{
	// 相手へのベクトルを計算
	VECTOR vec = VSub(playerTransform_->pos_, transform_->pos_);

	// ベクトルの正規化で単位ベクトル(方向)を取得する
	float length = sqrtf(vec.x * vec.x + vec.z * vec.z);

	if (length < 0.01f)
	{
		// プレイヤーと位置がほぼ同じだった場合、
		// 無理やり移動するように向きの情報を入れる
		info_.moveDir_.x = 1.0f;
		info_.moveDir_.z = 0.0f;
		return;
	}

	// XZ面の方向を算出
	info_.moveDir_.x = vec.x / length;
	info_.moveDir_.z = vec.z / length;

	// 後退方向の指示があれば
	if (isRetreat)
	{
		// 反転させる
		info_.moveDir_.x *= -1.0f;
		info_.moveDir_.z *= -1.0f;
	}
}

void Rat::GetDirectionLR(bool isRight)
{
	VECTOR dir = Math::VECTOR_ZERO;

	if (isRight)
	{
		// 右成分
		dir = VAdd(dir, { 1.0f, 0.0f, 0.0f });
	}
	else
	{
		// 左成分
		dir = VAdd(dir, { -1.0f, 0.0f, 0.0f });
	}

	// 中間の距離より距離がひらいていたら
	if (GetDistanceToPlayer() >= MID_DISTANCE)
	{
		// 少し前に詰める
		dir = VAdd(dir, { 0.0f, 0.0f, FORWARD_OFFSET });
	}

	if (!Math::EqualsVZero(dir))
	{
		// 正規化
		dir = VNorm(dir);

		MATRIX mat = MGetIdent();

		// カメラのY軸角度回転行列を出す
		mat = MMult(mat, MGetRotY(transform_->angle_.y));

		// 回転行列を使用して、ベクトルを回転させる
		info_.moveDir_ = VTransform(dir, mat);
	}
}

void Rat::GetAngleToPlayer(void)
{
	// 相手へのベクトルを計算
	VECTOR vec = VSub(playerTransform_->pos_, transform_->pos_);

	// あまりにも近ければ処理をおこなわない
	if (vec.x * vec.x + vec.z * vec.z < 0.0001f) return;

	// 目標の角度を算出
	float targetAngle = atan2f(vec.x, vec.z);

	// 今回のモデルのY軸向きが逆なので向きを反転させる
	targetAngle += DX_PI_F;

	// 角度補間をかける
	Math::SmoothAngle(
		transform_->angle_.y,
		targetAngle,
		info_.velocityRot_,
		ANGLE_COEFFICIENT);

	transform_->angle_.x = transform_->angle_.z = 0.0f;
}

float Rat::GetDistanceToPlayer(void)
{
	// プレイヤーとの距離を算出
	VECTOR vec = VSub(playerTransform_->pos_, transform_->pos_);
	return VSize(vec);
}

void Rat::InitSwayRandom(void)
{
	info_.moveSpeed_ = static_cast<float>(GetRand(static_cast<int>(MOVE_SPEED)));
	// 移動速度は最低値をつけておく
	if (info_.moveSpeed_ < MIN_MOVE_SPEED)
	{
		info_.moveSpeed_ = MIN_MOVE_SPEED;
	}

	int random = GetRand(RANDOM_RIMIT);

	// 揺れ回数
	info_.swayNum_ = 3;

	// 揺れ方向
	info_.isRightSway_ = random % 2;
}

void Rat::SetApproachDistance(void)
{
	// プレイヤーと距離を算出
	float distance = GetDistanceToPlayer();

	// 近づく距離算出
	int random = GetRand(static_cast<int>(distance / 5));
	random += static_cast<int>(distance / 5);
	distance -= random;

	// 決定した距離を設定
	info_.approachDistance_ = distance;
}

void Rat::SetDamage(void)
{
	// HPにダメージを与える
	--info_.hp_;

	// HPが0以下になったら
	if (info_.hp_ <= 0)
	{
		// 0初期化しておく
		info_.hp_ = 0;

		// ネズミの声
		AudioManager::GetInstance()->PlaySE(SoundID::SE_RAT_DEAD);

		ChangeState(RAT_STATE_DEAD);
	}
	else
	{
		// 被ダメージ音
		AudioManager::GetInstance()->PlaySE(SoundID::SE_RAT_DAMAGE);

		// 無敵時間を設ける
		info_.invincibleTime_ = INVINCIBLE_TIME;
	}
}

void Rat::SetHitReact(VECTOR moveDir, float moveSpeed, float velocityY)
{
	// 死亡していたら吹き飛び処理を行わない
	if (stateCtrl_.state_ == RAT_STATE_DEAD)return;

	// 指定された移動向きを設定
	info_.moveDir_ = moveDir;

	// 指定された移動速度を設定
	info_.moveSpeed_ = moveSpeed;

	// 指定されたジャンプ力を設定
	info_.velocityY_ = velocityY;

	// ダメージを受けたステートへ
	ChangeState(RAT_STATE_HIT);
}

void Rat::OnCollision(Collider* other)
{
	// 衝突したオブジェクトをタグごとに判別
	switch (other->GetCollisionTag())
	{
	case CollisionTag::PLAYER:
		// プレイヤー本体と接触した
		if (stateCtrl_.attackState_ == RAT_ATTACKING)
		{
			// 攻撃後の隙状態へ
			ChangeAttackState(RAT_ATTACK_AFTER);
		}
		break;

	case CollisionTag::PLAYER_ATTACK:
		// プレイヤーの攻撃を受けた
		// 死亡処理に入っていたら処理を行わない
		if (stateCtrl_.state_ == RAT_STATE_DEAD ||
			stateCtrl_.state_ == RAT_STATE_END)return;

		// 無敵時間があればダメージを与えない
		if (info_.invincibleTime_ > 0)return;

		// ダメージ処理
		SetDamage();

		// 吹っ飛びリアクションをさせる
		SetHitReact(
			other->GetCollisionInfo().normal,
			HIT_REACT_MOVE_SPEED,
			HIT_REACT_VELOCITY_Y);

		info_.effectId_ = EffectResManager::GetInstance()->PlayEffect(
			0.75f,
			{},
			{
				transform_->pos_.x,
				transform_->pos_.y + EFFECT_POS_OFFSET_Y,
				transform_->pos_.z
			},
			EffectResManager::TYPE::ATTACK_HIT);

		break;
	case CollisionTag::PLAYER_STRONG_ATTACK:
		// プレイヤーの攻撃を受けた
		// 死亡処理に入っていたら処理を行わない
		if (stateCtrl_.state_ == RAT_STATE_DEAD ||
			stateCtrl_.state_ == RAT_STATE_END)return;

		// 無敵時間があればダメージを与えない
		if (info_.invincibleTime_ > 0)return;

		// ダメージ処理
		SetDamage();

		VECTOR vec = VSub(transform_->pos_, playerTransform_->pos_);

		// 吹っ飛びリアクションをさせる
		SetHitReact(
			VNorm(vec),
			HIT_REACT_MOVE_SPEED_LONG,
			HIT_REACT_VELOCITY_Y_LONG);

		info_.effectId_ = EffectResManager::GetInstance()->PlayEffect(
			0.5f,
			{},
			{
				transform_->pos_.x,
				transform_->pos_.y + EFFECT_POS_OFFSET_Y,
				transform_->pos_.z
			},
			EffectResManager::TYPE::ATTACK_HIT3);
		break;

	default:
		break;
	}
}

void Rat::ClampPosition(void)
{
	// 中心 -> 自分 のベクトル(高さは無視)
	VECTOR vec = VSub(transform_->pos_, tableTransform_->pos_);
	vec.y = 0.0f;

	float distance = VSize(vec);

	float radius = Table::TABLE_RADIUS - CLAMP_POS_RADIUS;

	// 範囲内なら何もしない
	if (distance <= radius) return;

	// 範囲外なら、境界上に引き戻す
	VECTOR dir = VNorm(vec);
	transform_->pos_.x = tableTransform_->pos_.x + dir.x * radius;
	transform_->pos_.z = tableTransform_->pos_.z + dir.z * radius;
}

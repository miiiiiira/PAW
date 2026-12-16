#pragma once

#include <DxLib.h>

#include "../Component/Component.h"
#include "../Component/Transform/Transform.h"
#include "PlayerInfo.h"

// 前方宣言
class Transform;
class Render3D;
class RenderShadow;
class Animation;
class CapsuleCollider;
class SphereCollider;
class Rat;

// プレイヤー制御コンポーネント
class Player : public Component
{
public:
	Player(void);				// コンストラクタ
	~Player(void);				// デストラクタ

	void Load(void) override;	// 読み込み
	void Init(void) override;	// 初期化
	void Update(void) override;	// 更新
	void Draw2D(void) override;	// 2D描画
	void Draw3D(void) override;	// 3D描画

public:
	// Transformを返す
	Transform* GetTransform(void) { return transform_; }

	// プレイヤー状態を取得
	PLAYER_STATE GetState(void) { return stateCtrl_.state_; }

	// 敵ネズミのポインタをもらう
	void SetRatPoint(Rat* rat) { rats_.emplace_back(rat); }
	// テーブルのポインタをもらう
	void SetTablePoint(const Transform* tableTransform) { tableTransform_ = tableTransform; }

	// プレイヤーを動けるようにする
	void StartPlayer(void);
	// プレイヤーのパラメータをリセットする
	void ResetPlayerEvent(bool beforeAttack = false);	
	void ResetPlayerFirstEvent(void);	

private:
	// 状態別更新処理
	void UpdateState(void);

	// 状態別初期化
	static void InitEventScratch(Player& player);		// イベントシーン毛づくろい
	static void InitEventIdleSit(Player& player);		// イベントシーン待機(座り状態)
	static void InitEventIdle(Player& player);			// イベントシーン待機
	static void InitEventBeforeAttack(Player& player);	// イベントシーン攻撃前
	static void InitEventAttack(Player& player);		// イベントシーン攻撃
	static void InitIdle(Player& player);				// 待機
	static void InitMove(Player& player);				// 移動
	static void InitAttack(Player& player);				// 攻撃
	static void InitAvoid(Player& player);				// 回避
	static void InitJump(Player& player);				// ジャンプ
	static void InitHit(Player& player);				// ダメージを受けた
	static void InitDead(Player& player);				// 死亡
	static void InitEnd(Player& player);				// 終了
	// 状態別更新
	static void UpdateEventIdleScratch(Player& player);		// イベントシーン毛づくろい
	static void UpdateEventIdleSit(Player& player);			// イベントシーン待機(座り状態)
	static void UpdateEventIdle(Player& player);			// イベントシーン待機
	static void UpdateEventBeforeAttack(Player& player);	// イベントシーン攻撃前
	static void UpdateEventAttack(Player& player);			// イベントシーン攻撃
	static void UpdateIdle(Player& player);					// 待機
	static void UpdateMove(Player& player);					// 移動
	static void UpdateAttack(Player& player);				// 攻撃
	static void UpdateAvoid(Player& player);				// 回避
	static void UpdateJump(Player& player);					// ジャンプ
	static void UpdateHit(Player& player);					// ダメージを受けた
	static void UpdateDead(Player& player);					// 死亡
	static void UpdateEnd(Player& player);					// 終了
	// 状態を変更させる
	void ChangeState(PLAYER_STATE state);

	// 状態別初期化
	static void InitAttack1(Player& player);	// 攻撃1
	static void InitAttack2(Player& player);	// 攻撃2
	static void InitAttack3(Player& player);	// 攻撃3
	static void InitAttackEnd(Player& player);	// 攻撃修了
	// 状態別更新
	static void UpdateAttack1(Player& player);	// 攻撃1
	static void UpdateAttack2(Player& player);	// 攻撃2
	static void UpdateAttack3(Player& player);	// 攻撃3
	static void UpdateAttackEnd(Player& player);// 攻撃終了
	// 攻撃状態を変更させる
	void ChangeAttackState(PLAYER_ATTACK_STATE state);

	// 状態別初期化
	static void InitJumpStart(Player& player);		// ジャンプ開始
	static void InitJumping(Player& player);		// ジャンプ中
	static void InitJumpEnd(Player& player);		// ジャンプ終了
	// 状態別更新
	static void UpdateJumpStart(Player& player);	// ジャンプ開始
	static void UpdateJumping(Player& player);		// ジャンプ中
	static void UpdateJumpEnd(Player& player);		// ジャンプ終了
	// ジャンプ状態を変更させる
	void ChangeJumpState(PLAYER_JUMP_STATE state);

	// 状態別初期化
	static void InitHitStart(Player& player);	// ダメージ開始
	static void InitHitStun(Player& player);	// ダメージ中
	static void InitHitEnd(Player& player);		// 復帰
	// 状態別更新
	static void UpdateHitStart(Player& player);	// ダメージ開始
	static void UpdateHitStun(Player& player);	// ダメージ中
	static void UpdateHitEnd(Player& player);	// 復帰
	// 被ダメージ状態を変更させる
	void ChangeHitState(PLAYER_HIT_STATE state);

private:
	// コンポーネント追加
	void AddComponets(void);

	// 重力
	void ApplyGravity(void);

	// 無敵時間を更新
	void UpdateInvincible(void);

	// 回避クールタイムを更新
	void UpdateAvoidCoolTime(void);

	// 瞬き処理
	void UpdateBlink(void);

	// 移動系
	bool InputMove(void);			// 移動しているか	true / 移動している, false / 移動していない
	void Move(void);				// 移動処理
	void IsReachedDeadPos(void);	// 死亡座標へ到達しているか

	// ジャンプ系
	void UpdateJumpBuffer(void);	// ジャンプボタンの入力を受け付ける
	bool IsJumpRequested(void);		// ジャンプが可能な状態か

	// 角度処理
	void RotAngle(void);

	// ダメージ系
	void SetDamage(int damage);			// ダメージを与える
	void SetHitReact(VECTOR moveDir);	// 吹っ飛びリアクションをさせる

	// 攻撃系
	void AcceptNextAttackInput(void);					// 次の攻撃入力を受け付ける
	void StartAttack(PLAYER_ANIMATION anim);			// 攻撃開始処理(アニメーション再生とフラグ初期化)
	void UpdateAttackState(float StartAttackFramee);	// アニメーション進行度に応じて攻撃判定のON/OFF	(攻撃の判定をスタートさせるフレーム)
	bool OnAttackHit(void);								// 攻撃が当たった場合の後処理
	void EndAttaking(void);								// 攻撃状態を終了させる
	
	// 攻撃補正系
	bool IsInAssistRange(const Transform* ratTransform);		// プレイヤー周辺の円内にいるか
	bool IsWithinAssistAngle(const Transform* ratTransform);	// 角度判定内か
	void SelectNearestTarget(void);								// 距離が近い対象を選ぶ
	void FaceTarget(void);										// 選んだ敵の方へ向く
	void ApplyAttackAssist(void);								// 攻撃補正処理

	// 衝突判定系
	void OnCollision(Collider* other) override;	// 衝突判定の検知
	void AttackOnCollision(void);				// 攻撃判定の検知

	// 座標を範囲内に収める
	void ClampPosition(void);

	// ガイドボタン更新処理
	void UpdateGuideButton(void);
	void UpdateGuideButtonMouse(void);	// マウス時更新
	void UpdateGuideButtonPad(void);	// ゲームパッド時更新

	// 描画系
	void DrawHP(void);					// HP描画
	void DrawButtonGuide(void);			// ボタンガイド描画
	void DrawButtonGuideMouse(void);	// ボタンガイド描画マウス
	void DrawButtonGuidePad(void);		// ボタンガイド描画ゲームパッド

#ifdef _DEBUG
	// デバッグ用描画
	void DebugDraw2D(void);
	void DebugDraw3D(void);
#endif // _DEBUG

private:
	// コンポーネント
	Transform* transform_ = nullptr;
	Render3D* render3D_ = nullptr;
	RenderShadow* render3DShadow_ = nullptr;
	Animation* animation_ = nullptr;
	CapsuleCollider* capsuleCollder_ = nullptr;
	SphereCollider* sphereCollder_ = nullptr;

	// ネズミのTransformポインタ
	std::vector<Rat*>rats_;
	// テーブルのTransformポインタ
	const Transform* tableTransform_ = nullptr;

private:
	// プレイヤー情報
	PlayerInfo info_;

	// 画像ハンドル
	PlayerUiInfo uiInfo_;

	// プレイヤーの状態情報
	PlayerStateCtrl stateCtrl_;
};

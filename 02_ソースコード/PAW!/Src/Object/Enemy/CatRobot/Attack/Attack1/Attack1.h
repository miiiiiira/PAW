#pragma once

#include <DxLib.h>

#include "../../../../Component/Component.h"
#include "../../../../Component/Transform/Transform.h"
#include "Attack1Info.h"

// 前方宣言
class Transform;
class SphereCollider;
class Render3D;

class Attack1 : public Component
{
public:
	// 攻撃1の半径
	static constexpr float ATTACK1_RADIUS = 80.0f;

public:
	Attack1(void);				// コンストラクタ
	virtual ~Attack1(void);				// コンストラクタ

	void Init(void) override;	// 初期化
	void Update(void) override;	// 更新
	void Draw3D(void) override;	// 3D描画

public:
	// Transformを返す
	Transform* GetTransform(void) { return transform_; }

	// 状態を返す
	ATTACK1_STATE GetState(void) { return stateCtrl_.state_; }

	// 野菜の種類タグを返す
	ATTACK1_TAG GetTag(void) { return info_.tag_; }

	// 攻撃を開始
	void StartAttack(VECTOR pos, int idleCount, float speed);

protected:
	// 状態別更新処理
	void UpdateState(void);

	// 行動状態
	// 状態別初期化
	static void InitIdle(Attack1& attack1);		// 待機
	static void InitMove(Attack1& attack1);		// 移動
	static void InitEnd(Attack1& attack1);		// 終了
	// 状態別更新
	static void UpdateIdle(Attack1& attack1);	// 待機
	static void UpdateMove(Attack1& attack1);	// 移動
	static void UpdateEnd(Attack1& attack1);	// 終了
	// 状態を変更させる
	void ChangeState(ATTACK1_STATE state);

protected:
	// コンポーネント追加
	void AddComponets(void);

	// 移動処理
	void Move(void);

	// 衝突判定の検知
	void OnCollision(Collider* other) override;

protected:
	// コンポーネント
	Transform* transform_ = nullptr;
	Render3D* render3D_ = nullptr;
	SphereCollider* sphereCollder_ = nullptr;

protected:
	// 攻撃情報
	Attack1Info info_;

	// 状態情報
	Attack1StateCtrl stateCtrl_;
};


#pragma once

#include "../../Component/Component.h"
#include "../../Component/Transform/Transform.h"
#include "../PlayerInfo.h"

// 前方宣言
class Transform;
class Render3D;
class RenderShadow;
class Animation;

class ClearPlayer : public Component
{
public:
	ClearPlayer(void);			// コンストラクタ
	~ClearPlayer(void);			// デストラクタ

	void Init(void) override;	// 初期化

public:
	// Transformを返す
	Transform* GetTransform(void) { return transform_; }

	// 敵のパラメータを設定する
	void SetParam(VECTOR pos, VECTOR angle, VECTOR scale, PLAYER_ANIMATION anim = PLAYER_ANIMATION::MAX);

private:
	// コンポーネント追加
	void AddComponets(void);

private:
	// コンポーネント
	Transform* transform_ = nullptr;
	Render3D* render3D_ = nullptr;
	RenderShadow* render3DShadow_ = nullptr;
	Animation* animation_ = nullptr;
};


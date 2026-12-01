#pragma once

#include "../../Component/Component.h"
#include "../../Component/Transform/Transform.h"
#include "../Rat/RatInfo.h"

// 前方宣言
class Transform;
class Render3D;
class RenderShadow;
class Animation;

class ClearRat : public Component
{
public:
	ClearRat(void);				// コンストラクタ
	~ClearRat(void);			// デストラクタ

	void Load(void) override;	// 読み込み
	void Init(void) override;	// 初期化
	void Update(void) override;	// 更新
	void Draw3D(void) override;	// 3D描画

public:
	// Transformを返す
	Transform* GetTransform(void) { return transform_; }

	// 敵のパラメータを設定する
	void SetParam(VECTOR pos, VECTOR angle, VECTOR scale, RAT_ANIMATION anim = RAT_ANIMATION::MAX);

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
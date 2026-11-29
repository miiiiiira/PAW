#pragma once

#include <string>

#include "Render.h"
#include "../Transform/Transform.h"

class RenderShadow : public Render
{
public:
	// デストラクタで解放処理
	~RenderShadow(void) override { Release(); }

	void Init(void) override;		// 初期化
	void Update(void)override;		// 更新
	void Draw3D(void) override;		// 描画
	void Release(void) override;	// 解放

public:
	// 外部からモデルを設定
	void SetModel(std::string path, VECTOR scale);

	// Transformを設定
	void SetTransform(Transform* transform) { transform_ = transform; }

	// 描画フラグを設定
	void SetIsDraw(bool flg) { isDraw_ = flg; }

	// ハンドルを返す
	int GetModel(void) const { return handle_; }

private:
	// Transform
	Transform* transform_ = nullptr;

private:
	// 描画フラグ
	bool isDraw_ = true;
};
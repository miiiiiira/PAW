#include <DxLib.h>

#include "../../Object.h"

#include "RenderShadow.h"

void RenderShadow::Init(void)
{
	// オーナーから位置情報を取得
	transform_ = owner_->GetComponent<Transform>();
	isDraw_ = true;
}

void RenderShadow::Update(void)
{
	// 位置情報がないなら処理しない
	if (!transform_) return;

	// ロードされていたら
	if (handle_ != -1)
	{
		// モデルの座標を更新
		MV1SetPosition(handle_, { transform_->pos_.x,0.5f,transform_->pos_.z });
	}

	if (handles_.size() > 0)
	{
		for (const auto& handle : handles_)
		{
			// モデルの座標を更新
			MV1SetPosition(handle, { transform_->pos_.x,0.5f,transform_->pos_.z });
		}
	}
}

void RenderShadow::Draw3D(void)
{
	// 描画フラグがfalseだったら処理しない
	if (!isDraw_)return;

	// ロードされていたら
	if (handle_ != -1)
	{
		// モデルを描画
		MV1DrawModel(handle_);
	}

	// ロードされていたら
	if (handles_.size() > 0)
	{
		for (const auto& handle : handles_)
		{
			// モデルを描画
			MV1DrawModel(handle);
		}
	}
}

void RenderShadow::Release(void)
{
	// ロードされているなら
	if (handle_ != -1)
	{
		// モデルハンドルを削除
		MV1DeleteModel(handle_);
		handle_ = -1;
	}

	// ロードされているなら
	if (handles_.size() > 0)
	{
		for (auto handle : handles_)
		{
			// モデルハンドルを削除
			MV1DeleteModel(handle);
		}

		handles_.clear();
	}
}

void RenderShadow::SetModel(std::string path, VECTOR scale)
{
	// 既に読み込み済みだったら削除して読み込み
	if (handle_ != -1)
	{
		// モデルハンドルを削除
		MV1DeleteModel(handle_);
		handle_ = -1;
	}

	handle_ = MV1LoadModel(path.c_str());

	// 大きさを設定
	MV1SetScale(handle_, scale);
}

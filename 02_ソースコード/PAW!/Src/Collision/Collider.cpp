#include "Collider.h"
#include "CollisionManager.h"

#include "../Object/Object.h"

// 初期化
void Collider::Init()
{
	// Transform取得
	transform_ = owner_->GetComponent<Transform>();

	// 初期位置を記録
	if (transform_)
		moveStartPos_ = transform_->pos_;
}

void Collider::Update()
{
	// 初期位置
	BeginMove();

	// コライダーの登録
	CollisionManager::GetInstance()->Register(this);
}

void Collider::BeginMove()
{
	if (transform_)
	{
		moveStartPos_ = transform_->pos_;
	}
}

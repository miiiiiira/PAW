#include "CollisionManager.h"
#include "../Object/Object.h"
#include "../Math/Math.h"

#include <algorithm>

CollisionManager* CollisionManager::instance_ = nullptr;

CollisionManager::CollisionManager() {}
CollisionManager::~CollisionManager() {}

void CollisionManager::Register(Collider* col)
{
	// nullptrは登録しない
	if (!col) return;

	// 同じコライダーが既に登録されている場合は追加しない
	if (std::find(colliders_.begin(), colliders_.end(), col) != colliders_.end())
	{
		return;
	}

	// 登録リストに追加する
	colliders_.push_back(col);
}

void CollisionManager::CheckAll()
{
	// 登録されたコライダーを順番に取り出す
	for (size_t i = 0; i < colliders_.size(); ++i)
	{
		Collider* a = colliders_[i];

		// コライダーまたは所有オブジェクトが無効な場合はスキップする
		if (!a || !a->GetOwner())
			continue;

		// Aより後ろにあるコライダーとの組み合わせを調べる
		for (size_t j = i + 1; j < colliders_.size(); ++j)
		{
			Collider* b = colliders_[j];

			// コライダーまたは所有オブジェクトが無効な場合はスキップする
			if (!b || !b->GetOwner())
				continue;

			// 同じオブジェクトに属するコライダー同士は判定しない
			if (a->GetOwner() == b->GetOwner())
				continue;

			// タグの組み合わせから、衝突判定が必要か確認する
			if (!ShouldCheckCollision(a->GetCollisionTag(), b->GetCollisionTag()))
				continue;

			// 衝突情報
			CollisionInfo info{};

			// 移動経路上の衝突判定
			bool hit = SweepCollision(a, b, info);

			// SweepCollisionで衝突したか
			bool swept = hit;

			// 通常の衝突判定
			if (!hit)
			{
				hit = a->CheckCollision(b);

				if (hit)
				{
					info = a->GetCollisionInfo();
				}
			}

			// 衝突していなければ次の組み合わせへ
			if (!hit)
				continue;

			// 移動経路上の衝突でなければ、通常の位置補正を行う
			if (!swept)
			{
				ResolveCollision(a, b, info);
			}

			// 衝突したことを双方のオブジェクトに通知する
			a->GetOwner()->SendCollision(b);
			b->GetOwner()->SendCollision(a);
		}
	}
}

void CollisionManager::Clear()
{
	// 登録リストを空にする
	colliders_.clear();
}

bool CollisionManager::ShouldCheckCollision(CollisionTag a, CollisionTag b) const
{
	// NONEが設定されているコライダーは判定対象外とする
	if (a == CollisionTag::NONE || b == CollisionTag::NONE)
	{
		return false;
	}

	// プレイヤー本体とプレイヤーの攻撃判定は判定対象外とする
	if ((a == CollisionTag::PLAYER && b == CollisionTag::PLAYER_ATTACK) ||
		(a == CollisionTag::PLAYER_ATTACK && b == CollisionTag::PLAYER))
	{
		return false;
	}

	// 敵本体と敵の攻撃判定は判定対象外とする
	if ((a == CollisionTag::ENEMY && b == CollisionTag::ENEMY_ATTACK) ||
		(a == CollisionTag::ENEMY_ATTACK && b == CollisionTag::ENEMY))
	{
		return false;
	}

	// 同じ種類の攻撃判定同氏は判定対象外とする
	if ((a == CollisionTag::PLAYER_ATTACK && b == CollisionTag::PLAYER_ATTACK) ||
		(a == CollisionTag::ENEMY_ATTACK && b == CollisionTag::ENEMY_ATTACK))
	{
		return false;
	}

	// 上記以外の組み合わせは衝突判定を行う
	return true;
}

void CollisionManager::ResolveCollision(Collider* a, Collider* b, const CollisionInfo& info)
{
	// 情報がなければ何もしない
	if (!a || !b || !info.hit)
		return;

	// 逆質量を取得する
	// 逆質量が0のオブジェクトは、衝突による位置補正を行わない
	float invA = a->GetInverseMass();
	float invB = b->GetInverseMass();
	float total = invA + invB;

	// 両方とも動かせない場合は補正する必要がない
	if (total <= 0.0f)
		return;

	// オブジェクトのTransformを取得する
	auto transformA = a->GetOwner()->GetComponent<Transform>();
	auto transformB = b->GetOwner()->GetComponent<Transform>();

	// Transformを取得できない場合は処理しない
	if (!transformA || !transformB)
		return;

	// わずかな重なりは許容し、位置補正による振動を抑える
	const float slop = 0.01f;

	// 重なりを解消する際に適用する補正割合
	const float percent = 0.8f;

	// 逆質量に応じて、それぞれのオブジェクトに適用する補正量を計算する
	float correction = max(info.penetration - slop, 0.0f) * percent / total;

	// 衝突法線に補正量を掛け、位置補正用のベクトルを求める
	VECTOR offset = VScale(info.normal, correction);

	// Aを衝突法線と反対方向へ移動させる
	transformA->pos_ = VSub(transformA->pos_, VScale(offset, invA));

	// Bを衝突法線と反対方向へ移動させる
	transformB->pos_ = VAdd(transformB->pos_, VScale(offset, invB));
}

bool CollisionManager::SweepCollision(Collider* a, Collider* b, CollisionInfo& info)
{
	if (!a || !b || !a->GetOwner() || !b->GetOwner())
		return false;

	auto transformA =
		a->GetOwner()->GetComponent<Transform>();

	if (!transformA)
		return false;

	// 移動開始位置と終了位置
	VECTOR startPos = a->GetMoveStartPosition();
	VECTOR endPos = transformA->pos_;

	// 移動量
	VECTOR move = VSub(endPos, startPos);

	if (Math::LengthSq(move) <= 0.000001f)
		return false;

	// 移動経路の走査回数
	const int sampleCount = 64;

	// 最初に衝突する区間を探す
	float low = 0.0f;
	float high = 1.0f;

	bool found = false;
	CollisionInfo hitInfo{};

	for (int i = 1; i <= sampleCount; ++i)
	{
		float t = static_cast<float>(i) / sampleCount;

		VECTOR testPos = VAdd(startPos, VScale(move, t));

		// 仮想的に移動
		transformA->pos_ = testPos;

		// 衝突判定
		if (a->CheckCollision(b))
		{
			high = t;
			low = static_cast<float>(i - 1) / sampleCount;

			hitInfo = a->GetCollisionInfo();

			found = true;
			break;
		}
	}

	// 衝突しなければ元の移動終了位置に戻す
	if (!found)
	{
		transformA->pos_ = endPos;
		return false;
	}

	// 最初に衝突した区間を二分探索する
	const int iteration = 10;

	for (int i = 0; i < iteration; ++i)
	{
		float t = (low + high) * 0.5f;

		VECTOR testPos = VAdd(startPos, VScale(move, t));

		transformA->pos_ = testPos;

		if (a->CheckCollision(b))
		{
			high = t;

			// 衝突情報を更新
			hitInfo = a->GetCollisionInfo();
		}
		else
		{
			low = t;
		}
	}

	// 衝突手前で停止するための距離
	const float stopMargin = 0.1f;

	// 移動距離
	float moveLength = sqrtf(Math::LengthSq(move));

	// 停止位置の割合
	float stopT = low;

	if (moveLength > 0.0001f)
	{
		stopT -= stopMargin / moveLength;
		stopT = fmaxf(stopT, 0.0f);
	}

	// 衝突手前の位置に移動
	transformA->pos_ = VAdd(startPos, VScale(move, stopT));

	// 衝突情報を返す
	info = hitInfo;

	return true;
}

#ifdef _DEBUG
void CollisionManager::DrawDebug() const
{
	if (!debugDrawEnabled_)
		return;

	for (auto* col : colliders_)
	{
		// 無効なコライダーはスキップする
		if (!col || !col->GetOwner())
			continue;

		// 各コライダーの形状に応じたデバッグ描画を行う
		col->DebugDraw();
	}
}

void CollisionManager::SetDebugDrawEnabled(bool enabled)
{
	debugDrawEnabled_ = enabled;
}
#endif // _DEBUG

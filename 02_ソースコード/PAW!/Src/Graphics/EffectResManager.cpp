#include "../Application.h"

#include "EffectResManager.h"

// 中身をnullptrで初期化
EffectResManager* EffectResManager::instance_ = nullptr;

void EffectResManager::Destroy(void)
{
	for (const auto& pair : resourceIds_)
	{
		// エフェクト停止
		StopEffekseer3DEffect(pair.second);

		// エフェクトのメモリ解放
		DeleteEffekseerEffect(pair.second);
	}

	resourceIds_.clear();

	// インスタンスのメモリ解放
	delete instance_;
	instance_ = nullptr;
}

int EffectResManager::GetResourceId(TYPE type)
{
	// 指定されたタイプがなかったら-1を返す
	if (resourceIds_.count(type) == 0)
	{
		return -1;
	}

	// 指定したタイプに対応するIdを返す
	return resourceIds_[type];
}

int EffectResManager::PlayEffect(float scale, VECTOR dir, VECTOR pos, EffectResManager::TYPE effectType)
{
	// エフェクトの再生
	int resId = EffectResManager::GetInstance()->GetResourceId(effectType);
	int effectPlayId = PlayEffekseer3DEffect(resId);

	// エフェクトの大きさ
	SetScalePlayingEffekseer3DEffect(
		effectPlayId,
		scale,
		scale,
		scale);

	// エフェクトの回転
	// 方向から角度を出す
	VECTOR angle;
	angle.y = atan2(dir.x, dir.z);

	// XZのベクトルの長さを計算する
	float XZLength = sqrtf(dir.x * dir.x + dir.z * dir.z);

	// X軸の角度を計算する
	angle.x = atan2(dir.y, XZLength);

	// 回転はXY軸のみとする
	angle.z = 0.0f;

	SetRotationPlayingEffekseer3DEffect(
		effectPlayId,
		-angle.x,
		angle.y,
		angle.z);

	// エフェクトの位置
	SetPosPlayingEffekseer3DEffect(
		effectPlayId, 
		pos.x,
		pos.y,
		pos.z);

	return effectPlayId;
}

EffectResManager::EffectResManager(void)
{
}

EffectResManager::~EffectResManager(void)
{
}

void EffectResManager::Load(void)
{
	// プレイヤー攻撃ヒット時
	resourceIds_.emplace(TYPE::ATTACK_HIT, LoadEffekseerEffect("Data/Effect/AttackHit.efkefc", 100.0f));
	resourceIds_.emplace(TYPE::ATTACK_HIT3, LoadEffekseerEffect("Data/Effect/AttackHit3.efkefc", 100.0f));

	// 食材
	resourceIds_.emplace(TYPE::BREAK_APPLE, LoadEffekseerEffect("Data/Effect/BreakApple.efkproj", 100.0f));
	resourceIds_.emplace(TYPE::BREAK_PEAR, LoadEffekseerEffect("Data/Effect/BreakPear.efkproj", 100.0f));
	resourceIds_.emplace(TYPE::BREAK_ONION, LoadEffekseerEffect("Data/Effect/BreakOnion.efkproj", 100.0f));
	resourceIds_.emplace(TYPE::BREAK_TOMATO, LoadEffekseerEffect("Data/Effect/BreakTomato.efkproj", 100.0f));
	resourceIds_.emplace(TYPE::BREAK_PEPPER, LoadEffekseerEffect("Data/Effect/BreakPepper.efkproj", 100.0f));

	// 猫ロボット
	resourceIds_.emplace(TYPE::BREAK_SMOKE, LoadEffekseerEffect("Data/Effect/BreakSmoke.efkefc", 100.0f));
	resourceIds_.emplace(TYPE::DOWN_DUST_CLOUD, LoadEffekseerEffect("Data/Effect/DownDustCloud.efkefc", 100.0f));

	// プレイヤージャンプ
	resourceIds_.emplace(TYPE::JUMP, LoadEffekseerEffect("Data/Effect/Jump.efkproj", 100.0f));

	// イベント
	resourceIds_.emplace(TYPE::DUST_CLOUD, LoadEffekseerEffect("Data/Effect/DustCloud.efkefc", 100.0f));
}

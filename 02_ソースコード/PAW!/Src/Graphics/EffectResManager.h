#pragma once
#include <map>
#include <DxLib.h>
#include <EffekseerForDXLib.h>

class EffectResManager
{
public:

	// シングルトン（生成・取得・削除）
	static void CreateInstance(void) { if (instance_ == nullptr) { instance_ = new EffectResManager(); } }
	static EffectResManager* GetInstance(void) { return instance_; }
	static void DeleteInstance(void) { if (instance_ != nullptr) { delete instance_; instance_ = nullptr; } }

private:

	// 静的インスタンス
	static EffectResManager* instance_;

	EffectResManager(void);		// コンストラクタ
	~EffectResManager(void);	// デストラクタ

	// コピー・ムーブ操作を禁止
	EffectResManager(const EffectResManager&) = delete;
	EffectResManager& operator=(const EffectResManager&) = delete;
	EffectResManager(EffectResManager&&) = delete;
	EffectResManager& operator=(EffectResManager&&) = delete;

public:

	// エフェクトの種類
	enum class TYPE
	{
		ATTACK_HIT,		// 攻撃命中
		ATTACK_HIT3,	// 3段目攻撃命中
		BREAK_APPLE,	// リンゴ壊れる
		BREAK_PEAR,		// 洋ナシ壊れる
		BREAK_ONION,	// 玉ねぎ壊れる
		BREAK_TOMATO,	// トマト壊れる
		BREAK_PEPPER,	// ピーマン壊れる
		BREAK_SMOKE,	// 故障煙
		JUMP,			// ジャンプ
		DUST_CLOUD,		// 土煙
		DOWN_DUST_CLOUD,// スタン土煙
	};

public:

	// リソースのロード
	void Load(void);

	// リソースの破棄
	void Destroy(void);

	// エフェクシアのリソースハンドルを取得
	int GetResourceId(TYPE type);

	// エフェクト再生
	int PlayEffect(float scale, VECTOR dir, VECTOR pos, EffectResManager::TYPE effectType);

private:

	// エフェクシアのリソースハンドル
	std::map<TYPE, int> resourceIds_;
};



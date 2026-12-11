#pragma once

#include <unordered_map>
#include "../Wave/WaveTag.h"

// 猫ロボットの攻撃情報（どの攻撃出すかなど）
struct CatRobotAttackData
{
	// 倒れるまで何回攻撃を行うか
	int attackNum_;

	// 攻撃出現比率 （5つ全部で1になるように設定）
	float probabilityAttack1_;	// 食材攻撃
	float probabilityAttack2_;	// お皿攻撃上下
	float probabilityAttack3_;	// お皿攻撃左右
	float probabilityAttack4_;	// カトラリー攻撃上下
	float probabilityAttack5_;	// カトラリー攻撃左右
};

// 猫ロボットの攻撃情報
namespace CatRobotAttackTable
{
	extern const std::unordered_map<WAVE_TAG, CatRobotAttackData> Table;
}

// 攻撃1の（食材攻撃）データ
struct Attack1Data
{
	// 降ってくる数
	int appleNum_;	// リンゴ
	int pearNum_;	// 洋ナシ
	int onionNum_;	// 玉ねぎ
	int tomatoNum_;	// トマト
	int pepperNum_;	// ピーマン

	// 待機時間
	int idleTimeMin_;	// 最小
	int idleTimeMax_;	// 最大

	// 攻撃を行う回数
	int attackNum_;

	// 移動速度
	float moveSpeed_;
};

// 食材攻撃
namespace Attack1Table
{
	extern const std::unordered_map<WAVE_TAG, Attack1Data> Table;
}

// 攻撃2,3の（お皿攻撃）データ
struct Attack2Attack3Data
{
	// 待機時間
	int idleTimeFirst_;	// 1枚目の待機時間
	int idleTime_;		// 1本目以降の待機時間の基準値

	// 攻撃を行う回数
	int attackNum_;

	// 移動速度
	float moveSpeed_;
};

// お皿攻撃
// 左右
namespace Attack2Table
{
	extern const std::unordered_map<WAVE_TAG, Attack2Attack3Data> Table;
}
// 上下
namespace Attack3Table
{
	extern const std::unordered_map<WAVE_TAG, Attack2Attack3Data> Table;
}

// 攻撃4,5の（カトラリー攻撃）データ
struct Attack4Attack5Data
{
	// 個数
	int cutleryNum_;

	// 待機時間
	int idleTimeFirst_;	// 1枚目の待機時間
	int idleTime_;		// 1本目以降の待機時間の基準値

	// 攻撃を行う回数
	int attackNum_;

	// 移動速度
	float moveSpeed_;
};

// カトラリー攻撃
// 左右
namespace Attack4Table
{
	extern const std::unordered_map<WAVE_TAG, Attack4Attack5Data> Table;
}
// 上下
namespace Attack5Table
{
	extern const std::unordered_map<WAVE_TAG, Attack4Attack5Data> Table;
}

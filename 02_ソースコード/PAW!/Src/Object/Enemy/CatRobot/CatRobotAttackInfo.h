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
	float probabilityAttack2_;	// お皿攻撃左右
	float probabilityAttack3_;	// お皿攻撃上下
	float probabilityAttack4_;	// カトラリー攻撃左右
	float probabilityAttack5_;	// カトラリー攻撃上下
	float probabilityAttack6_;	// お皿攻撃左右(ランダム)
	float probabilityAttack7_;	// お皿攻撃上下(ランダム)
	float probabilityAttack8_;	// お皿攻撃-+(L字)
	float probabilityAttack9_;	// お皿攻撃++(L字)
	float probabilityAttack10_;	// お皿攻撃++(L字)
	float probabilityAttack11_;	// お皿攻撃++(L字)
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
struct PlateAttckData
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
	extern const std::unordered_map<WAVE_TAG, PlateAttckData> Table;
}
// 上下
namespace Attack3Table
{
	extern const std::unordered_map<WAVE_TAG, PlateAttckData> Table;
}

// 攻撃4,5の（カトラリー攻撃）データ
struct CutleryAttackData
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
	extern const std::unordered_map<WAVE_TAG, CutleryAttackData> Table;
}
// 上下
namespace Attack5Table
{
	extern const std::unordered_map<WAVE_TAG, CutleryAttackData> Table;
}

struct PlateRandomAttckData
{
	// 待機時間
	int idleTimeMin_;	// 最小待機時間
	int idleTimeMax_;	// 最大待機時間

	// 攻撃を行う回数
	int attackNum_;

	// 移動速度
	float moveSpeed_;
};

// ランダムお皿攻撃
// 左右
namespace Attack6Table
{
	extern const std::unordered_map<WAVE_TAG, PlateRandomAttckData> Table;
}
// 上下
namespace Attack7Table
{
	extern const std::unordered_map<WAVE_TAG, PlateRandomAttckData> Table;
}

// L字お皿攻撃
// -*
namespace Attack8Table
{
	extern const std::unordered_map<WAVE_TAG, PlateAttckData> Table;
}
// ++
namespace Attack9Table
{
	extern const std::unordered_map<WAVE_TAG, PlateAttckData> Table;
}

// L字カトラリー攻撃
// -+
namespace Attack10Table
{
	extern const std::unordered_map<WAVE_TAG, CutleryAttackData> Table;
}
// ++
namespace Attack11Table
{
	extern const std::unordered_map<WAVE_TAG, CutleryAttackData> Table;
}

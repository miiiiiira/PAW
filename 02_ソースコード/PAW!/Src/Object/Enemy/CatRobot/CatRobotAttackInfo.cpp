#include "CatRobotAttackInfo.h"

// 猫ロボットの攻撃情報（どの攻撃出すかなど）
namespace CatRobotAttackTable
{
	const std::unordered_map<WAVE_TAG, CatRobotAttackData> Table =
	{
		// ウェーブ番号、攻撃回数、食材、皿LR、皿UD、ｶﾄLR、ｶﾄUD、皿LR_RM、皿UD_RM、皿-+_L、皿++_L、ｶﾄ-+_L、ｶﾄ++_L
		{ WAVE_TAG::WAVE_1, {4, 0.2f, 0.2f, 0.2f, 0.2f, 0.2f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f}},
		{ WAVE_TAG::WAVE_2, {4, 0.1f, 0.1f, 0.1f, 0.2f, 0.2f, 0.15f, 0.15f, 0.0f, 0.0f, 0.0f, 0.0f}},
		{ WAVE_TAG::WAVE_3, {4, 0.1f, 0.1f, 0.1f, 0.2f, 0.2f, 0.15f, 0.15f, 0.0f, 0.0f, 0.0f, 0.0f}},
		{ WAVE_TAG::WAVE_4, {4, 0.02f, 0.02f, 0.02f, 0.02f, 0.02f, 0.15f, 0.15f, 0.15f, 0.15f, 0.15f, 0.15f}},
	};
}

// 攻撃1の（食材攻撃）データ
namespace Attack1Table
{
	const std::unordered_map<WAVE_TAG, Attack1Data> Table =
	{
		{ WAVE_TAG::WAVE_1,{5, 5, 5, 5, 5, 75, 150, 1, 30.0f}},
		{ WAVE_TAG::WAVE_2,{6, 6, 6, 6, 6, 75, 150, 1, 30.0f}},
		{ WAVE_TAG::WAVE_3,{6, 6, 6, 6, 6, 75, 150, 1, 30.0f}},
		{ WAVE_TAG::WAVE_4,{8, 8, 8, 8, 8, 65, 150, 1, 30.0f}},
	};
}

// 攻撃2,3の（お皿攻撃）データ
// 左右
namespace Attack2Table
{
	const std::unordered_map<WAVE_TAG, PlateAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{70, 40, 1, 40.0f}},
		{ WAVE_TAG::WAVE_2,{70, 30, 1, 45.0f}},
		{ WAVE_TAG::WAVE_3,{70, 30, 1, 45.0f}},
		{ WAVE_TAG::WAVE_4,{70, 20, 1, 50.0f}},
	};
}
// 上下
namespace Attack3Table
{
	const std::unordered_map<WAVE_TAG, PlateAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{70, 40, 1, 40.0f}},
		{ WAVE_TAG::WAVE_2,{70, 30, 1, 45.0f}},
		{ WAVE_TAG::WAVE_3,{70, 30, 1, 45.0f}},
		{ WAVE_TAG::WAVE_4,{70, 20, 1, 50.0f}},
	};
}

// 攻撃4,5の（カトラリー攻撃）データ
// 左右
namespace Attack4Table
{
	const std::unordered_map<WAVE_TAG, CutleryAttackData> Table =
	{
		{ WAVE_TAG::WAVE_1,{4, 75, 50, 1, 40.0f}},
		{ WAVE_TAG::WAVE_2,{4, 75, 45, 1, 50.0f}},
		{ WAVE_TAG::WAVE_3,{5, 75, 40, 1, 50.0f}},
		{ WAVE_TAG::WAVE_4,{5, 75, 40, 1, 60.0f}},
	};
}
// 上下
namespace Attack5Table
{
	const std::unordered_map<WAVE_TAG, CutleryAttackData> Table =
	{
		{ WAVE_TAG::WAVE_1,{4, 75, 50, 1, 40.0f}},
		{ WAVE_TAG::WAVE_2,{4, 75, 45, 1, 50.0f}},
		{ WAVE_TAG::WAVE_3,{5, 75, 40, 1, 50.0f}},
		{ WAVE_TAG::WAVE_4,{5, 75, 40, 1, 60.0f}},
	};
}

// ランダムお皿攻撃
// 左右
namespace Attack6Table
{
	const std::unordered_map<WAVE_TAG, PlateRandomAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{180, 70, 1, 40.0f}},
		{ WAVE_TAG::WAVE_2,{180, 70, 1, 45.0f}},
		{ WAVE_TAG::WAVE_3,{180, 70, 1, 45.0f}},
		{ WAVE_TAG::WAVE_4,{180, 70, 1, 50.0f}},
	};
}
// 上下
namespace Attack7Table
{
	const std::unordered_map<WAVE_TAG, PlateRandomAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{180, 70, 1, 40.0f}},
		{ WAVE_TAG::WAVE_2,{180, 70, 1, 45.0f}},
		{ WAVE_TAG::WAVE_3,{180, 70, 1, 45.0f}},
		{ WAVE_TAG::WAVE_4,{180, 70, 1, 50.0f}},
	};
}

// L字お皿攻撃
// 左右
namespace Attack8Table
{
	const std::unordered_map<WAVE_TAG, PlateAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{85, 50, 2, 25.0f}},
		{ WAVE_TAG::WAVE_2,{85, 45, 2, 30.0f}},
		{ WAVE_TAG::WAVE_3,{85, 45, 2, 35.0f}},
		{ WAVE_TAG::WAVE_4,{85, 40, 2, 45.0f}},
	};
}
// 上下
namespace Attack9Table
{
	const std::unordered_map<WAVE_TAG, PlateAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{85, 50, 2, 25.0f}},
		{ WAVE_TAG::WAVE_2,{85, 45, 2, 30.0f}},
		{ WAVE_TAG::WAVE_3,{85, 45, 2, 35.0f}},
		{ WAVE_TAG::WAVE_4,{85, 40, 2, 45.0f}},
	};
}

// L字カトラリー攻撃データ 本数はL字全体の本数で使用
// -+
namespace Attack10Table
{
	const std::unordered_map<WAVE_TAG, CutleryAttackData> Table =
	{
		{ WAVE_TAG::WAVE_1,{6, 85, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_2,{6, 85, 50, 2, 40.0f}},
		{ WAVE_TAG::WAVE_3,{6, 85, 50, 2, 45.0f}},
		{ WAVE_TAG::WAVE_4,{6, 85, 50, 2, 50.0f}},
	};
}
// ++
namespace Attack11Table
{
	const std::unordered_map<WAVE_TAG, CutleryAttackData> Table =
	{
		{ WAVE_TAG::WAVE_1,{6, 85, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_2,{6, 85, 50, 2, 40.0f}},
		{ WAVE_TAG::WAVE_3,{6, 85, 50, 2, 45.0f}},
		{ WAVE_TAG::WAVE_4,{6, 85, 50, 2, 50.0f}},
	};
}

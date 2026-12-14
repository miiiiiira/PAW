#include "CatRobotAttackInfo.h"

// 猫ロボットの攻撃情報（どの攻撃出すかなど）
namespace CatRobotAttackTable
{
	const std::unordered_map<WAVE_TAG, CatRobotAttackData> Table =
	{
		// ウェーブ番号、スタンまでの攻撃回数、食材、お皿左右、お皿上下、カトラリー左右、カトラリー上下、お皿左右（ランダム）、お皿上下（ランダム）、お皿-+（L字）、お皿++（L字）、カトラリー-+（L字）、カトラリー++（L字）
		{ WAVE_TAG::WAVE_1,{1, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f}},
		{ WAVE_TAG::WAVE_2,{1, 0.4f, 0.2f, 0.2f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f}},
		{ WAVE_TAG::WAVE_3,{1, 0.4f, 0.2f, 0.2f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f}},
		{ WAVE_TAG::WAVE_4,{1, 0.4f, 0.2f, 0.2f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f}},
	};
}

// 攻撃1の（食材攻撃）データ
namespace Attack1Table
{
	const std::unordered_map<WAVE_TAG, Attack1Data> Table =
	{
		{ WAVE_TAG::WAVE_1,{2, 2, 2, 2, 2, 120, 240, 3, 20.0f}},
		{ WAVE_TAG::WAVE_2,{2, 2, 2, 2, 2, 120, 240, 3, 20.0f}},
		{ WAVE_TAG::WAVE_3,{2, 2, 2, 2, 2, 120, 240, 3, 20.0f}},
		{ WAVE_TAG::WAVE_4,{2, 2, 2, 2, 2, 120, 240, 3, 20.0f}},
	};
}

// 攻撃2,3の（お皿攻撃）データ
// 左右
namespace Attack2Table
{
	const std::unordered_map<WAVE_TAG, PlateAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_2,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_3,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_4,{75, 50, 2, 30.0f}},
	};
}
// 上下
namespace Attack3Table
{
	const std::unordered_map<WAVE_TAG, PlateAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_2,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_3,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_4,{75, 50, 2, 30.0f}},
	};
}

// 攻撃4,5の（カトラリー攻撃）データ
// 左右
namespace Attack4Table
{
	const std::unordered_map<WAVE_TAG, CutleryAttackData> Table =
	{
		{ WAVE_TAG::WAVE_1,{4, 75, 50, 1, 30.0f}},
		{ WAVE_TAG::WAVE_2,{4, 75, 50, 1, 30.0f}},
		{ WAVE_TAG::WAVE_3,{4, 75, 50, 1, 30.0f}},
		{ WAVE_TAG::WAVE_4,{4, 75, 50, 1, 30.0f}},
	};
}
// 上下
namespace Attack5Table
{
	const std::unordered_map<WAVE_TAG, CutleryAttackData> Table =
	{
		{ WAVE_TAG::WAVE_1,{4, 75, 50, 1, 30.0f}},
		{ WAVE_TAG::WAVE_2,{4, 75, 50, 1, 30.0f}},
		{ WAVE_TAG::WAVE_3,{4, 75, 50, 1, 30.0f}},
		{ WAVE_TAG::WAVE_4,{4, 75, 50, 1, 30.0f}},
	};
}

// ランダムお皿攻撃
// 左右
namespace Attack6Table
{
	const std::unordered_map<WAVE_TAG, PlateRandomAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{200, 75, 2, 30.0f}},
		{ WAVE_TAG::WAVE_2,{200, 75, 2, 30.0f}},
		{ WAVE_TAG::WAVE_3,{200, 75, 2, 30.0f}},
		{ WAVE_TAG::WAVE_4,{200, 75, 2, 30.0f}},
	};
}
// 上下
namespace Attack7Table
{
	const std::unordered_map<WAVE_TAG, PlateRandomAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{200, 75, 2, 30.0f}},
		{ WAVE_TAG::WAVE_2,{200, 75, 2, 30.0f}},
		{ WAVE_TAG::WAVE_3,{200, 75, 2, 30.0f}},
		{ WAVE_TAG::WAVE_4,{200, 75, 2, 30.0f}},
	};
}

// L字お皿攻撃
// 左右
namespace Attack8Table
{
	const std::unordered_map<WAVE_TAG, PlateAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_2,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_3,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_4,{75, 50, 2, 30.0f}},
	};
}
// 上下
namespace Attack9Table
{
	const std::unordered_map<WAVE_TAG, PlateAttckData> Table =
	{
		{ WAVE_TAG::WAVE_1,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_2,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_3,{75, 50, 2, 30.0f}},
		{ WAVE_TAG::WAVE_4,{75, 50, 2, 30.0f}},
	};
}

// L字カトラリー攻撃データ 本数はL字全体の本数で使用
// -+
namespace Attack10Table
{
	const std::unordered_map<WAVE_TAG, CutleryAttackData> Table =
	{
		{ WAVE_TAG::WAVE_1,{4, 75, 50, 5, 30.0f}},
		{ WAVE_TAG::WAVE_2,{4, 75, 50, 5, 30.0f}},
		{ WAVE_TAG::WAVE_3,{4, 75, 50, 5, 30.0f}},
		{ WAVE_TAG::WAVE_4,{4, 75, 50, 5, 30.0f}},
	};
}
// ++
namespace Attack11Table
{
	const std::unordered_map<WAVE_TAG, CutleryAttackData> Table =
	{
		{ WAVE_TAG::WAVE_1,{4, 75, 50, 5, 30.0f}},
		{ WAVE_TAG::WAVE_2,{4, 75, 50, 5, 30.0f}},
		{ WAVE_TAG::WAVE_3,{4, 75, 50, 5, 30.0f}},
		{ WAVE_TAG::WAVE_4,{4, 75, 50, 5, 30.0f}},
	};
}

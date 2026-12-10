#include "CatRobotAttackInfo.h"

namespace CatRobotAttackTable
{
	const std::unordered_map<WAVE_TAG, CatRobotAttackData> Table =
	{
		{ WAVE_TAG::WAVE_1,{true,true,true,true,true}},
		{ WAVE_TAG::WAVE_2,{true,true,true,true,true}},
		{ WAVE_TAG::WAVE_3,{true,true,true,true,true}},
		{ WAVE_TAG::WAVE_4,{true,true,true,true,true}},
	};
}

namespace Attack1Table
{
	const std::unordered_map<WAVE_TAG, Attack1Data> Table =
	{
		{ WAVE_TAG::WAVE_1,{2,2,2,2,2,120,240,3,20.0f}},
		{ WAVE_TAG::WAVE_2,{2,2,2,2,2,120,240,3,20.0f}},
		{ WAVE_TAG::WAVE_3,{2,2,2,2,2,120,240,3,20.0f}},
		{ WAVE_TAG::WAVE_4,{2,2,2,2,2,120,240,3,20.0f}},
	};
}

namespace Attack2Attack3Table
{
	const std::unordered_map<WAVE_TAG, Attack2Attack3Data> Table =
	{
		{ WAVE_TAG::WAVE_1,{2,75,50,2,30.0f}},
		{ WAVE_TAG::WAVE_2,{2,75,50,2,30.0f}},
		{ WAVE_TAG::WAVE_3,{2,75,50,2,30.0f}},
		{ WAVE_TAG::WAVE_4,{2,75,50,2,30.0f}},
	};
}

namespace Attack4Attack5Table
{
	const std::unordered_map<WAVE_TAG, Attack4Attack5Data> Table =
	{
		{ WAVE_TAG::WAVE_1,{4,75,50,1,30.0f}},
		{ WAVE_TAG::WAVE_2,{4,75,50,1,30.0f}},
		{ WAVE_TAG::WAVE_3,{4,75,50,1,30.0f}},
		{ WAVE_TAG::WAVE_4,{4,75,50,1,30.0f}},
	};
}
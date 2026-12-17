#include "SoundTable.h"

// サウンドID から サウンドパスを取得

// システム用
namespace SoundTable_System
{
	const std::unordered_map<SoundID, SoundData> Table =
	{
		{ SoundID::SYS_BUTTON,		{"Data/Sound/System/SYS_BUTTON.mp3",	SoundType::SE_2D, 200, 0.0f ,0.0f } },
		{ SoundID::SYS_SELECT_ON,	{"Data/Sound/System/SYS_SELECT_ON.mp3",	SoundType::SE_2D, 200, 0.0f ,0.0f } },
		{ SoundID::SYS_SELECT_CLICK,{"Data/Sound/System/system.mp3",		SoundType::SE_2D, 200, 0.0f ,0.0f } },
		{ SoundID::SYS_ENTER,		{"Data/Sound/System/system.mp3",		SoundType::SE_2D, 200, 0.0f ,0.0f } },
		{ SoundID::SYS_CANCEL,		{"Data/Sound/System/system.mp3",		SoundType::SE_2D, 200, 0.0f ,0.0f } },
		{ SoundID::SYS_PAUSE_ON,	{"Data/Sound/System/SYS_PAUSE_ON.wav",	SoundType::SE_2D, 200, 0.0f ,0.0f } },
		{ SoundID::SYS_PAUSE_OFF,	{"Data/Sound/System/SYS_PAUSE_OFF.wav",	SoundType::SE_2D, 200, 0.0f ,0.0f } },
	};
}

// タイトル画面用
namespace SoundTable_Title
{
	const std::unordered_map<SoundID, SoundData> Table =
	{
		{ SoundID::BGM_TITLE,		{"Data/Sound/Title/BGM_TITLE.wav",			SoundType::BGM, 200, 0.0f ,0.0f} },
		{ SoundID::SE_CHIME,		{"Data/Sound/Title/SE_CHIME.mp3",			SoundType::SE_2D, 200, 0.0f ,0.0f} },
		{ SoundID::SE_CAT_VOICE_1,	{"Data/Sound/Title/SE_CAT_VOICE_1.mp3",		SoundType::SE_2D, 200, 0.0f ,0.0f } },
	};
}

// ゲーム画面用
namespace SoundTable_Game
{
	const std::unordered_map<SoundID, SoundData> Table =
	{
		{ SoundID::BGM_GAME_1,		{"Data/Sound/Game/BGM_GAME.mp3",		SoundType::BGM, 180, 0.0f ,0.0f} },
		{ SoundID::BGM_GAME_2,		{"Data/Sound/Game/BGM_GAME.mp3",		SoundType::BGM, 180, 0.0f ,0.0f} },
		{ SoundID::BGM_GAME_3,		{"Data/Sound/Game/BGM_GAME.mp3",		SoundType::BGM, 180, 0.0f ,0.0f} },
		{ SoundID::BGM_GAME_4,		{"Data/Sound/Game/BGM_GAME.mp3",		SoundType::BGM, 180, 200.0f ,0.9f} },

		{ SoundID::BGM_RAT_EVENT,	{"Data/Sound/Game/BGM_RAT_EVENT.mp3",	SoundType::BGM, 200, 0.0f ,0.0f} },
		{ SoundID::BGM_FIRST_EVENT,	{"Data/Sound/Game/BGM_FIRST_EVENT.mp3",	SoundType::BGM, 200, 0.0f ,0.0f} },

		{ SoundID::SE_JUMP,			{"Data/Sound/Game/Player/SE_JUMP.mp3",			SoundType::SE_2D, 200, 0.0f ,0.0f} },
		{ SoundID::SE_AVOID,		{"Data/Sound/Game/Player/SE_AVOID.mp3",			SoundType::SE_2D, 200, 0.0f ,0.0f} },
		{ SoundID::SE_ATTACK_1,		{"Data/Sound/Game/Player/SE_ATTACK_1.mp3",		SoundType::SE_2D, 200, 0.0f ,0.0f} },
		{ SoundID::SE_ATTACK_2,		{"Data/Sound/Game/Player/SE_ATTACK_2.mp3",		SoundType::SE_2D, 200, 0.0f ,0.0f} },
		{ SoundID::SE_ATTACK_3,		{"Data/Sound/Game/Player/SE_ATTACK_3.mp3",		SoundType::SE_2D, 200, 0.0f ,0.0f} },
		{ SoundID::SE_MOVE,			{"Data/Sound/Game/Player/SE_MOVE.wav",			SoundType::SE_2D, 200, 0.0f ,0.0f} },
		{ SoundID::SE_PLAYER_DAMAGE,	{"Data/Sound/Game/Player/SE_PLAYER_DAMAGE.mp3",		SoundType::SE_2D, 200, 0.0f ,0.0f} },

		{ SoundID::SE_ROBOT_ATTACK_START,	{"Data/Sound/Game/Enemy/SE_ROBOT_ATTACK_START.mp3",	SoundType::SE_2D, 255, 0.0f ,0.0f} },
		{ SoundID::SE_ROBOT_ATTACK1,		{"Data/Sound/Game/Enemy/SE_ROBOT_ATTACK1.mp3",		SoundType::SE_2D, 255, 0.0f ,0.0f} },
		{ SoundID::SE_ROBOT_ATTACK2,		{"Data/Sound/Game/Enemy/SE_ROBOT_ATTACK2.mp3",		SoundType::SE_2D, 255, 0.0f ,0.0f} },
		{ SoundID::SE_RAT_DAMAGE,			{"Data/Sound/Game/Enemy/SE_RAT_DAMAGE.mp3",			SoundType::SE_2D, 200, 0.0f ,0.0f} },
		{ SoundID::SE_RAT_DEAD,				{"Data/Sound/Game/Enemy/SE_RAT_DEAD.mp3",			SoundType::SE_2D, 200, 0.0f ,0.0f} },
		{ SoundID::SE_ROBOT_DAMAGE,			{"Data/Sound/Game/Enemy/SE_ROBOT_DAMAGE.mp3",		SoundType::SE_2D, 255, 0.0f ,0.0f} },
		{ SoundID::SE_ROBOT_FALL_DOWN,		{"Data/Sound/Game/Enemy/SE_ROBOT_FALL_DOWN.mp3",	SoundType::SE_2D, 200, 0.0f ,0.0f} },
		{ SoundID::SE_ROBOT_GET_UP,			{"Data/Sound/Game/Enemy/SE_ROBOT_GET_UP.mp3",		SoundType::SE_2D, 255, 0.0f ,0.0f} },
	};
}

// ゲームオーバー画面用
namespace SoundTable_GameOver
{
	const std::unordered_map<SoundID, SoundData> Table =
	{
		{ SoundID::BGM_GAMEOVER, {"Data/Sound/GameOver/BGM_GAMEOVER.mp3", SoundType::BGM, 220, -1200.0f, 1.25f} },
	};
}

// ゲームクリア画面用
namespace SoundTable_GameClear
{
	const std::unordered_map<SoundID, SoundData> Table =
	{
		{ SoundID::BGM_GAMECLEAR, {"Data/Sound/GameClear/BGM_GAMECLEAR.mp3", SoundType::BGM, 200, 0.0f, 0.0f } },
	};
}

#pragma once
#include <DxLib.h>

class CatRobot; // 前方宣言

// 状態関数型
typedef void(*catRobotStateFunction)(CatRobot&);

// 猫ロボット状態
enum CAT_ROBOT_STATE
{
	CAT_ROBOT_STATE_IDLE,		// 待機中
	CAT_ROBOT_STATE_MOVE,		// 移動中
	CAT_ROBOT_STATE_ATTACK,		// 攻撃中
	CAT_ROBOT_STATE_CHANCE,		// プレイヤーの攻撃チャンス
	CAT_ROBOT_STATE_DEAD,		// 死亡
	CAT_ROBOT_STATE_END,		// 終了

	CAT_ROBOT_STATE_MAX
};

// 猫ロボット攻撃状態
enum CAT_ROBOT_ATTACK_STATE
{
	CAT_ROBOT_ATTACK_SELECT,	// 攻撃選択
	CAT_ROBOT_ATTACK_1,			// 食材爆撃
	CAT_ROBOT_ATTACK_2,			// お皿攻撃上下
	CAT_ROBOT_ATTACK_3,			// お皿攻撃左右
	CAT_ROBOT_ATTACK_4,			// ナイフ攻撃上下
	CAT_ROBOT_ATTACK_5,			// ナイフ攻撃左右
	CAT_ROBOT_ATTACK_6,			// お皿攻撃上下(ランダム)
	CAT_ROBOT_ATTACK_7,			// お皿攻撃左右(ランダム)
	CAT_ROBOT_ATTACK_8,			// お皿攻撃+-(L字)
	CAT_ROBOT_ATTACK_9,			// お皿攻撃++(L字)
	CAT_ROBOT_ATTACK_10,		// ナイフ攻撃+-(L字)
	CAT_ROBOT_ATTACK_11,		// ナイフ攻撃++(L字)
	CAT_ROBOT_ATTACK_END,		// 攻撃終了

	CAT_ROBOT_ATTACK_MAX
};

// 猫ロボットチャンス状態
enum CAT_ROBOT_CHANCE_STATE
{
	CAT_ROBOT_CHANCE_START,	// 攻撃を受けられる位置まで移動する
	CAT_ROBOT_CHANCE_STUN,	// スタンして無防備になる(プレイヤーの攻撃チャンス)
	CAT_ROBOT_CHANCE_END,	// スタンから回復し、通常行動へ戻る

	CAT_ROBOT_CHANCE_MAX
};

// 状態遷移
struct CatRobotStateCtrl
{
	// 猫ロボット状態
	// ステート
	CAT_ROBOT_STATE state_;
	// ステートテーブル
	catRobotStateFunction initStateTable_[CAT_ROBOT_STATE_MAX];
	catRobotStateFunction updateStateTable_[CAT_ROBOT_STATE_MAX];

	// 猫ロボット攻撃状態
	// ステート
	CAT_ROBOT_ATTACK_STATE attackState_;
	// ステートテーブル
	catRobotStateFunction initAttackTable_[CAT_ROBOT_ATTACK_MAX];
	catRobotStateFunction updateAttackTable_[CAT_ROBOT_ATTACK_MAX];

	// 猫ロボット被ダメージ状態
	// ステート
	CAT_ROBOT_CHANCE_STATE chanceState_;
	// ステートテーブル
	catRobotStateFunction initChanceTable_[CAT_ROBOT_CHANCE_MAX];
	catRobotStateFunction updateChanceTable_[CAT_ROBOT_CHANCE_MAX];
};

struct CatRobotInfo
{
	VECTOR moveDir_ = {};	// 移動方向

	float moveSpeed_ = 0;	// 移動速度

	int hp_ = 0;	// 今現在のHP

	int attackNum_ = 0;	// 特定の種類の攻撃を行う回数

	int attackNumAll_ = 0;	// 攻撃を行う回数

	int stunTime_ = 0;	// スタン時間

	float easingTime_ = 0.0f;	// イージング用時間

	int invincibleTime_ = 0;	// 無敵時間

	int toppleTime_ = 0;	// 倒れるまでの時間

	VECTOR plateCutleryAttackPos_ = {};	// 攻撃2,3,4,5の座標を返すための変数

	VECTOR startAngle_ = {};	// 角度補間の開始角度

	int stunCameraEndCount_ = 0;	// カメラ終了のカウント

	int usePlateNum_ = 0;	// 使用している皿の数
};

struct CatRobotUiInfo
{
	// 画像ハンドル
	int catRobotTextImage_ = -1;	// 猫ロボットテキスト画像
	int hpBaseImage_ = -1;			// HP背景
	int hpImage_ = -1;				// HP
	int attackChanceImage_ = -1;	// 攻撃チャンス画像

	int alpha_ = 0;	// アルファ値
};

enum class CAT_ROBOT_ANIMATION
{
	IDLE,
	CONFUSION,

	MAX
};
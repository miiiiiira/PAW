#include "../../Object.h"
#include "../../Component/Graphics/Render3D.h"
#include "../../Component/Animation/Animation.h"
#include "../../Camera/CameraUtility.h"
#include "../../../Collision/3DCollider/CapsuleCollider.h"
#include "../../../Math/Easing.h"
#include "Attack/Attack1/Attack1.h"
#include "Attack/Attack1/Apple/Attack1Apple.h"
#include "Attack/Attack1/Pear/Attack1Pear.h"
#include "Attack/Attack1/Onion/Attack1Onion.h"
#include "Attack/Attack1/Tomato/Attack1Tomato.h"
#include "Attack/Attack1/Pepper/Attack1Pepper.h"
#include "Attack/PlateAttack/PlateAttack.h"
#include "Attack/CutleryAttack/CutleryAttack.h"
#include "../../../Application.h"
#include "../../../Audio/AudioManager.h"
#include "../Wave/WaveManager.h"
#include "../../../Graphics/EffectResManager.h"

#include "CatRobot.h"

namespace
{
	// 座標設定
	constexpr VECTOR DEFAULT_POS = { 0.0f,-1500.0f,3000.0f };

	// カプセル設定
	constexpr VECTOR CAPSULE_START_OFFSET = { 0.0f,2000.0f,0.0f };
	constexpr VECTOR CAPSULE_END_OFFSET = { 0.0f,500.0f,0.0f };
	constexpr float CAPSULE_RADIUS = 600.0f;

	// 重力設定
	constexpr float GRAVITY = -1.98f;	// 重力加速度
	constexpr float MAX_FALL = -20.0f;	// 最大落下速度

	// リミット設定
	constexpr int INVINCIBLE_TIME = 20;	// 無敵時間

	// アニメーション設定
	constexpr float ANIM_SPEED_IDLE = 0.6f;
	constexpr float ANIM_SPEED_CONFUSION = 0.7f;

	// 攻撃設定
	// 攻撃1の（食材攻撃）
	constexpr int ATTACK1_RANGE = 2000;			// 攻撃範囲
	constexpr int ATTACK1_TRY_MAX = 10;			// 最大挑戦回数
	// 攻撃2,3の（お皿攻撃）
	constexpr float PLATE_POS_Y = 70.0f;			// Y座標
	constexpr int ATTACK2_NUM = 2;					// 攻撃を行う回数
	constexpr int ATTACK3_NUM = 2;					// 攻撃を行う回数
	constexpr int PLATE_FLYING_NUM = 4;				// 個数
	constexpr float PLATE_MOVE_DISTANCE = 2000.0f;	// 攻撃距離
	constexpr int PLATE_IDLE = 75;					// お皿1本目の待機時間
	constexpr int PLATE_IDLE_COUNT = 50;			// 1本目以降の待機時間の基準値
	// 攻撃全体の回数
	constexpr int ATTACK_NUM_ALL = 1;
	// 攻撃4,5の（カトラリー攻撃）
	constexpr float CUTLERY_POS_Y = 30.0f;				// Y座標
	constexpr int CUTLERY_FLYING_NUM = 4;				// 個数
	constexpr float CUTLERY_MOVE_DISTANCE = 2000.0f;	// 攻撃距離
	constexpr int CUTLERY_IDLE = 75;					// カトラリー1本目の待機時間
	constexpr int CUTLERY_IDLE_COUNT = 50;				// 1本目以降の待機時間の基準値

	// ダメージ時のリアクション設定
	constexpr COLOR_F COLOR_DIF_DEFAULT = { 1.0f, 1.0f, 1.0f, 1.0f };	// 標準の拡散光色
	constexpr COLOR_F COLOR_DIF_BLINK = { 1.0f, 0.2f, 0.2f, 1.0f };		// ダメージ時の拡散光色

	// プレイヤー攻撃チャンス時設定
	constexpr int TOPPLE_TIME = 60;				// 倒れるまでの時間
	constexpr int STUN_TIME = 300;				// 時間
	constexpr VECTOR STUN_ANGLE = { -35.0f * DX_PI_F / 180.0f,-20.0f * DX_PI_F / 180.0f,0.0f };	// 角度
	constexpr float ANGLE_COEFFICIENT = 0.05f;	// 補間の係数
	constexpr float ANGLE_EPSILON = 0.01f;		// 許容角度誤差
	constexpr float EASING_MAX_TIME = 100;		// 開始値から最終値になるまでの時間

	// ランダム用数
	constexpr int ATTACK_RAND_NUM = 5000;

	// 攻撃画像座標
	constexpr int ATTACK_CHANCE_SIZE_X = 512;
	constexpr int ATTACK_CHANCE_SIZE_Y = 61;
	constexpr int ATTACK_CHANCE_POS_X = Application::SCREEN_SIZE_X - ATTACK_CHANCE_SIZE_X / 2;
	constexpr int ATTACK_CHANCE_POS_Y = ATTACK_CHANCE_SIZE_Y;

	// HP画像設定
	// 猫ロボットテキスト画像
	constexpr int CAT_ROBOT_TEXT_SIZE_X = 369;
	constexpr int CAT_ROBOT_TEXT_SIZE_Y = 34;
	constexpr int CAT_ROBOT_TEXT_POS_X = Application::SCREEN_SIZE_X / 2;
	constexpr int CAT_ROBOT_TEXT_POS_Y = CAT_ROBOT_TEXT_SIZE_Y / 2;
	// ベース画像
	constexpr int HP_BASE_SIZE_X = 640;
	constexpr int HP_BASE_SIZE_Y = 28;
	constexpr int HP_BASE_POS_X = Application::SCREEN_SIZE_X / 2;
	constexpr int HP_BASE_POS_Y = CAT_ROBOT_TEXT_SIZE_Y + HP_BASE_SIZE_Y / 2;
	// HP画像
	constexpr float HP_SIZE_X = 634;
	constexpr float HP_SIZE_Y = 20;
	constexpr float OFFSET__HP = HP_BASE_SIZE_Y - HP_SIZE_Y;
	constexpr float HP_POS_X = Application::SCREEN_SIZE_X / 2 - HP_SIZE_X / 2;
	constexpr float HP_POS_Y = CAT_ROBOT_TEXT_SIZE_Y + OFFSET__HP / 2;
	constexpr float HP_POS_END_Y = HP_POS_Y + HP_SIZE_Y;
}

CatRobot::CatRobot(void)
{
	// 猫ロボット状態
	// 初期化関数
	stateCtrl_.initStateTable_[CAT_ROBOT_STATE_IDLE] = InitIdle;
	stateCtrl_.initStateTable_[CAT_ROBOT_STATE_MOVE] = InitMove;
	stateCtrl_.initStateTable_[CAT_ROBOT_STATE_ATTACK] = InitAttack;
	stateCtrl_.initStateTable_[CAT_ROBOT_STATE_CHANCE] = InitChance;
	stateCtrl_.initStateTable_[CAT_ROBOT_STATE_DEAD] = InitDead;
	stateCtrl_.initStateTable_[CAT_ROBOT_STATE_END] = InitEnd;
	// 更新関数
	stateCtrl_.updateStateTable_[CAT_ROBOT_STATE_IDLE] = UpdateIdle;
	stateCtrl_.updateStateTable_[CAT_ROBOT_STATE_MOVE] = UpdateMove;
	stateCtrl_.updateStateTable_[CAT_ROBOT_STATE_ATTACK] = UpdateAttack;
	stateCtrl_.updateStateTable_[CAT_ROBOT_STATE_CHANCE] = UpdateChance;
	stateCtrl_.updateStateTable_[CAT_ROBOT_STATE_DEAD] = UpdateDead;
	stateCtrl_.updateStateTable_[CAT_ROBOT_STATE_END] = UpdateEnd;

	// 猫ロボット攻撃状態
	// 初期化関数
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_SELECT] = InitAttackSelect;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_1] = InitAttack1;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_2] = InitAttack2;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_3] = InitAttack3;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_4] = InitAttack4;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_5] = InitAttack5;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_END] = InitAttackEnd;
	// 更新関数
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_SELECT] = UpdateAttackSelect;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_1] = UpdateAttack1;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_2] = UpdateAttack2;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_3] = UpdateAttack3;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_4] = UpdateAttack4;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_5] = UpdateAttack5;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_END] = UpdateAttackEnd;

	// プレイヤーの攻撃チャンス状態
	// 初期化関数
	stateCtrl_.initChanceTable_[CAT_ROBOT_CHANCE_START] = InitChanceStart;
	stateCtrl_.initChanceTable_[CAT_ROBOT_CHANCE_STUN] = InitChanceStun;
	stateCtrl_.initChanceTable_[CAT_ROBOT_CHANCE_END] = InitChanceEnd;
	// 更新関数
	stateCtrl_.updateChanceTable_[CAT_ROBOT_CHANCE_START] = UpdateChanceStart;
	stateCtrl_.updateChanceTable_[CAT_ROBOT_CHANCE_STUN] = UpdateChanceStun;
	stateCtrl_.updateChanceTable_[CAT_ROBOT_CHANCE_END] = UpdateChanceEnd;
}

CatRobot::~CatRobot(void)
{
	// 画像解放
	DeleteGraph(uiInfo_.attackChanceImage_);
	DeleteGraph(uiInfo_.hpBaseImage_);
	DeleteGraph(uiInfo_.hpImage_);

	attack1_.clear();
	useAttack1_.clear();
	plateAttack_.clear();
	cutleryAttack_.clear();
}

void CatRobot::Load(void)
{
	// 攻撃チャンス画像読み込み
	uiInfo_.attackChanceImage_ = LoadGraph("Data/Image/Game/AttackChance.png");

	// HP画像読み込み
	uiInfo_.catRobotTextImage_ = LoadGraph("Data/Image/Game/catRobotText.png");
	uiInfo_.hpBaseImage_ = LoadGraph("Data/Image/Game/catRobotHpBase.png");
	uiInfo_.hpImage_ = LoadGraph("Data/Image/Game/catRobotHp.png");
}

void CatRobot::Init(void)
{
	// コンポーネントの追加
	AddComponents();

	// HPの初期化
	info_.hp_ = DEFAULT_HP;

	// 猫ロボットの状態初期化
	ChangeState(CAT_ROBOT_STATE_IDLE);
}

void CatRobot::Update(void)
{
	// 完全に死亡していたら処理を行わない
	if (stateCtrl_.state_ == CAT_ROBOT_STATE_END) return;

	// 状態別更新処理
	UpdateState();

	// 無敵時間を更新
	UpdateInvincible();
}

void CatRobot::Draw2D(void)
{
	// スタン中であれば
	if (stateCtrl_.state_ == CAT_ROBOT_STATE_CHANCE &&
		stateCtrl_.chanceState_ == CAT_ROBOT_CHANCE_STUN)
	{
		// 攻撃チャンス画像描画
		DrawRotaGraph(
			ATTACK_CHANCE_POS_X,
			ATTACK_CHANCE_POS_Y,
			1.0,
			0.0,
			uiInfo_.attackChanceImage_,
			true);
	}

	// HP描画
	// 猫ロボットテキスト
	DrawRotaGraph(
		CAT_ROBOT_TEXT_POS_X,
		CAT_ROBOT_TEXT_POS_Y,
		1.0,
		0.0,
		uiInfo_.catRobotTextImage_,
		true);

	// HP背景
	DrawRotaGraph(
		HP_BASE_POS_X,
		HP_BASE_POS_Y,
		1.0,
		0.0,
		uiInfo_.hpBaseImage_,
		true);

	// HP
	DrawExtendGraphF(
		HP_POS_X,
		HP_POS_Y,
		HP_POS_X + (HP_SIZE_X / DEFAULT_HP) * info_.hp_,
		HP_POS_END_Y,
		uiInfo_.hpImage_,
		true);
}

void CatRobot::SetCatRobotData(void)
{
	// 現在のウェーブタグを取得
	WAVE_TAG nowWaveTag = WaveManager::GetInstance().GetNowWaveTag();

	// 攻撃データを取得
	auto attackData = CatRobotAttackTable::Table.find(nowWaveTag);

	// データの中身が無ければ処理を行わない
	if (attackData == CatRobotAttackTable::Table.end())return;

	if (attackData->second.attack1_)
	{
		attack1Data_ = Attack1Table::Table.find(nowWaveTag)->second;

		// 攻撃1の初期化処理
		InitUseAttack1();
	}

	if (attackData->second.attack2_)
	{
		attack2Data_ = Attack2Attack3Table::Table.find(nowWaveTag)->second;
	}

	if (attackData->second.attack3_)
	{
		attack3Data_ = Attack2Attack3Table::Table.find(nowWaveTag)->second;
	}

	if (attackData->second.attack4_)
	{
		attack4Data_ = Attack4Attack5Table::Table.find(nowWaveTag)->second;
	}

	if (attackData->second.attack5_)
	{
		attack5Data_ = Attack4Attack5Table::Table.find(nowWaveTag)->second;
	}
}

void CatRobot::UpdateState(void)
{
	// Transformがなければ処理しない
	if (!transform_) return;

	// nullチェック
	if (stateCtrl_.updateStateTable_[stateCtrl_.state_])
	{
		// 状態別更新
		stateCtrl_.updateStateTable_[stateCtrl_.state_](*this);
	}
}

void CatRobot::InitIdle(CatRobot& catRobot)
{
	// 待機アニメーション再生
	catRobot.animation_->Play(static_cast<int>(CAT_ROBOT_ANIMATION::IDLE));
}

void CatRobot::InitMove(CatRobot& catRobot)
{
}

void CatRobot::InitAttack(CatRobot& catRobot)
{
	catRobot.info_.attackNumAll_ = ATTACK_NUM_ALL;

	// 攻撃開始音
	AudioManager::GetInstance()->PlaySE(SoundID::SE_ROBOT_ATTACK_START);

	// 攻撃種類選択へ
	catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_SELECT);
}

void CatRobot::InitChance(CatRobot& catRobot)
{
	// 攻撃種類選択へ
	catRobot.ChangeChanceState(CAT_ROBOT_CHANCE_START);
}

void CatRobot::InitDead(CatRobot& catRobot)
{
	// シェイプ変更
	MV1SetShapeRate(catRobot.render3D_->GetHandle(), 1, 1.0f);
	MV1SetShapeRate(catRobot.render3D_->GetHandle(), 4, 0.0f);

	// 待機アニメーション再生
	catRobot.animation_->Play(static_cast<int>(CAT_ROBOT_ANIMATION::IDLE));
}

void CatRobot::InitEnd(CatRobot& catRobot)
{
}

void CatRobot::UpdateIdle(CatRobot& catRobot)
{
}

void CatRobot::UpdateMove(CatRobot& catRobot)
{
}

void CatRobot::UpdateAttack(CatRobot& catRobot)
{
	// nullチェック
	if (catRobot.stateCtrl_.updateAttackTable_[catRobot.stateCtrl_.attackState_])
	{
		// 状態別更新
		catRobot.stateCtrl_.updateAttackTable_[catRobot.stateCtrl_.attackState_](catRobot);
	}
}

void CatRobot::UpdateChance(CatRobot& catRobot)
{
	// nullチェック
	if (catRobot.stateCtrl_.updateChanceTable_[catRobot.stateCtrl_.chanceState_])
	{
		// 状態別更新
		catRobot.stateCtrl_.updateChanceTable_[catRobot.stateCtrl_.chanceState_](catRobot);
	}
}

void CatRobot::UpdateDead(CatRobot& catRobot)
{
	// 完全終了へ
	catRobot.ChangeState(CAT_ROBOT_STATE_END);
}

void CatRobot::UpdateEnd(CatRobot& catRobot)
{
}

void CatRobot::ChangeState(CAT_ROBOT_STATE state)
{
	// 指定されたステートへ変更
	stateCtrl_.state_ = state;

	// nullチェック
	if (stateCtrl_.initStateTable_[stateCtrl_.state_])
	{
		// 状態別初期化
		stateCtrl_.initStateTable_[stateCtrl_.state_](*this);
	}
}

void CatRobot::InitAttackSelect(CatRobot& catRobot)
{
}

void CatRobot::InitAttack1(CatRobot& catRobot)
{
	// 0以下であれば
	if (catRobot.info_.attackNum_ <= 0)
	{
		// 食材攻撃の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack1Data_.attackNum_;
	}

	// 攻撃1の座標決め
	catRobot.ResetAttack1Pos();
}

void CatRobot::InitAttack2(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// 食材攻撃の回数初期化
		catRobot.info_.attackNum_ = ATTACK2_NUM;
	}

	// 攻撃2の座標決め
	catRobot.ResetPlateAttackPos(true);
}

void CatRobot::InitAttack3(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// 食材攻撃の回数初期化
		catRobot.info_.attackNum_ = ATTACK3_NUM;
	}

	// 攻撃2の座標決め
	catRobot.ResetPlateAttackPos(false);
}

void CatRobot::InitAttack4(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// 食材攻撃の回数初期化
		catRobot.info_.attackNum_ = ATTACK3_NUM;
	}

	// 攻撃2の座標決め
	catRobot.ResetCutleryAttackPos(true);
}

void CatRobot::InitAttack5(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// 食材攻撃の回数初期化
		catRobot.info_.attackNum_ = ATTACK3_NUM;
	}

	// 攻撃2の座標決め
	catRobot.ResetCutleryAttackPos(false);
}

void CatRobot::InitAttackEnd(CatRobot& catRobot)
{
}

void CatRobot::UpdateAttackSelect(CatRobot& catRobot)
{
	catRobot.info_.attackNumAll_--;

	int rand = GetRand(ATTACK_RAND_NUM);
	// 0～2にする
	rand %= 6;

	catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_1);
	return;

	switch (rand)
	{
	case 0:
	case 1:
		// 攻撃1へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_1);
		break;

	case 2:
		// 攻撃2へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_2);
		break;

	case 3:
		// 攻撃3へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_3);
		break;

	case 4:
		// 攻撃3へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_4);
		break;

	case 5:
		// 攻撃3へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_5);
		break;

	default:
		break;
	}
}

void CatRobot::UpdateAttack1(CatRobot& catRobot)
{
	bool isAllEnd = true;

	// 攻撃数分回す
	for (const auto& attack : catRobot.useAttack1_)
	{
		// 終了していなかったら
		if (attack->GetState() != ATTACK1_STATE_END)
		{
			// フラグを折る
			isAllEnd = false;
			break;
		}
	}

	// すべて下へ落ち切っていたら
	if (isAllEnd)
	{
		// 攻撃回数を減らす
		catRobot.info_.attackNum_--;

		// 回数が残っていたら攻撃終了しない
		if (catRobot.info_.attackNum_ > 0)
		{
			// もう一度攻撃させる
			catRobot.ChangeAttackState(catRobot.stateCtrl_.attackState_);
			return;
		}

		// 攻撃終了へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_END);
	}
}

void CatRobot::UpdateAttack2(CatRobot& catRobot)
{
	bool isAllEnd = true;

	// 攻撃数分回す
	for (const auto& attack : catRobot.plateAttack_)
	{
		// 終了していなかったら
		if (attack->GetState() != ATTACK1_STATE_END)
		{
			// フラグを折る
			isAllEnd = false;
			break;
		}
	}

	// すべて移動しきっていたら
	if (isAllEnd)
	{
		// 攻撃回数を減らす
		catRobot.info_.attackNum_--;

		// 回数が残っていたら攻撃終了しない
		if (catRobot.info_.attackNum_ > 0)
		{
			// もう一度攻撃させる
			catRobot.ChangeAttackState(catRobot.stateCtrl_.attackState_);
			return;
		}

		// 攻撃終了へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_END);
	}
}

void CatRobot::UpdateAttack3(CatRobot& catRobot)
{
	bool isAllEnd = true;

	// 攻撃数分回す
	for (const auto& attack : catRobot.plateAttack_)
	{
		// 終了していなかったら
		if (attack->GetState() != ATTACK1_STATE_END)
		{
			// フラグを折る
			isAllEnd = false;
			break;
		}
	}

	// すべて移動しきっていたら
	if (isAllEnd)
	{
		// 攻撃回数を減らす
		catRobot.info_.attackNum_--;

		// 回数が残っていたら攻撃終了しない
		if (catRobot.info_.attackNum_ > 0)
		{
			// もう一度攻撃させる
			catRobot.ChangeAttackState(catRobot.stateCtrl_.attackState_);
			return;
		}

		// 攻撃終了へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_END);
	}
}

void CatRobot::UpdateAttack4(CatRobot& catRobot)
{
	bool isAllEnd = true;

	// 攻撃数分回す
	for (const auto& attack : catRobot.cutleryAttack_)
	{
		// 終了していなかったら
		if (attack->GetState() != ATTACK1_STATE_END)
		{
			// フラグを折る
			isAllEnd = false;
			break;
		}
	}

	// すべて移動し終えていたら
	if (isAllEnd)
	{
		// 攻撃終了へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_END);
	}
}

void CatRobot::UpdateAttack5(CatRobot& catRobot)
{
	bool isAllEnd = true;

	// 攻撃数分回す
	for (const auto& attack : catRobot.cutleryAttack_)
	{
		// 終了していなかったら
		if (attack->GetState() != ATTACK1_STATE_END)
		{
			// フラグを折る
			isAllEnd = false;
			break;
		}
	}

	// すべて移動し終えていたら
	if (isAllEnd)
	{
		// 攻撃終了へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_END);
	}
}

void CatRobot::UpdateAttackEnd(CatRobot& catRobot)
{
	// 攻撃回数が残っていたら
	if (catRobot.info_.attackNumAll_ > 0)
	{
		// 攻撃選択へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_SELECT);
	}
	else
	{
		// 攻撃チャンス状態へ
		catRobot.ChangeState(CAT_ROBOT_STATE_CHANCE);
	}
}

void CatRobot::ChangeAttackState(CAT_ROBOT_ATTACK_STATE state)
{
	// 指定されたステートへ変更
	stateCtrl_.attackState_ = state;

	// nullチェック
	if (stateCtrl_.initAttackTable_[stateCtrl_.attackState_])
	{
		// 状態別初期化
		stateCtrl_.initAttackTable_[stateCtrl_.attackState_](*this);
	}
}

void CatRobot::InitChanceStart(CatRobot& catRobot)
{
	// 倒れる音
	AudioManager::GetInstance()->PlaySE(SoundID::SE_ROBOT_FALL_DOWN);

	// イージング用時間初期化
	catRobot.info_.easingTime_ = 0.0f;

	// 倒れるまでの時間初期化
	catRobot.info_.toppleTime_ = TOPPLE_TIME;

	// シェイプ変更
	MV1SetShapeRate(catRobot.render3D_->GetHandle(), 4, 1.0f);

	// 待機アニメーション再生
	catRobot.animation_->Play(static_cast<int>(CAT_ROBOT_ANIMATION::CONFUSION));
}

void CatRobot::InitChanceStun(CatRobot& catRobot)
{
	catRobot.info_.stunTime_ = STUN_TIME;
}

void CatRobot::InitChanceEnd(CatRobot& catRobot)
{
	// 起き上がり音
	AudioManager::GetInstance()->PlaySE(SoundID::SE_ROBOT_GET_UP);

	// イージング用時間初期化
	catRobot.info_.easingTime_ = 0.0f;

	// シェイプ変更
	MV1SetShapeRate(catRobot.render3D_->GetHandle(), 4, 0.0f);

	// 待機アニメーション再生
	catRobot.animation_->Play(static_cast<int>(CAT_ROBOT_ANIMATION::IDLE));
}

void CatRobot::UpdateChanceStart(CatRobot& catRobot)
{
	// 倒れるまでの時間があれば
	if (catRobot.info_.toppleTime_ > 0)
	{
		// 減らす
		catRobot.info_.toppleTime_--;
	}
	else
	{
		catRobot.info_.easingTime_++;

		if (catRobot.UpdateAngle(STUN_ANGLE))
		{
			// スタン状態へ
			catRobot.ChangeChanceState(CAT_ROBOT_CHANCE_STUN);
		}
	}
}

void CatRobot::UpdateChanceStun(CatRobot& catRobot)
{
	catRobot.info_.stunTime_--;

	if (catRobot.info_.stunTime_ <= 0 ||
		WaveManager::GetInstance().GetCurrentWave()->GetState() != WaveBase::WAVE_STATE::CAT_ROBOT)
	{
		// スタン終了状態へ
		catRobot.ChangeChanceState(CAT_ROBOT_CHANCE_END);
	}
}

void CatRobot::UpdateChanceEnd(CatRobot& catRobot)
{
	catRobot.info_.easingTime_++;
	if (catRobot.UpdateAngle({}))
	{
		// 待機状態へ
		catRobot.ChangeState(CAT_ROBOT_STATE_IDLE);
	}
}

void CatRobot::ChangeChanceState(CAT_ROBOT_CHANCE_STATE state)
{
	// 指定されたステートへ変更
	stateCtrl_.chanceState_ = state;

	// nullチェック
	if (stateCtrl_.initChanceTable_[stateCtrl_.chanceState_])
	{
		// 状態別初期化
		stateCtrl_.initChanceTable_[stateCtrl_.chanceState_](*this);
	}
}

void CatRobot::AddComponents(void)
{
	// 座標の設定
	transform_ = owner_->AddComponent<Transform>();
	transform_->pos_ = DEFAULT_POS;
	transform_->angle_ = {};
	transform_->scale_ = { 20.0f,20.0f ,20.0f };

	// 当たり判定の設定(カプセル)
	capsuleCollder_ = owner_->AddComponent<CapsuleCollider>();
	capsuleCollder_->Init();

	// カプセルの設定
	capsuleCollder_->AddCapsule(
		CAPSULE_START_OFFSET,
		CAPSULE_END_OFFSET,
		CAPSULE_RADIUS);

	// タグの設定
	capsuleCollder_->SetCollisionTag(CollisionTag::BOSS);
	capsuleCollder_->SetInverseMass(0.0f);

	// 3Dモデル設定
	render3D_ = owner_->AddComponent<Render3D>();
	render3D_->Init();
	render3D_->SetModel("Data/Model/Enemy/NekoBot/NekoBot.mv1");

	// アニメーション設定
	animation_ = owner_->AddComponent<Animation>();
	animation_->Init();
	// アニメーション登録
	animation_->AddInFbx(
		static_cast<int>(CAT_ROBOT_ANIMATION::IDLE),
		ANIM_SPEED_IDLE,
		static_cast<int>(CAT_ROBOT_ANIMATION::IDLE));
	animation_->AddInFbx(
		static_cast<int>(CAT_ROBOT_ANIMATION::CONFUSION),
		ANIM_SPEED_CONFUSION,
		static_cast<int>(CAT_ROBOT_ANIMATION::CONFUSION));

	attack1_.clear();
	plateAttack_.clear();
	cutleryAttack_.clear();

	// 攻撃2,3(お皿攻撃)個数分回す
	for (int i = 0; i < PLATE_FLYING_NUM; i++)
	{
		PlateAttack* attack = plateAttack_.emplace_back(owner_->AddComponent<PlateAttack>());
		attack->Init();
	}

	// 攻撃4,5(カトラリー攻撃)個数分回す
	for (int i = 0; i < CUTLERY_FLYING_NUM; i++)
	{
		CutleryAttack* attack = cutleryAttack_.emplace_back(owner_->AddComponent<CutleryAttack>());
		attack->Init();
	}
}

void CatRobot::InitUseAttack1(void)
{
	// 仕様決定のポインタを初期化
	useAttack1_.clear();

	// 必要な個数分あるか調べる
	Attack1Component(ATTACK1_TAG::APPLE, attack1Data_.appleNum_);
	Attack1Component(ATTACK1_TAG::PEAR, attack1Data_.pearNum_);
	Attack1Component(ATTACK1_TAG::ONION, attack1Data_.onionNum_);
	Attack1Component(ATTACK1_TAG::TOMATO, attack1Data_.tomatoNum_);
	Attack1Component(ATTACK1_TAG::PEPPER, attack1Data_.pepperNum_);
}

void CatRobot::Attack1Component(ATTACK1_TAG tag, int useNum)
{
	if (useNum <= 0) return;

	int num = 0;
	for (auto attack : attack1_)
	{
		if (attack->GetTag() == tag)
		{
			num++;
		}
	}

	// 必要な個数あれば処理を行わない
	if (num > useNum)
	{
		// 仕様決定した個数
		int emplaseNum = 0;

		for (auto attack : attack1_)
		{
			if (attack->GetTag() == tag)
			{
				useAttack1_.emplace_back(attack);
				emplaseNum++;
			}

			// 仕様決定した個数が使用したい個数分に達したら処理終了
			if (emplaseNum == useNum)break;
		}
	}
	else
	{
		num = useNum - num;

		// 足りない個数分増やす
		for (int i = 0; i < num; i++)
		{
			switch (tag)
			{
			case ATTACK1_TAG::APPLE:
			{
				Attack1* attack = attack1_.emplace_back(owner_->AddComponent<Attack1Apple>());
				attack->Init();
			}
			break;

			case ATTACK1_TAG::PEAR:
			{
				Attack1* attack = attack1_.emplace_back(owner_->AddComponent<Attack1Pear>());
				attack->Init();
			}
			break;

			case ATTACK1_TAG::ONION:
			{
				Attack1* attack = attack1_.emplace_back(owner_->AddComponent<Attack1Onion>());
				attack->Init();
			}
			break;

			case ATTACK1_TAG::TOMATO:
			{
				Attack1* attack = attack1_.emplace_back(owner_->AddComponent<Attack1Tomato>());
				attack->Init();
			}
			break;

			case ATTACK1_TAG::PEPPER:
			{
				Attack1* attack = attack1_.emplace_back(owner_->AddComponent<Attack1Pepper>());
				attack->Init();
			}
			break;

			case ATTACK1_TAG::MAX:
				break;
			default:
				break;
			}
		}

		// 上記で足りない分を増やして数はピッタリなはずなため
		// 対応するタグを全て仕様決定に入れる
		for (auto attack : attack1_)
		{
			if (attack->GetTag() == tag)
			{
				useAttack1_.emplace_back(attack);
			}
		}
	}
}

void CatRobot::UpdateInvincible(void)
{
	// 無敵時間を減らす
	if (info_.invincibleTime_ > 0)
	{
		--info_.invincibleTime_;
		if (info_.invincibleTime_ % INVINCIBLE_TIME > (INVINCIBLE_TIME / 2 - 1))
		{
			MV1SetMaterialDifColor(render3D_->GetHandle(), 2, COLOR_DIF_BLINK);

		}
		else
		{
			MV1SetMaterialDifColor(render3D_->GetHandle(), 2, COLOR_DIF_DEFAULT);
		}
	}
}

void CatRobot::Move(void)
{
	// 移動速度が0以下であれば処理を行わない
	if (info_.moveSpeed_ <= 0.0f)return;

	// 方向×スピードで移動量を作って、座標に足して移動
	transform_->pos_ =
		VAdd(transform_->pos_,
			VScale(info_.moveDir_, info_.moveSpeed_));
}

void CatRobot::GetDirectionToPlayer(bool isRetreat)
{
	// 相手へのベクトルを計算
	VECTOR vec = VSub(playerTransform_->pos_, transform_->pos_);

	// ベクトルの正規化で単位ベクトル(方向)を取得する
	float length = sqrtf(vec.x * vec.x + vec.z * vec.z);

	if (length < 0.01f)
	{
		// プレイヤーと位置がほぼ同じだった場合、
		// 無理やり移動するように向きの情報を入れる
		info_.moveDir_.x = 1.0f;
		info_.moveDir_.z = 0.0f;
		return;
	}

	// XZ面の方向を算出
	info_.moveDir_.x = vec.x / length;
	info_.moveDir_.z = vec.z / length;

	// 後退方向の指示があれば
	if (isRetreat)
	{
		// 反転させる
		info_.moveDir_.x *= -1.0f;
		info_.moveDir_.z *= -1.0f;
	}
}

void CatRobot::ResetAttack1Pos(void)
{
	// 使う食材がなければ処理しない
	if (useAttack1_.empty()) return;

	// ランダムで待機時間を決める
	int rand = GetRand(attack1Data_.idleTimeMax_);
	// 最小待機時間より小さければ最小待機時間にする
	if (rand < attack1Data_.idleTimeMin_)
	{
		rand = attack1Data_.idleTimeMin_;
	}
	// 一つだけ、プレイヤーの頭上に設定
	useAttack1_.front()->
		StartAttack({ playerTransform_->pos_.x,0.0f,playerTransform_->pos_.z }, rand, attack1Data_.moveSpeed_);

	// ランダム座標
	int randX, randZ = 0;
	VECTOR pos = {};

	// 攻撃数分回す
	for (int i = 1; i < useAttack1_.size(); i++)
	{
		for (int tryNum = 0; tryNum < ATTACK1_TRY_MAX; tryNum++)
		{
			// ランダムで待機時間を決める
			rand = GetRand(attack1Data_.idleTimeMax_);
			// 最小待機時間より小さければ最小待機時間にする
			if (rand < attack1Data_.idleTimeMin_)
			{
				rand = attack1Data_.idleTimeMin_;
			}

			// ランダムで座標を決める
			randX = GetRand(ATTACK1_RANGE);
			randZ = GetRand(ATTACK1_RANGE);
			randX -= ATTACK1_RANGE / 2;
			randZ -= ATTACK1_RANGE / 2;

			pos = { static_cast<float>(randX),0.0f,static_cast<float>(randZ) };

			// 判定に自分が含まれないよう-1
			if (IsFarEnough(pos, Attack1::ATTACK1_RADIUS, i))
			{
				// 座標を設定
				useAttack1_[i]->StartAttack(pos, rand, attack1Data_.moveSpeed_);
				break;
			}

			// 10回しても重なっていたらあきらめる
			if (tryNum >= ATTACK1_TRY_MAX - 1)
			{
				// 座標を設定
				useAttack1_[i]->StartAttack(pos, rand, attack1Data_.moveSpeed_);
			}
		}
	}
}

bool CatRobot::IsFarEnough(VECTOR pos, float rad, int i)
{
	VECTOR vec = {};
	for (int j = 0; j < i; j++)
	{
		vec = VSub(useAttack1_[j]->GetTransform()->pos_, pos);
		// 距離を求める
		float distance = VSize(vec);
		// それぞれの半径の和
		float radius = rad + rad;

		// 当たっていたらfalseを返す
		if (distance < radius)return false;
	}

	// 当たっていないためtrueを返す
	return true;
}

void CatRobot::ResetPlateAttackPos(bool leftRight)
{
	// 左右指定で向きを出す
	VECTOR dir = SelectAttackDir(leftRight);
	VECTOR pos = { 0.0f,PLATE_POS_Y,0.0f };

	// 円柱の直径
	float diameter = PlateAttack::PLATE_RADIUS * 2;

	// 攻撃数分回す
	for (int i = 0; i < plateAttack_.size(); i++)
	{
		// 左右移動なため
		if (dir.x != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.x = PLATE_MOVE_DISTANCE * -dir.x;
			// 重ならないように配置
			pos.z = PLATE_MOVE_DISTANCE - ((i + 1) * diameter);
		}
		// 上下移動なため
		else if (dir.z != 0.0f)
		{
			// 重ならないように配置
			pos.x = PLATE_MOVE_DISTANCE - ((i + 1) * diameter);
			// 移動方向の反対側に配置
			pos.z = PLATE_MOVE_DISTANCE * -dir.z;
		}

		// 座標を設定
		plateAttack_[i]->StartAttack(pos, dir, PLATE_MOVE_DISTANCE, PLATE_IDLE_COUNT * i + PLATE_IDLE);
	}

	// 攻撃開始される座標を保存しておく(攻撃の中心)
	if (leftRight)
	{
		pos.z = 0.0f;
	}
	else
	{
		pos.x = 0.0f;
	}
	info_.plateCutleryAttackPos_ = pos;
}

VECTOR CatRobot::SelectAttackDir(bool leftRight)
{
	// ランダム用
	int rand = GetRand(ATTACK_RAND_NUM);
	// 0か1にする
	rand %= 2;

	VECTOR dir = {};

	// 左右指定であれば
	if (leftRight)
	{
		// X軸に向きを入れる
		if (rand <= 0)
		{
			dir.x = -1.0f;
		}
		else
		{
			dir.x = 1.0f;
		}
	}
	// 上下指定であれば
	else
	{
		// Z軸に向きを入れる
		if (rand <= 0)
		{
			dir.z = -1.0f;
		}
		else
		{
			dir.z = 1.0f;
		}
	}

	return dir;
}

void CatRobot::ResetCutleryAttackPos(bool leftRight)
{
	// 左右指定で向きを出す
	VECTOR dir = SelectAttackDir(leftRight);
	VECTOR pos = { 0.0f,CUTLERY_POS_Y,0.0f };

	// 攻撃数分回す
	for (int i = 0; i < cutleryAttack_.size(); i++)
	{
		// 左右移動なため
		if (dir.x != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.x = PLATE_MOVE_DISTANCE * -dir.x;
		}
		// 上下移動なため
		else if (dir.z != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.z = PLATE_MOVE_DISTANCE * -dir.z;
		}

		// 座標を設定
		cutleryAttack_[i]->StartAttack(pos, dir, CUTLERY_MOVE_DISTANCE, CUTLERY_IDLE_COUNT * i + CUTLERY_IDLE);
	}

	// 攻撃開始される座標を保存しておく(攻撃の中心)
	if (leftRight)
	{
		pos.z = 0.0f;
	}
	else
	{
		pos.x = 0.0f;
	}
	info_.plateCutleryAttackPos_ = pos;
}

void CatRobot::SetDamage(void)
{
	// 無敵時間があればダメージを与えない
	if (info_.invincibleTime_ > 0)return;

	// HPにダメージを与える
	--info_.hp_;

	// HPが0以下になったら
	if (info_.hp_ <= 0)
	{
		// 0初期化しておく
		info_.hp_ = 0;

		// 死亡状態へ
		ChangeState(CAT_ROBOT_STATE_DEAD);
	}
	else
	{
		// 被ダメージ音
		AudioManager::GetInstance()->PlaySE(SoundID::SE_ROBOT_DAMAGE);

		// 無敵時間を設ける
		info_.invincibleTime_ = INVINCIBLE_TIME;
	}
}

bool CatRobot::UpdateAngle(VECTOR targetAngle)
{
	// 角度補間をかける
	transform_->angle_.x = ExpIn(
		info_.easingTime_,
		EASING_MAX_TIME,
		transform_->angle_.x,
		targetAngle.x);

	// 角度補間をかける
	transform_->angle_.y = ExpIn(
		info_.easingTime_,
		EASING_MAX_TIME,
		transform_->angle_.y,
		targetAngle.y);

	// 角度補間をかける
	transform_->angle_.z = ExpIn(
		info_.easingTime_,
		EASING_MAX_TIME,
		transform_->angle_.z,
		targetAngle.z);

	// カメラの回転行列を作成
	MATRIX mat = MGetIdent();
	mat = MMult(mat, MGetRotX(transform_->angle_.x));
	mat = MMult(mat, MGetRotY(transform_->angle_.y));
	// 回転させた相対座標
	VECTOR LocalRotPosUp = VTransform(VGet(0.0f, 2000.0f, 0.0f), mat);
	VECTOR LocalRotPosDown = VTransform(VGet(0.0f, 500.0f, 0.0f), mat);
	capsuleCollder_->SetStartOffset(LocalRotPosUp);
	capsuleCollder_->SetEndOffset(LocalRotPosDown);

	VECTOR sub = VSub(transform_->angle_, targetAngle);

	if (fabs(sub.x) < ANGLE_EPSILON &&
		fabs(sub.y) < ANGLE_EPSILON &&
		fabs(sub.z) < ANGLE_EPSILON)
	{
		return true;
	}

	return false;
}

void CatRobot::OnCollision(Collider* other)
{
	// 衝突したオブジェクトをタグごとに判別
	switch (other->GetCollisionTag())
	{
	case CollisionTag::PLAYER:
		break;

	case CollisionTag::PLAYER_ATTACK:
	case CollisionTag::PLAYER_STRONG_ATTACK:
		// スタン状態だったらダメージを与える
		if (stateCtrl_.state_ == CAT_ROBOT_STATE_CHANCE &&
			stateCtrl_.chanceState_ == CAT_ROBOT_CHANCE_STUN)
		{
			// ダメージを与える
			SetDamage();

			// 衝突した座標にエフェクトを再生
			EffectResManager::GetInstance()->PlayEffect(
				1.0f,
				{},
				other->GetCollisionInfo().point,
				EffectResManager::TYPE::ATTACK_ROBO);
		}

		break;

	default:
		break;
	}
}
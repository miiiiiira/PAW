#include "../../Object.h"
#include "../../Camera/CameraUtility.h"
#include "../../Component/Graphics/Render3D.h"
#include "../../Component/Animation/Animation.h"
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
#include "../../../Input/InputManager.h"
#include "../../../System/Fader/Fader.h"

#include "CatRobot.h"

namespace
{
	// 座標設定
	constexpr VECTOR DEFAULT_POS = { 0.0f,-1500.0f,3000.0f };

	// カプセル設定
	constexpr VECTOR CAPSULE_START_OFFSET = { 0.0f,2000.0f,0.0f };
	constexpr VECTOR CAPSULE_END_OFFSET = { 0.0f,500.0f,0.0f };
	constexpr float CAPSULE_RADIUS = 600.0f;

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
	constexpr int PLATE_FLYING_NUM = 4;				// 個数
	constexpr int PLATE_FLYING_NUM_L = 8;			// L字型個数
	constexpr float PLATE_MOVE_DISTANCE = 2000.0f;	// 攻撃距離
	// 攻撃4,5の（カトラリー攻撃）
	constexpr float CUTLERY_MOVE_DISTANCE = 2000.0f;	// 攻撃距離

	// ダメージ時のリアクション設定
	constexpr COLOR_F COLOR_DIF_DEFAULT = { 1.0f, 1.0f, 1.0f, 1.0f };	// 標準の拡散光色
	constexpr COLOR_F COLOR_DIF_BLINK = { 1.0f, 0.2f, 0.2f, 1.0f };		// ダメージ時の拡散光色

	// プレイヤー攻撃チャンス時設定
	constexpr int TOPPLE_TIME = 60;				// 倒れるまでの時間
	constexpr int STUN_TIME = 300;				// 時間
	constexpr VECTOR STUN_ANGLE = { -35.0f * DX_PI_F / 180.0f,-20.0f * DX_PI_F / 180.0f,0.0f };	// 角度
	constexpr float EASING_MAX_TIME = 60;		// 開始値から最終値になるまでの時間
	constexpr VECTOR STUN_CAMERA_ANGLE = { 20.0f * DX_PI_F / 180.0f,0.0f,0.0f };	// カメラ角度
	constexpr int STUN_CAMERA_COUNT = 20;	// カメラ終了までの時間

	// ランダム用数
	constexpr int ATTACK_RAND_NUM = 10000;

	// 攻撃画像座標
	constexpr int ATTACK_CHANCE_SIZE_X = 650;
	constexpr int ATTACK_CHANCE_SIZE_Y = 96;
	constexpr int ATTACK_CHANCE_POS_X = Application::SCREEN_SIZE_X / 2;
	constexpr int ATTACK_CHANCE_POS_Y = Application::SCREEN_SIZE_Y / 2 - ATTACK_CHANCE_SIZE_Y;
	constexpr double ATTACK_CHANCE_EXRATE = 0.6;
	constexpr int ATTACK_CHANCE_POS_X_2 = Application::SCREEN_SIZE_X - static_cast<int>(ATTACK_CHANCE_SIZE_X * ATTACK_CHANCE_EXRATE) / 2;
	constexpr int ATTACK_CHANCE_POS_Y_2 = static_cast<int>(60 * ATTACK_CHANCE_EXRATE) + ATTACK_CHANCE_SIZE_Y;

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

	// アルファ値
	constexpr int ALPHA_MAX = 255;
	constexpr int ALPHA_STEP = 3;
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
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_6] = InitAttack6;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_7] = InitAttack7;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_8] = InitAttack8;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_9] = InitAttack9;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_10] = InitAttack10;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_11] = InitAttack11;
	stateCtrl_.initAttackTable_[CAT_ROBOT_ATTACK_END] = InitAttackEnd;
	// 更新関数
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_SELECT] = UpdateAttackSelect;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_1] = UpdateAttack1;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_2] = UpdateAttack2;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_3] = UpdateAttack3;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_4] = UpdateAttack4;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_5] = UpdateAttack5;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_6] = UpdateAttack6;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_7] = UpdateAttack7;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_8] = UpdateAttack8;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_9] = UpdateAttack9;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_10] = UpdateAttack10;
	stateCtrl_.updateAttackTable_[CAT_ROBOT_ATTACK_11] = UpdateAttack11;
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
	DeleteGraph(uiInfo_.catRobotTextImage_);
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

	// アルファ値を更新
	UpdateAlpha();
}

void CatRobot::Draw2D(void)
{
	// イベントシーン時は描画を行わない
	auto currentWave = WaveManager::GetInstance().GetCurrentWave();
	if (currentWave != nullptr)
	{
		if (currentWave->GetState() == WaveBase::WAVE_STATE::EVENT ||
			currentWave->GetState() == WaveBase::WAVE_STATE::CLEARED)return;
	}

	// フェードがされていたら描画を行わない
	if (Fader::GetInstance()->GetState() != Fader::STATE::NONE)return;

	// HP描画
	DrawHP();

	// 攻撃チャンス
	DrawAttackChance();
}

void CatRobot::SetCatRobotData(void)
{
	// 現在のウェーブタグを取得
	WAVE_TAG nowWaveTag = WaveManager::GetInstance().GetNowWaveTag();

	// 攻撃データを取得
	auto attackData = CatRobotAttackTable::Table.find(nowWaveTag);

	// データの中身が無ければ処理を行わない
	if (attackData == CatRobotAttackTable::Table.end())return;

	// 仕様決定のポインタを初期化
	useAttack1_.clear();
	useCutleryAttack_.clear();

	// 攻撃1の情報を取得
	if (attackData->second.probabilityAttack1_ > 0.0f)
	{
		attack1Data_ = Attack1Table::Table.find(nowWaveTag)->second;

		// 攻撃1の初期化処理
		InitUseAttack1();
	}

	// 攻撃2の情報を取得
	if (attackData->second.probabilityAttack2_ > 0.0f)
	{
		attack2Data_ = Attack2Table::Table.find(nowWaveTag)->second;
	}

	// 攻撃3の情報を取得
	if (attackData->second.probabilityAttack3_ > 0.0f)
	{
		attack3Data_ = Attack3Table::Table.find(nowWaveTag)->second;
	}

	// 攻撃4の情報を取得
	if (attackData->second.probabilityAttack4_ > 0.0f)
	{
		attack4Data_ = Attack4Table::Table.find(nowWaveTag)->second;
		// 攻撃4の初期化処理
		ComponentAttack4();
	}

	// 攻撃5の情報を取得
	if (attackData->second.probabilityAttack5_ > 0.0f)
	{
		attack5Data_ = Attack5Table::Table.find(nowWaveTag)->second;
		// 攻撃5の初期化処理
		ComponentAttack5();
	}

	// 攻撃6の情報を取得
	if (attackData->second.probabilityAttack6_ > 0.0f)
	{
		attack6Data_ = Attack6Table::Table.find(nowWaveTag)->second;
	}

	// 攻撃7の情報を取得
	if (attackData->second.probabilityAttack7_ > 0.0f)
	{
		attack7Data_ = Attack7Table::Table.find(nowWaveTag)->second;
	}

	// 攻撃8の情報を取得
	if (attackData->second.probabilityAttack8_ > 0.0f)
	{
		attack8Data_ = Attack8Table::Table.find(nowWaveTag)->second;
	}

	// 攻撃9の情報を取得
	if (attackData->second.probabilityAttack9_ > 0.0f)
	{
		attack9Data_ = Attack9Table::Table.find(nowWaveTag)->second;
	}

	// 攻撃10の情報を取得
	if (attackData->second.probabilityAttack10_ > 0.0f)
	{
		attack10Data_ = Attack10Table::Table.find(nowWaveTag)->second;
		// 攻撃10の初期化処理
		ComponentAttack10();
	}

	// 攻撃11の情報を取得
	if (attackData->second.probabilityAttack11_ > 0.0f)
	{
		attack11Data_ = Attack11Table::Table.find(nowWaveTag)->second;
		// 攻撃11の初期化処理
		ComponentAttack11();
	}
}

void CatRobot::ResetParam(void)
{
	WAVE_TAG nowWaveTag = WaveManager::GetInstance().GetNowWaveTag();

	switch (nowWaveTag)
	{
	case WAVE_TAG::NONE:
		break;

	case WAVE_TAG::WAVE_FIRST_EVENT:
		break;

	case WAVE_TAG::WAVE_1:
		// HP初期化
		info_.hp_ = DEFAULT_HP;
		break;

	case WAVE_TAG::WAVE_2:
		// HP初期化
		info_.hp_ = WAVE_1_HP;
		break;

	case WAVE_TAG::WAVE_3:
		// HP初期化
		info_.hp_ = WAVE_2_HP;
		break;

	case WAVE_TAG::WAVE_4:
		// HP初期化
		info_.hp_ = WAVE_3_HP;
		break;

	case WAVE_TAG::WAVE_EVENT:
		info_.hp_ = 0;
		break;

	case WAVE_TAG::MAX:
		break;

	default:
		break;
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
	// 倒れるまで何回攻撃を行うかを取得
	catRobot.info_.attackNumAll_ =
		CatRobotAttackTable::Table.find(WaveManager::GetInstance().GetNowWaveTag())->second.attackNum_;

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
#ifdef _DEBUG
	if (InputManager::GetInstance()->IsTrgDown(KEY_INPUT_K))
	{
		// 終了処理
		catRobot.FinishOneAttack();

		return;
	}
#endif // _DEBUG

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
	// 攻撃開始音
	AudioManager::GetInstance()->PlaySE(SoundID::SE_ROBOT_ATTACK_START);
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
		// お皿攻撃の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack2Data_.attackNum_;
	}

	// 攻撃2の座標決め
	catRobot.ResetPlateAttackPos(true, false);
}

void CatRobot::InitAttack3(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// お皿攻撃の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack3Data_.attackNum_;
	}

	// 攻撃2の座標決め
	catRobot.ResetPlateAttackPos(false, false);
}

void CatRobot::InitAttack4(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// カトラリー攻撃の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack4Data_.attackNum_;
	}

	// 使用本数初期化
	catRobot.CutleryInit(catRobot.attack4Data_.cutleryNum_);

	// 攻撃2の座標決め
	catRobot.ResetCutleryAttackPos(true);
}

void CatRobot::InitAttack5(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// カトラリー攻撃の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack5Data_.attackNum_;
	}

	// 使用本数初期化
	catRobot.CutleryInit(catRobot.attack5Data_.cutleryNum_);

	// 攻撃2の座標決め
	catRobot.ResetCutleryAttackPos(false);
}

void CatRobot::InitAttack6(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// お皿攻撃（ランダム）の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack6Data_.attackNum_;
	}

	// 攻撃2の座標決め
	catRobot.ResetPlateAttackPos(true, true);
}

void CatRobot::InitAttack7(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// お皿攻撃（ランダム）攻撃の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack7Data_.attackNum_;
	}

	// 攻撃2の座標決め
	catRobot.ResetPlateAttackPos(false, true);
}

void CatRobot::InitAttack8(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// お皿攻撃の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack8Data_.attackNum_;
	}

	// 攻撃8の座標決め
	catRobot.ResetPlateAttackLShapePos(true);
}

void CatRobot::InitAttack9(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// お皿攻撃の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack9Data_.attackNum_;
	}

	// 攻撃9の座標決め
	catRobot.ResetPlateAttackLShapePos(false);
}

void CatRobot::InitAttack10(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// お皿攻撃の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack10Data_.attackNum_;
	}

	// 使用本数初期化
	catRobot.CutleryInit(catRobot.attack10Data_.cutleryNum_);

	// 攻撃9の座標決め
	catRobot.ResetCutleryAttackLShapePos(true);
}

void CatRobot::InitAttack11(CatRobot& catRobot)
{
	// 0より大きければ初期化を行わない
	if (catRobot.info_.attackNum_ <= 0)
	{
		// お皿攻撃の回数初期化
		catRobot.info_.attackNum_ = catRobot.attack11Data_.attackNum_;
	}

	// 使用本数初期化
	catRobot.CutleryInit(catRobot.attack11Data_.cutleryNum_);

	// 攻撃9の座標決め
	catRobot.ResetCutleryAttackLShapePos(false);
}

void CatRobot::InitAttackEnd(CatRobot& catRobot)
{
}

void CatRobot::UpdateAttackSelect(CatRobot& catRobot)
{
	// 倒れるまでの攻撃回数を減らす
	catRobot.info_.attackNumAll_--;

	// 攻撃データを取得
	auto attackData = CatRobotAttackTable::Table.find(WaveManager::GetInstance().GetNowWaveTag());
	// テーブルで設定された比率ごとに決定割合を設定
	int probabilityAttack1 = static_cast<int>(ATTACK_RAND_NUM * attackData->second.probabilityAttack1_);
	int probabilityAttack2 = static_cast<int>(probabilityAttack1 + ATTACK_RAND_NUM * attackData->second.probabilityAttack2_);
	int probabilityAttack3 = static_cast<int>(probabilityAttack2 + ATTACK_RAND_NUM * attackData->second.probabilityAttack3_);
	int probabilityAttack4 = static_cast<int>(probabilityAttack3 + ATTACK_RAND_NUM * attackData->second.probabilityAttack4_);
	int probabilityAttack5 = static_cast<int>(probabilityAttack4 + ATTACK_RAND_NUM * attackData->second.probabilityAttack5_);
	int probabilityAttack6 = static_cast<int>(probabilityAttack5 + ATTACK_RAND_NUM * attackData->second.probabilityAttack6_);
	int probabilityAttack7 = static_cast<int>(probabilityAttack6 + ATTACK_RAND_NUM * attackData->second.probabilityAttack7_);
	int probabilityAttack8 = static_cast<int>(probabilityAttack7 + ATTACK_RAND_NUM * attackData->second.probabilityAttack8_);
	int probabilityAttack9 = static_cast<int>(probabilityAttack8 + ATTACK_RAND_NUM * attackData->second.probabilityAttack9_);
	int probabilityAttack10 = static_cast<int>(probabilityAttack9 + ATTACK_RAND_NUM * attackData->second.probabilityAttack10_);
	int probabilityAttack11 = static_cast<int>(probabilityAttack10 + ATTACK_RAND_NUM * attackData->second.probabilityAttack11_);

	// ランダムな数を取得
	int rand = GetRand(ATTACK_RAND_NUM - 1);

	// 割合によってそれぞれの攻撃へ遷移させる
	if (rand < probabilityAttack1)
	{
		// 攻撃1へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_1);
	}
	else if (rand < probabilityAttack2)
	{
		// 攻撃2へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_2);
	}
	else if (rand < probabilityAttack3)
	{
		// 攻撃3へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_3);
	}
	else if (rand < probabilityAttack4)
	{
		// 攻撃4へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_4);
	}
	else if (rand < probabilityAttack5)
	{
		// 攻撃5へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_5);
	}
	else if (rand < probabilityAttack6)
	{
		// 攻撃6へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_6);
	}
	else if (rand < probabilityAttack7)
	{
		// 攻撃7へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_7);
	}
	else if (rand < probabilityAttack8)
	{
		// 攻撃8へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_8);
	}
	else if (rand < probabilityAttack9)
	{
		// 攻撃9へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_9);
	}
	else if (rand < probabilityAttack10)
	{
		// 攻撃10へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_10);
	}
	else if (rand < probabilityAttack11)
	{
		// 攻撃11へ
		catRobot.ChangeAttackState(CAT_ROBOT_ATTACK_11);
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
		// 終了処理
		catRobot.FinishOneAttack();
	}
}

void CatRobot::UpdateAttack2(CatRobot& catRobot)
{
	// 更新処理
	catRobot.UpdatePlateAttack();
}

void CatRobot::UpdateAttack3(CatRobot& catRobot)
{
	// 更新処理
	catRobot.UpdatePlateAttack();
}

void CatRobot::UpdateAttack4(CatRobot& catRobot)
{
	// 更新処理
	catRobot.UpdateCutleryAttack();
}

void CatRobot::UpdateAttack5(CatRobot& catRobot)
{
	// 更新処理
	catRobot.UpdateCutleryAttack();
}

void CatRobot::UpdateAttack6(CatRobot& catRobot)
{
	// 更新処理
	catRobot.UpdatePlateAttack();
}

void CatRobot::UpdateAttack7(CatRobot& catRobot)
{
	// 更新処理
	catRobot.UpdatePlateAttack();
}

void CatRobot::UpdateAttack8(CatRobot& catRobot)
{
	// 更新処理
	catRobot.UpdatePlateAttack();
}

void CatRobot::UpdateAttack9(CatRobot& catRobot)
{
	// 更新処理
	catRobot.UpdatePlateAttack();
}

void CatRobot::UpdateAttack10(CatRobot& catRobot)
{
	// 更新処理
	catRobot.UpdateCutleryAttack();
}

void CatRobot::UpdateAttack11(CatRobot& catRobot)
{
	// 更新処理
	catRobot.UpdateCutleryAttack();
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

	// 補間の開始角度を保存
	catRobot.info_.startAngle_ = catRobot.transform_->angle_;

	// シェイプ変更
	MV1SetShapeRate(catRobot.render3D_->GetHandle(), 4, 1.0f);

	// 待機アニメーション再生
	catRobot.animation_->Play(static_cast<int>(CAT_ROBOT_ANIMATION::CONFUSION));

	if (WaveManager::GetInstance().GetCurrentWave()->GetWaveTag() == WAVE_TAG::WAVE_1)
	{
		// カメラのモード変更
		CameraUtility::ChangeCameraMode(Camera::MODE::CATROBOT, {}, STUN_CAMERA_ANGLE);
	}
}

void CatRobot::InitChanceStun(CatRobot& catRobot)
{
	// スタンエフェクトを再生
	EffectResManager::GetInstance()->PlayEffect(
		2.0f,
		{},
		{ 360,0,1450 },
		EffectResManager::TYPE::DOWN_DUST_CLOUD);

	// スタン時間設定
	catRobot.info_.stunTime_ = STUN_TIME;

	// カメラ終了時間設定
	catRobot.info_.stunCameraEndCount_ = STUN_CAMERA_COUNT;
}

void CatRobot::InitChanceEnd(CatRobot& catRobot)
{
	// 起き上がり音
	AudioManager::GetInstance()->PlaySE(SoundID::SE_ROBOT_GET_UP);

	// イージング用時間初期化
	catRobot.info_.easingTime_ = 0.0f;

	// 補間の開始角度を保存
	catRobot.info_.startAngle_ = catRobot.transform_->angle_;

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
	// カメラ終了カウントがあれば
	if (catRobot.info_.stunCameraEndCount_ > 0)
	{
		// カウントを減らす
		catRobot.info_.stunCameraEndCount_--;
		if (catRobot.info_.stunCameraEndCount_ <= 0)
		{
			catRobot.info_.stunCameraEndCount_ = 0;
			// カメラのモード変更
			CameraUtility::ChangeCameraMode(Camera::MODE::FOLLOW);
		}
	}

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
	if (catRobot.UpdateAngle({}, true))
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
	for (int i = 0; i < PLATE_FLYING_NUM_L; i++)
	{
		PlateAttack* attack = plateAttack_.emplace_back(owner_->AddComponent<PlateAttack>());
		attack->Init();
	}
}

void CatRobot::InitUseAttack1(void)
{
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

void CatRobot::ComponentAttack4(void)
{
	CutleryComponent(attack4Data_.cutleryNum_);
}

void CatRobot::ComponentAttack5(void)
{
	CutleryComponent(attack5Data_.cutleryNum_);
}

void CatRobot::ComponentAttack10(void)
{
	CutleryComponent(attack10Data_.cutleryNum_);
}

void CatRobot::ComponentAttack11(void)
{
	CutleryComponent(attack11Data_.cutleryNum_);
}

void CatRobot::CutleryComponent(int useNum)
{
	if (useNum <= 0) return;
	if (cutleryAttack_.size() < useNum)
	{
		int num = useNum - static_cast<int>(cutleryAttack_.size());

		// 足りない個数分増やす
		for (int i = 0; i < num; i++)
		{
			CutleryAttack* attack = cutleryAttack_.emplace_back(owner_->AddComponent<CutleryAttack>());
			attack->Init();
		}
	}
}

void CatRobot::CutleryInit(int useNum)
{
	useCutleryAttack_.clear();
	// 必要な個数分入れる
	for (int i = 0; i < useNum && i < static_cast<int>(cutleryAttack_.size()); i++)
	{
		useCutleryAttack_.emplace_back(cutleryAttack_[i]);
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

void CatRobot::UpdateAlpha(void)
{
	// スタン中であればアルファ値を増やす
	if (stateCtrl_.state_ == CAT_ROBOT_STATE_CHANCE &&
		(stateCtrl_.chanceState_ == CAT_ROBOT_CHANCE_START ||
			stateCtrl_.chanceState_ == CAT_ROBOT_CHANCE_STUN))
	{
		if (uiInfo_.alpha_ < ALPHA_MAX)
		{
			uiInfo_.alpha_ += ALPHA_STEP;
			// 最大値を超えないようにする
			if (uiInfo_.alpha_ > ALPHA_MAX)
			{
				uiInfo_.alpha_ = ALPHA_MAX;
			}
		}
	}
	else
	{
		if (uiInfo_.alpha_ > 0)
		{
			uiInfo_.alpha_ -= ALPHA_STEP;
			// 最大値を超えないようにする
			if (uiInfo_.alpha_ < 0)
			{
				uiInfo_.alpha_ = 0;
			}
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

	// それぞれの半径の和
	float radius = rad + rad;

	for (int j = 0; j < i; j++)
	{
		vec = VSub(useAttack1_[j]->GetTransform()->pos_, pos);
		// 円で判定するため高さは無視する
		vec.y = 0.0f;

		// 重なっていたらfalseを返す
		if (VSize(vec) < radius) return false;
	}

	// 当たっていないためtrueを返す
	return true;
}

void CatRobot::UpdatePlateAttack(void)
{
	bool isAllEnd = true;

	// 攻撃数分回す
	for (auto attack : plateAttack_)
	{
		// 終了していなかったら
		if (attack->GetState() != PLATE_ATTACK_STATE_END)
		{
			// フラグを折る
			isAllEnd = false;
			break;
		}
	}

	// すべて移動しきっていたら
	if (isAllEnd)
	{
		// 終了処理
		FinishOneAttack();
	}
}

void CatRobot::ResetPlateAttackPos(bool leftRight, bool random)
{
	// 使用する個数を設定
	info_.usePlateNum_ = PLATE_FLYING_NUM;

	// 左右指定で向きを出す
	VECTOR dir = SelectAttackDir(leftRight);
	VECTOR pos = {};

	// 円柱の直径
	float diameter = PlateAttack::PLATE_RADIUS * 2;

	int idleTime = 0;
	float moveSpeed = 0;

	// 攻撃数分回す
	for (int i = 0; i < info_.usePlateNum_; i++)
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

		if (random)
		{
			idleTime = RandomPlateIdleTime(leftRight);
			moveSpeed = RandomPlateMoveSpeed(leftRight);
		}
		else
		{
			idleTime = FixsedPlateIdleTime(leftRight, i);
			moveSpeed = FixsedPlateMoveSpeed(leftRight);
		}

		// 座標を設定
		plateAttack_[i]->StartAttack(
			pos,
			dir,
			PLATE_MOVE_DISTANCE,
			idleTime,
			moveSpeed);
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

int CatRobot::FixsedPlateIdleTime(bool leftRight, int num)
{
	int idleTime = 0;
	if (leftRight)
	{
		idleTime = attack2Data_.idleTime_ * num;
		idleTime += attack2Data_.idleTimeFirst_;
	}
	else
	{
		idleTime = attack3Data_.idleTime_ * num;
		idleTime += attack3Data_.idleTimeFirst_;
	}

	return idleTime;
}

float CatRobot::FixsedPlateMoveSpeed(bool leftRight)
{
	float moveSpeed = 0;
	if (leftRight)
	{
		moveSpeed = attack2Data_.moveSpeed_;
	}
	else
	{
		moveSpeed = attack3Data_.moveSpeed_;
	}

	return moveSpeed;
}

int CatRobot::RandomPlateIdleTime(bool leftRight)
{
	int idleTimeRandom = 0;
	if (leftRight)
	{
		idleTimeRandom = attack6Data_.idleTimeMin_ + GetRand(attack6Data_.idleTimeMax_ - attack6Data_.idleTimeMin_);
	}
	else
	{
		idleTimeRandom = attack7Data_.idleTimeMin_ + GetRand(attack7Data_.idleTimeMax_ - attack7Data_.idleTimeMin_);
	}

	return idleTimeRandom;
}

float CatRobot::RandomPlateMoveSpeed(bool leftRight)
{
	float moveSpeed = 0;
	if (leftRight)
	{
		moveSpeed = attack6Data_.moveSpeed_;
	}
	else
	{
		moveSpeed = attack7Data_.moveSpeed_;
	}

	return moveSpeed;
}

void CatRobot::ResetPlateAttackLShapePos(bool plusMines)
{
	// 使用する個数を設定
	info_.usePlateNum_ = PLATE_FLYING_NUM_L;

	// 左右指定で向きを出す
	VECTOR dirA = SelectAttackDir(plusMines);
	VECTOR dirB = {};
	if (plusMines)
	{
		// dirAの反転させた向きを出す
		dirB = { dirA.z,dirA.y,dirA.x };
	}
	else
	{
		// dirAの反転させた向きを出す
		dirB = { -dirA.z,dirA.y,-dirA.x };
	}

	VECTOR pos = {};
	int index = 0;

	// 円柱の直径
	float diameter = PlateAttack::PLATE_RADIUS * 2;

	// 攻撃数分回す
	for (int i = 0; i < info_.usePlateNum_ / 2; i++)
	{
		// 左右移動なため
		if (dirA.x != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.x = PLATE_MOVE_DISTANCE * -dirA.x;
			// 重ならないように配置
			pos.z = PLATE_MOVE_DISTANCE - ((i + 1) * diameter);

			if (dirA.x > 0.0f)
			{
				index = i;
			}
			else
			{
				index = PLATE_FLYING_NUM - i - 1;
			}
		}
		// 上下移動なため
		else if (dirA.z != 0.0f)
		{
			// 重ならないように配置
			pos.x = PLATE_MOVE_DISTANCE - ((i + 1) * diameter);
			// 移動方向の反対側に配置
			pos.z = PLATE_MOVE_DISTANCE * -dirA.z;

			if (dirA.z > 0.0f)
			{
				index = PLATE_FLYING_NUM - i - 1;
			}
			else
			{
				index = i;
			}
		}

		// 座標を設定
		plateAttack_[i]->StartAttack(
			pos,
			dirA,
			PLATE_MOVE_DISTANCE,
			LShapePlateIdleTime(plusMines, index),
			LShapePlateMoveSpeed(plusMines));
	}


	// ５つ目以降
	for (int j = 0; j < info_.usePlateNum_ / 2; j++)
	{
		// 左右移動なため
		if (dirB.x != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.x = PLATE_MOVE_DISTANCE * -dirB.x;
			// 重ならないように配置
			pos.z = PLATE_MOVE_DISTANCE - ((j + 1) * diameter);

			if (dirB.x > 0.0f)
			{
				index = PLATE_FLYING_NUM - j - 1;
			}
			else
			{
				index = j;
			}
		}
		// 上下移動なため
		else if (dirB.z != 0.0f)
		{
			// 重ならないように配置
			pos.x = PLATE_MOVE_DISTANCE - ((j + 1) * diameter);
			// 移動方向の反対側に配置
			pos.z = PLATE_MOVE_DISTANCE * -dirB.z;

			if (dirB.z > 0.0f)
			{
				index = j;
			}
			else
			{
				index = PLATE_FLYING_NUM - j - 1;
			}
		}

		// 座標を設定
		plateAttack_[PLATE_FLYING_NUM_L - 1 - j]->StartAttack(
			pos,
			dirB,
			PLATE_MOVE_DISTANCE,
			LShapePlateIdleTime(plusMines, index),
			LShapePlateMoveSpeed(plusMines));
	}

	// 攻撃開始される座標を保存しておくL字の角
	info_.plateCutleryAttackPos_ = VScale(VAdd(dirA, dirB), -PLATE_MOVE_DISTANCE);
}

int CatRobot::LShapePlateIdleTime(bool plusMines, int num)
{
	int idleTime = 0;
	if (plusMines)
	{
		idleTime = attack8Data_.idleTime_ * num;
		idleTime += attack8Data_.idleTimeFirst_;
	}
	else
	{
		idleTime = attack9Data_.idleTime_ * num;
		idleTime += attack9Data_.idleTimeFirst_;
	}

	return idleTime;
}

float CatRobot::LShapePlateMoveSpeed(bool plusMines)
{
	float moveSpeed = 0;
	if (plusMines)
	{
		moveSpeed = attack8Data_.moveSpeed_;
	}
	else
	{
		moveSpeed = attack9Data_.moveSpeed_;
	}

	return moveSpeed;
}

void CatRobot::ResetCutleryAttackLShapePos(bool plusMines)
{
	// 左右指定で向きを出す
	VECTOR dirA = SelectAttackDir(plusMines);
	VECTOR dirB = {};
	if (plusMines)
	{
		// dirAの反転させた向きを出す
		dirB = { dirA.z,dirA.y,dirA.x };
	}
	else
	{
		// dirAの反転させた向きを出す
		dirB = { -dirA.z,dirA.y,-dirA.x };
	}

	VECTOR pos = {};

	int cutleryNum = static_cast<int>(useCutleryAttack_.size());
	int cutleryNumHulf = cutleryNum / 2;

	// 攻撃数分回す
	for (int i = 0; i < cutleryNumHulf; i++)
	{
		// 左右移動なため
		if (dirA.x != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.x = CUTLERY_MOVE_DISTANCE * -dirA.x;
		}
		// 上下移動なため
		else if (dirA.z != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.z = CUTLERY_MOVE_DISTANCE * -dirA.z;
		}

		// 座標を設定
		useCutleryAttack_[i]->StartAttack(
			pos,
			dirA,
			CUTLERY_MOVE_DISTANCE,
			LShapeCutleryIdleTime(plusMines, i),
			LShapeCutleryMoveSpeed(plusMines));
	}

	pos = {};

	// 半分以上は向きを変更
	for (int i = 0; i < cutleryNumHulf; i++)
	{
		// 左右移動なため
		if (dirB.x != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.x = CUTLERY_MOVE_DISTANCE * -dirB.x;
		}
		// 上下移動なため
		else if (dirB.z != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.z = CUTLERY_MOVE_DISTANCE * -dirB.z;
		}

		// 座標を設定
		useCutleryAttack_[cutleryNum - 1 - i]->StartAttack(
			pos,
			dirB,
			CUTLERY_MOVE_DISTANCE,
			LShapeCutleryIdleTime(plusMines, i),
			LShapeCutleryMoveSpeed(plusMines));
	}

	// 攻撃開始される座標を保存しておくL字の角
	info_.plateCutleryAttackPos_ = VScale(VAdd(dirA, dirB), -PLATE_MOVE_DISTANCE);
}

int CatRobot::LShapeCutleryIdleTime(bool plusMines, int num)
{
	int idleTime = 0;
	if (plusMines)
	{
		idleTime = attack10Data_.idleTime_ * num;
		idleTime += attack10Data_.idleTimeFirst_;
	}
	else
	{
		idleTime = attack11Data_.idleTime_ * num;
		idleTime += attack11Data_.idleTimeFirst_;
	}

	return idleTime;
}

float CatRobot::LShapeCutleryMoveSpeed(bool plusMines)
{
	float moveSpeed = 0;
	if (plusMines)
	{
		moveSpeed = attack10Data_.moveSpeed_;
	}
	else
	{
		moveSpeed = attack11Data_.moveSpeed_;
	}

	return moveSpeed;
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

void CatRobot::UpdateCutleryAttack(void)
{
	bool isAllEnd = true;

	// 攻撃数分回す
	for (const auto& attack : useCutleryAttack_)
	{
		// 終了していなかったら
		if (attack->GetState() != CUTLERY_ATTACK_STATE_END)
		{
			// フラグを折る
			isAllEnd = false;
			break;
		}
	}

	// すべて移動し終えていたら
	if (isAllEnd)
	{
		// 終了処理
		FinishOneAttack();
	}
}

void CatRobot::ResetCutleryAttackPos(bool leftRight)
{
	// 左右指定で向きを出す
	VECTOR dir = SelectAttackDir(leftRight);
	VECTOR pos = {};

	// 攻撃数分回す
	for (int i = 0; i < useCutleryAttack_.size(); i++)
	{
		// 左右移動なため
		if (dir.x != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.x = CUTLERY_MOVE_DISTANCE * -dir.x;
		}
		// 上下移動なため
		else if (dir.z != 0.0f)
		{
			// 移動方向の反対側に配置
			pos.z = CUTLERY_MOVE_DISTANCE * -dir.z;
		}

		if (leftRight)
		{
			// 座標を設定
			useCutleryAttack_[i]->StartAttack(
				pos,
				dir,
				CUTLERY_MOVE_DISTANCE,
				attack4Data_.idleTime_ * i + attack4Data_.idleTimeFirst_,
				attack4Data_.moveSpeed_);
		}
		else
		{
			// 座標を設定
			useCutleryAttack_[i]->StartAttack(
				pos,
				dir,
				CUTLERY_MOVE_DISTANCE,
				attack5Data_.idleTime_ * i + attack5Data_.idleTimeFirst_,
				attack5Data_.moveSpeed_);
		}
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

void CatRobot::FinishOneAttack(void)
{
	// 攻撃回数を減らす
	info_.attackNum_--;

	// 回数が残っていたら攻撃終了しない
	if (info_.attackNum_ > 0)
	{
		// 攻撃開始音
		AudioManager::GetInstance()->PlaySE(SoundID::SE_ROBOT_ATTACK_START);

		// もう一度攻撃させる
		ChangeAttackState(stateCtrl_.attackState_);
		return;
	}

	// 攻撃終了へ
	ChangeAttackState(CAT_ROBOT_ATTACK_END);
}

bool CatRobot::UpdateAngle(VECTOR targetAngle, bool isRetern)
{
	bool isEnd = info_.easingTime_ >= EASING_MAX_TIME;

	if (isEnd)
	{
		// 時間になったら目標角度にぴったり合わせる
		transform_->angle_ = targetAngle;
	}
	else
	{
		// 開始角度から目標角度へ補間
		if (isRetern)
		{

			transform_->angle_.x = QuadIn(info_.easingTime_, EASING_MAX_TIME, info_.startAngle_.x, targetAngle.x);
			transform_->angle_.y = QuadIn(info_.easingTime_, EASING_MAX_TIME, info_.startAngle_.y, targetAngle.y);
			transform_->angle_.z = QuadIn(info_.easingTime_, EASING_MAX_TIME, info_.startAngle_.z, targetAngle.z);
		}
		else
		{
			transform_->angle_.x = ExpIn(info_.easingTime_, EASING_MAX_TIME, info_.startAngle_.x, targetAngle.x);
			transform_->angle_.y = ExpIn(info_.easingTime_, EASING_MAX_TIME, info_.startAngle_.y, targetAngle.y);
			transform_->angle_.z = ExpIn(info_.easingTime_, EASING_MAX_TIME, info_.startAngle_.z, targetAngle.z);
		}
	}

	// モデルの回転に合わせてカプセルも回転させる
	MATRIX mat = MGetIdent();
	mat = MMult(mat, MGetRotX(transform_->angle_.x));
	mat = MMult(mat, MGetRotY(transform_->angle_.y));
	capsuleCollder_->SetStartOffset(VTransform(CAPSULE_START_OFFSET, mat));
	capsuleCollder_->SetEndOffset(VTransform(CAPSULE_END_OFFSET, mat));

	return isEnd;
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
				EffectResManager::TYPE::ATTACK_HIT);
		}
		break;

	default:
		break;
	}
}

void CatRobot::DrawHP(void)
{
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

void CatRobot::DrawAttackChance(void)
{
	// スタン中でなければ処理を行わない
	if (stateCtrl_.state_ != CAT_ROBOT_STATE_CHANCE)return;

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, uiInfo_.alpha_);

	// 攻撃チャンス画像描画
	// スタンスタート中であれば
	if (stateCtrl_.chanceState_ == CAT_ROBOT_CHANCE_START)
	{
		DrawRotaGraph(
			ATTACK_CHANCE_POS_X,
			ATTACK_CHANCE_POS_Y,
			1.0,
			0.0,
			uiInfo_.attackChanceImage_,
			true);
	}
	else if (stateCtrl_.chanceState_ == CAT_ROBOT_CHANCE_STUN)
	{
		DrawRotaGraph(
			ATTACK_CHANCE_POS_X_2,
			ATTACK_CHANCE_POS_Y_2,
			ATTACK_CHANCE_EXRATE,
			0.0,
			uiInfo_.attackChanceImage_,
			true);
	}

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

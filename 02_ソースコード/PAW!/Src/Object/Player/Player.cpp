#include "../Object.h"
#include "../../Math/Math.h"
#include "../../Input/InputManager.h"
#include "../../Scene/SceneManager.h"
#include "../../Audio/AudioManager.h"
#include "../Camera/CameraUtility.h"
#include "../Component/Graphics/Render3D.h"
#include "../Component/Graphics/RenderShadow.h"
#include "../Component/Animation/Animation.h"
#include "../../Collision/3DCollider/CapsuleCollider.h"
#include "../../Collision/3DCollider/SphereCollider.h"
#include "../Enemy/Wave/WaveManager.h"
#include "../Enemy/Rat/Rat.h"
#include "../Stage/Table/Table.h"
#include "../../Application.h"

#include "Player.h"
#include "../../Graphics/EffectResManager.h"

namespace
{
	// 初期化系
	constexpr VECTOR DEFAULT_ANGLE = { 0.0f,DX_PI_F,0.0f };
	constexpr float PLAYER_RADIUS = 40.0f;

	// リミット設定
	constexpr float DAMAGE_POS_Y = -2000.0f;	// プレイヤーがダメージを受ける座標
	constexpr int INVINCIBLE_TIME = 120;		// 無敵時間

	// 移動設定
	constexpr float MOVE_SPEED = 15.0f;			// 移動速度
	constexpr float ATTACK_MOVE_SPEED = 12.0f;	// 攻撃時の移動速度
	constexpr float HIT_MOVE_SPEED = 15.0f;		// 吹っ飛びリアクション時の移動速度
	constexpr float FRICTION = 0.5f;			// 摩擦
	constexpr float AVOID_DISTANCE = 500.0f;	// 回避距離
	constexpr float COEFFICIENT = 0.2f;			// 線形補間の係数
	constexpr float AVOID_MIN_DISTANCE = 30.0f;	// 回避時の打ち切り距離

	// 体力設定
	constexpr int DEFAULT_HP = 5;	// 初期HP

	// 重力設定
	constexpr float JUMP_POW = 28.0f;		// ジャンプ力
	constexpr float HIT_JUMP_POW = 15.0f;	// 吹っ飛びリアクション時のジャンプ力
	constexpr float GRAVITY = -1.98f;		// 重力加速度
	constexpr float MAX_FALL = -15.0f;		// 最大落下速度

	// 方向設定
	constexpr float ANGLE_COEFFICIENT = 0.2f;	// 補間の係数

	// ダメージ設定
	constexpr int SHAKE_TIME = 20;		// 揺らす時間

	// 攻撃設定
	constexpr float ATTACK_RADIUS = 50.0f;								// 攻撃の当たり判定の半径
	constexpr VECTOR ATTACK_CENTER_OFFSET = { 0.0f, 50.0f, -(ATTACK_RADIUS + PLAYER_RADIUS) };	// 攻撃の当たり判定をずらす数値

	constexpr float HIT_ATTACK_FRAME = 3.0f;	// 攻撃が当たるアニメーションフレーム
	constexpr float ASSIST_RANGE = 300.0f;		// プレイヤー周辺の円半径
	
	constexpr float ASSIST_ANGLE = 120.0f;		// 補正可能角度

	// ジャンプ先行入力の猶予(フレーム)
	constexpr int JUMP_BUFFER_FRAME = 6;   

	// アニメーション設定
	constexpr float ANIM_SPEED_STANDING_IDLE = 0.5f;
	constexpr float ANIM_SPEED_SITTING_IDLE = 0.5f;
	constexpr float ANIM_SPEED_WALK = 0.7f;
	constexpr float ANIM_SPEED_RUN = 0.7f;
	constexpr float ANIM_SPEED_JUMP = 0.7f;
	constexpr float ANIM_SPEED_PUNCH = 0.6f;
	constexpr float ANIM_SPEED_PUNCH_2 = 0.6f;
	constexpr float ANIM_SPEED_PUNCH_3 = 0.5f;
	constexpr float ANIM_SPEED_SCRATCH = 0.5f;
	constexpr float ANIM_SPEED_LOAF = 0.7f;
	constexpr float ANIM_SPEED_GROOMING = 0.7f;

	// 描画設定
	constexpr int  STATUS_DRAW_POS_X = 10;		// ステータス描画を始める座標
	constexpr int  HP_DRAW_POS_Y = 50;			// HPの描画Y軸
	constexpr int STATUS_DRAW_POS_OFFSET = 10;	// オフセット

	// HP画像
	constexpr double HP_UI_DEAW_RATE = 0.45;
	constexpr int HP_UI_SIZE_X = 1024;
	constexpr int HP_UI_SIZE_Y = 256;
	constexpr int HP_UI_DEAW_SIZE_X = static_cast<int>(HP_UI_SIZE_X * HP_UI_DEAW_RATE) + 10;
	constexpr int HP_UI_DEAW_SIZE_Y = static_cast<int>(HP_UI_SIZE_Y * HP_UI_DEAW_RATE);

	// ダメージ時のリアクション設定
	constexpr COLOR_F COLOR_DIF_DEFAULT = { 1.0f, 1.0f, 1.0f, 1.0f };	// 標準の拡散光色
	constexpr COLOR_F COLOR_DIF_BLINK = { 2.0f, 2.0f, 2.0f, 1.0f };		// ダメージ時の拡散光色
	constexpr int BLINK_INTERVAL = 10;									// チカチカさせる間隔

	// ボタンガイド
	// 画像サイズ
	constexpr int BUTTON_GUIDE_UI_SIZE_X = 220;
	constexpr int BUTTON_GUIDE_UI_SIZE_Y = 40;
	// On表示カウント
	constexpr int BUTTON_GUIDE_ON_COUNT = 10;
	// 攻撃ボタン
	constexpr int ATTACK_BUTTON_GUIDE_UI_POS_X = Application::SCREEN_SIZE_X - BUTTON_GUIDE_UI_SIZE_X / 2;
	constexpr int ATTACK_BUTTON_GUIDE_UI_POS_Y = Application::SCREEN_SIZE_Y - (BUTTON_GUIDE_UI_SIZE_Y + 90);
	// ジャンプボタン
	constexpr int JUMP_BUTTON_GUIDE_UI_POS_X = Application::SCREEN_SIZE_X - BUTTON_GUIDE_UI_SIZE_X / 2;
	constexpr int JUMP_BUTTON_GUIDE_UI_POS_Y = Application::SCREEN_SIZE_Y - (BUTTON_GUIDE_UI_SIZE_Y / 2 + 60);
	// 回避ボタン
	constexpr int AVOID_BUTTON_GUIDE_UI_POS_X = Application::SCREEN_SIZE_X - BUTTON_GUIDE_UI_SIZE_X / 2;
	constexpr int AVOID_BUTTON_GUIDE_UI_POS_Y = Application::SCREEN_SIZE_Y - 30;

	// 範囲外判定用座標処理
	constexpr float CLAMP_POS_RADIUS = 100.0f;

	// 回避クールタイム
	constexpr int AVOID_COOL_TIME = 120;

	// フォントサイズ
	constexpr int FONT_SIZE = 30;
	constexpr int FONT_OFFSET_X = 10;
	constexpr int FONT_OFFSET_Y = 20;

	// イベントシーン待機時間
	constexpr int EVENT_IDLE_TIME = 3;

	// 瞬きカウント
	constexpr int BRINK_COUNT_OPEN = 180;	// 目を開けている時間
	constexpr int BRINK_COUNT_CLOSE = 10;	// 目を閉じている時間
}

Player::Player(void)
{
	// テーブルに関数のポインタを格納

	// プレイヤー状態
	// 初期化関数
	stateCtrl_.initStateTable_[PLAYER_STATE_EVENT_SCRATCH] = InitEventScratch;
	stateCtrl_.initStateTable_[PLAYER_STATE_EVENT_IDLE_SIT] = InitEventIdleSit;
	stateCtrl_.initStateTable_[PLAYER_STATE_EVENT_IDLE] = InitEventIdle;
	stateCtrl_.initStateTable_[PLAYER_STATE_EVENT_BEFOREATTACK] = InitEventBeforeAttack;
	stateCtrl_.initStateTable_[PLAYER_STATE_EVENT_ATTACK] = InitEventAttack;
	stateCtrl_.initStateTable_[PLAYER_STATE_IDLE] = InitIdle;
	stateCtrl_.initStateTable_[PLAYER_STATE_MOVE] = InitMove;
	stateCtrl_.initStateTable_[PLAYER_STATE_ATTACK] = InitAttack;
	stateCtrl_.initStateTable_[PLAYER_STATE_AVOID] = InitAvoid;
	stateCtrl_.initStateTable_[PLAYER_STATE_JUMP] = InitJump;
	stateCtrl_.initStateTable_[PLAYER_STATE_HIT] = InitHit;
	stateCtrl_.initStateTable_[PLAYER_STATE_DEAD] = InitDead;
	stateCtrl_.initStateTable_[PLAYER_STATE_END] = InitEnd;
	// 更新関数
	stateCtrl_.updateStateTable_[PLAYER_STATE_EVENT_SCRATCH] = UpdateEventIdleScratch;
	stateCtrl_.updateStateTable_[PLAYER_STATE_EVENT_IDLE_SIT] = UpdateEventIdleSit;
	stateCtrl_.updateStateTable_[PLAYER_STATE_EVENT_IDLE] = UpdateEventIdle;
	stateCtrl_.updateStateTable_[PLAYER_STATE_EVENT_BEFOREATTACK] = UpdateEventBeforeAttack;
	stateCtrl_.updateStateTable_[PLAYER_STATE_EVENT_ATTACK] = UpdateEventAttack;
	stateCtrl_.updateStateTable_[PLAYER_STATE_IDLE] = UpdateIdle;
	stateCtrl_.updateStateTable_[PLAYER_STATE_MOVE] = UpdateMove;
	stateCtrl_.updateStateTable_[PLAYER_STATE_ATTACK] = UpdateAttack;
	stateCtrl_.updateStateTable_[PLAYER_STATE_AVOID] = UpdateAvoid;
	stateCtrl_.updateStateTable_[PLAYER_STATE_JUMP] = UpdateJump;
	stateCtrl_.updateStateTable_[PLAYER_STATE_HIT] = UpdateHit;
	stateCtrl_.updateStateTable_[PLAYER_STATE_DEAD] = UpdateDead;
	stateCtrl_.updateStateTable_[PLAYER_STATE_END] = UpdateEnd;

	// プレイヤー攻撃状態
	// 初期化関数
	stateCtrl_.initAttackTable_[PLAYER_ATTACK_1] = InitAttack1;
	stateCtrl_.initAttackTable_[PLAYER_ATTACK_2] = InitAttack2;
	stateCtrl_.initAttackTable_[PLAYER_ATTACK_3] = InitAttack3;
	stateCtrl_.initAttackTable_[PLAYER_ATTACK_END] = InitAttackEnd;
	// 更新関数
	stateCtrl_.updateAttackTable_[PLAYER_ATTACK_1] = UpdateAttack1;
	stateCtrl_.updateAttackTable_[PLAYER_ATTACK_2] = UpdateAttack2;
	stateCtrl_.updateAttackTable_[PLAYER_ATTACK_3] = UpdateAttack3;
	stateCtrl_.updateAttackTable_[PLAYER_ATTACK_END] = UpdateAttackEnd;

	// プレイヤージャンプ状態
	// 初期化関数
	stateCtrl_.initJumpTable_[PLAYER_JUMP_START] = InitJumpStart;
	stateCtrl_.initJumpTable_[PLAYER_JUMPING] = InitJumping;
	stateCtrl_.initJumpTable_[PLAYER_JUMP_END] = InitJumpEnd;
	// 更新関数
	stateCtrl_.updateJumpTable_[PLAYER_JUMP_START] = UpdateJumpStart;
	stateCtrl_.updateJumpTable_[PLAYER_JUMPING] = UpdateJumping;
	stateCtrl_.updateJumpTable_[PLAYER_JUMP_END] = UpdateJumpEnd;

	// プレイヤー被ダメージ状態
	// 初期化関数
	stateCtrl_.initHitTable_[PLAYER_HIT_START] = InitHitStart;
	stateCtrl_.initHitTable_[PLAYER_HIT_STUN] = InitHitStun;
	stateCtrl_.initHitTable_[PLAYER_HIT_END] = InitHitEnd;
	// 更新関数
	stateCtrl_.updateHitTable_[PLAYER_HIT_START] = UpdateHitStart;
	stateCtrl_.updateHitTable_[PLAYER_HIT_STUN] = UpdateHitStun;
	stateCtrl_.updateHitTable_[PLAYER_HIT_END] = UpdateHitEnd;
}

Player::~Player(void)
{
	// フォントの削除
	DeleteFontToHandle(uiInfo_.font_);

	// 画像解放
	DeleteGraph(uiInfo_.attackImage_);
	DeleteGraph(uiInfo_.jumpImage_);
	DeleteGraph(uiInfo_.avoidImage_);
	DeleteGraph(uiInfo_.coolTimeImage_);

	for (int i = 0; i < HP_UI_DIV; i++)
	{
		DeleteGraph(uiInfo_.hpImage_[i]);
	}

	for (const auto& button : uiInfo_.guidePad_)
	{
		DeleteGraph(button.graphHandleOff);
		DeleteGraph(button.graphHandleOn);
	}
	uiInfo_.guidePad_.clear();

	for (const auto& button : uiInfo_.guideMouse_)
	{
		DeleteGraph(button.graphHandleOff);
		DeleteGraph(button.graphHandleOn);
	}
	uiInfo_.guideMouse_.clear();
}

void Player::Load(void)
{
	// フォントの読み込み
	uiInfo_.font_ = CreateFontToHandle(
		"うさぎと満月のサンセリフおためし版",
		FONT_SIZE,
		9,
		DX_FONTTYPE_ANTIALIASING);

	// HP画像読み込み
	LoadDivGraph(
		"Data/Image/Game/HP.png",
		HP_UI_DIV,
		1,
		HP_UI_DIV,
		HP_UI_SIZE_X,
		HP_UI_SIZE_Y,
		uiInfo_.hpImage_);

	// ボタンガイド画像読み込み
	uiInfo_.attackImage_ = LoadGraph("Data/Image/Game/Attack.png");
	uiInfo_.jumpImage_ = LoadGraph("Data/Image/Game/Jump.png");
	uiInfo_.avoidImage_ = LoadGraph("Data/Image/Game/Avoid.png");
	uiInfo_.coolTimeImage_ = LoadGraph("Data/Image/Game/coolTime.png");

	// X画像
	uiInfo_.guidePad_.push_back({
		LoadGraph("Data/Image/Game/Button/xbox_button_color_x_outline.png"),
		LoadGraph("Data/Image/Game/Button/xbox_button_color_x.png"),
		ATTACK_BUTTON_GUIDE_UI_POS_X - BUTTON_GUIDE_UI_SIZE_X / 2,
		ATTACK_BUTTON_GUIDE_UI_POS_Y ,
		GUIDE_TYPE::X });
	// A画像
	uiInfo_.guidePad_.push_back({
		LoadGraph("Data/Image/Game/Button/xbox_button_color_a_outline.png"),
		LoadGraph("Data/Image/Game/Button/xbox_button_color_a.png"),
		JUMP_BUTTON_GUIDE_UI_POS_X - BUTTON_GUIDE_UI_SIZE_X / 2,
		JUMP_BUTTON_GUIDE_UI_POS_Y ,
		GUIDE_TYPE::A });
	// RB画像
	uiInfo_.guidePad_.push_back({
		LoadGraph("Data/Image/Game/Button/xbox_rb_outline.png"),
		LoadGraph("Data/Image/Game/Button/xbox_rb.png"),
		AVOID_BUTTON_GUIDE_UI_POS_X - BUTTON_GUIDE_UI_SIZE_X / 2 + 20,
		AVOID_BUTTON_GUIDE_UI_POS_Y ,
		GUIDE_TYPE::RB });
	// LB画像
	uiInfo_.guidePad_.push_back({
		LoadGraph("Data/Image/Game/Button/xbox_lb_outline.png"),
		LoadGraph("Data/Image/Game/Button/xbox_lb.png"),
		AVOID_BUTTON_GUIDE_UI_POS_X - BUTTON_GUIDE_UI_SIZE_X / 2 - 30,
		AVOID_BUTTON_GUIDE_UI_POS_Y ,
		GUIDE_TYPE::LB });

	// クリック画像
	uiInfo_.guideMouse_.push_back({
		LoadGraph("Data/Image/Game/Button/mouse.png"),
		LoadGraph("Data/Image/Game/Button/mouse_left.png"),
		ATTACK_BUTTON_GUIDE_UI_POS_X - BUTTON_GUIDE_UI_SIZE_X / 2,
		ATTACK_BUTTON_GUIDE_UI_POS_Y ,
		GUIDE_TYPE::LEFT_CLICK_MOUSE });
	// Space画像
	uiInfo_.guideMouse_.push_back({
		LoadGraph("Data/Image/Game/Button/keyboard_space_outline.png"),
		LoadGraph("Data/Image/Game/Button/keyboard_space.png"),
		JUMP_BUTTON_GUIDE_UI_POS_X - BUTTON_GUIDE_UI_SIZE_X / 2,
		JUMP_BUTTON_GUIDE_UI_POS_Y ,
		GUIDE_TYPE::SPACE });
	// LShiht画像
	uiInfo_.guideMouse_.push_back({
		LoadGraph("Data/Image/Game/Button/keyboard_shift_outline.png"),
		LoadGraph("Data/Image/Game/Button/keyboard_shift.png"),
		AVOID_BUTTON_GUIDE_UI_POS_X - BUTTON_GUIDE_UI_SIZE_X / 2,
		AVOID_BUTTON_GUIDE_UI_POS_Y ,
		GUIDE_TYPE::L_SHIFT });
}

// 初期化
void Player::Init(void)
{
	// コンポーネントの追加
	AddComponets();

	// 移動速度の初期化
	info_.moveSpeed_ = MOVE_SPEED;

	// HPの初期化
	info_.hp_ = DEFAULT_HP;

	// プレイヤーの状態初期化
	ChangeState(PLAYER_STATE_IDLE);
}

// 更新
void Player::Update(void)
{
	// 終了していたら処理を行わない
	if (stateCtrl_.state_ == PLAYER_STATE_END)
	{
		return;
	}

	// フェード中は更新を行わない
	if (Fader::GetInstance()->GetState() != Fader::STATE::NONE)return;

	// 状態別更新処理
	UpdateState();

	// 重力処理
	ApplyGravity();

	// 無敵時間を更新
	UpdateInvincible();

	// 回避クールタイムを更新
	UpdateAvoidCoolTime();

	// 瞬き処理
	UpdateBlink();

	// 死亡座標へ到達しているか
	IsReachedDeadPos();

	// ジャンプの専攻入力受付
	UpdateJumpBuffer();

	// 座標を範囲内に収める
	ClampPosition();

	// ガイドボタン更新処理
	UpdateGuideButton();
}

void Player::Draw2D(void)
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

	// ボタンガイド描画
	DrawButtonGuide();

#ifdef _DEBUG
	// デバッグ表示
	DebugDraw2D();
#endif // _DEBUG
}

void Player::Draw3D(void)
{
#ifdef _DEBUG
	// デバッグ描画
	DebugDraw3D();
#endif // _DEBUG
}

void Player::StartPlayer(void)
{
	// プレイヤーの状態初期化
	ChangeState(PLAYER_STATE_IDLE);
}

void Player::ResetPlayerEvent(bool beforeAttack)
{
	// 座標を初期化
	transform_->pos_ = {};
	MV1SetPosition(render3D_->GetHandle(), transform_->pos_);
	MV1SetPosition(render3DShadow_->GetHandle(), { transform_->pos_.x,0.0f,transform_->pos_.z });

	// 角度を初期化
	transform_->angle_ = DEFAULT_ANGLE;

	// 球の当たり判定を行わないようタグをNONEへ
	sphereCollder_->SetCollisionTag(CollisionTag::NONE);

	// 瞬きカウンター初期化
	info_.changeCatCount = 0;

	if (beforeAttack)
	{
		// プレイヤーの状態初期化
		ChangeState(PLAYER_STATE_EVENT_BEFOREATTACK);
	}
	else {
		// プレイヤーの状態初期化
		ChangeState(PLAYER_STATE_EVENT_IDLE);
	}
}

void Player::ResetPlayerFirstEvent(void)
{
	// 座標を初期化
	transform_->pos_ = {};
	MV1SetPosition(render3D_->GetHandle(), transform_->pos_);
	MV1SetPosition(render3DShadow_->GetHandle(), { transform_->pos_.x,0.0f,transform_->pos_.z });

	// 角度を初期化
	transform_->angle_ = DEFAULT_ANGLE;

	// 球の当たり判定を行わないようタグをNONEへ
	sphereCollder_->SetCollisionTag(CollisionTag::NONE);

	// 瞬きカウンター初期化
	info_.changeCatCount = 0;

	// 毛づくろい状態へ
	ChangeState(PLAYER_STATE_EVENT_SCRATCH);
}

void Player::UpdateState(void)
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

void Player::InitEventScratch(Player& player)
{
	// 目のシェイプを初期化
	MV1SetShapeRate(player.render3D_->GetHandle(), 13, 1.0f);
	// 毛づくろいアニメーションを設定
	player.animation_->Play(static_cast<int>(PLAYER_ANIMATION::SCRATCH),false);
}

void Player::InitEventIdleSit(Player& player)
{

	// 待機アニメーション(座り状態)を設定
	player.animation_->Play(static_cast<int>(PLAYER_ANIMATION::SITTING_IDLE));
}

void Player::InitEventIdle(Player& player)
{
	// 攻撃アニメーションを設定
	player.animation_->Play(static_cast<int>(PLAYER_ANIMATION::STANDING_IDLE));
}

void Player::InitEventBeforeAttack(Player& player)
{
	// 待機時間初期化
	player.info_.idleTime_ = 0;
	// 攻撃アニメーションを設定
	player.animation_->Play(static_cast<int>(PLAYER_ANIMATION::STANDING_IDLE));
}

void Player::InitEventAttack(Player& player)
{
	// 攻撃アニメーションを設定
	player.animation_->Play(static_cast<int>(PLAYER_ANIMATION::PUNCH), false);
}

void Player::InitIdle(Player& player)
{
	// 目のシェイプを初期化
	MV1SetShapeRate(player.render3D_->GetHandle(), 13, 0.0f);

	// 移動速度を初期化
	player.info_.moveSpeed_ = 0.0f;

	// 待機アニメーションを設定
	player.animation_->Play(static_cast<int>(PLAYER_ANIMATION::STANDING_IDLE));
}

void Player::InitMove(Player& player)
{
	// プレイヤーの移動速度を設定
	player.info_.moveSpeed_ = MOVE_SPEED;

	// 走りアニメーションを設定
	player.animation_->Play(static_cast<int>(PLAYER_ANIMATION::RUN));
}

void Player::InitAttack(Player& player)
{
	// 初期化
	player.ChangeAttackState(PLAYER_ATTACK_1);
}

void Player::InitHit(Player& player)
{
	// 最初の状態へ初期化
	player.ChangeHitState(PLAYER_HIT_START);
}

void Player::InitAvoid(Player& player)
{
	// 移動していなかったら
	if (!player.InputMove())
	{
		// カメラが向いている方向を設定
		MATRIX mat = MGetRotY(CameraUtility::GetCameraAngle().y);

		// 行列から回転成分を取る
		player.info_.moveDir_.x = mat.m[2][0];
		player.info_.moveDir_.y = mat.m[2][1];
		player.info_.moveDir_.z = mat.m[2][2];
	}

	// 回避先の座標を算出
	player.info_.avoidPos_ =
		VAdd(player.transform_->pos_,
			VScale(player.info_.moveDir_, AVOID_DISTANCE));

	// 移動速度を初期化
	player.info_.moveSpeed_ = 0.0f;

	// 回避フラグを立てる
	player.info_.isAvoid_ = true;

	// 回避クールタイムを設定
	player.info_.avoidCoolTime_ = AVOID_COOL_TIME;

	// 回避音
	AudioManager::GetInstance()->PlaySE(SoundID::SE_AVOID);
}

void Player::InitJump(Player& player)
{
	player.ChangeJumpState(PLAYER_JUMP_START);

	// ジャンプ音
	AudioManager::GetInstance()->PlaySE(SoundID::SE_JUMP);

	// 移動速度を初期化
	player.info_.moveSpeed_ = 0.0f;

	// ジャンプフラグを立てる
	player.info_.isJump_ = true;
}

void Player::InitDead(Player& player)
{
	player.animation_->Play(static_cast<int>(PLAYER_ANIMATION::LOAF), false);
}

void Player::InitEnd(Player& player)
{
	// ゲームオーバーフラグを立てる
	SceneManager::GetInstance()->TrueGameOver();
}

void Player::UpdateEventIdleScratch(Player& player)
{
	if (player.animation_->IsEnd())
	{
		// 待機状態へ
		player.ChangeState(PLAYER_STATE_EVENT_IDLE_SIT);
		// 目のシェイプを初期化
		MV1SetShapeRate(player.render3D_->GetHandle(), 13, 0.0f);
	}
}

void Player::UpdateEventIdleSit(Player& player)
{
}

void Player::UpdateEventIdle(Player& player)
{
}

void Player::UpdateEventBeforeAttack(Player& player)
{
	player.info_.idleTime_++;

	if (player.info_.idleTime_ > EVENT_IDLE_TIME)
	{
		// 攻撃へ
		player.ChangeState(PLAYER_STATE_EVENT_ATTACK);
	}
}

void Player::UpdateEventAttack(Player& player)
{
	if (player.animation_->IsEnd())
	{
		// 待機アニメーションを設定
		player.animation_->Play(static_cast<int>(PLAYER_ANIMATION::STANDING_IDLE));
	}
}

void Player::UpdateIdle(Player& player)
{
	// 角度処理
	player.RotAngle();

	// 攻撃ボタンが押されていたら
	if (InputManager::GetInstance()->AttackButton())
	{
		// 攻撃状態へ
		player.ChangeState(PLAYER_STATE_ATTACK);
		return;
	}

	// 回避ボタンが押されていたら
	if (InputManager::GetInstance()->AvoidButton() &&
		!player.info_.isAvoid_)
	{
		// 回避状態へ
		player.ChangeState(PLAYER_STATE_AVOID);
		return;
	}

	// ジャンプができる状態であれば
	if (player.IsJumpRequested())
	{
		// 先行入力カウントを初期化
		player.info_.jumpBufferCount_ = 0;   
		// ジャンプ状態へ
		player.ChangeState(PLAYER_STATE_JUMP);
		return;
	}

	// 移動していたら
	if (player.InputMove())
	{
		// 移動状態へ
		player.ChangeState(PLAYER_STATE_MOVE);
	}
}

void Player::UpdateMove(Player& player)
{
	// 角度処理
	player.RotAngle();

	// 移動していたら
	if (player.InputMove())
	{
		// 指定された方向と移動速度を使用し座標に反映
		player.Move();
	}
	else
	{
		// 待機状態へ
		player.ChangeState(PLAYER_STATE_IDLE);
		return;
	}

	// 攻撃ボタンが押されていたら
	if (InputManager::GetInstance()->AttackButton())
	{
		// 攻撃状態へ
		player.ChangeState(PLAYER_STATE_ATTACK);
		return;
	}

	// 回避ボタンが押されていたら
	if (InputManager::GetInstance()->AvoidButton() &&
		!player.info_.isAvoid_)
	{
		// 回避状態へ
		player.ChangeState(PLAYER_STATE_AVOID);
		return;
	}

	// ジャンプができる状態であれば
	if (player.IsJumpRequested())
	{
		// 先行入力カウントを初期化
		player.info_.jumpBufferCount_ = 0;
		// ジャンプ状態へ
		player.ChangeState(PLAYER_STATE_JUMP);
		return;
	}
}

void Player::UpdateAttack(Player& player)
{
	// 角度処理
	player.RotAngle();

	// だんだん移動速度を遅くする
	player.info_.moveSpeed_ =
		Math::SubtractClampZero(player.info_.moveSpeed_, FRICTION);

	player.Move();

	// nullチェック
	if (player.stateCtrl_.updateAttackTable_[player.stateCtrl_.attackState_])
	{
		// 状態別更新
		player.stateCtrl_.updateAttackTable_[player.stateCtrl_.attackState_](player);
	}

	// 回避ボタンが押されていたら
	if (InputManager::GetInstance()->AvoidButton() &&
		!player.info_.isAvoid_)
	{
		// 回避状態へ
		player.ChangeState(PLAYER_STATE_AVOID);
		return;
	}

	// ジャンプができる状態であれば
	if (player.IsJumpRequested())
	{
		// 先行入力カウントを初期化
		player.info_.jumpBufferCount_ = 0;
		// ジャンプ状態へ
		player.ChangeState(PLAYER_STATE_JUMP);
		return;
	}
}

void Player::UpdateAvoid(Player& player)
{
	// 角度処理
	player.RotAngle();

	// 回避先の座標へ近づける
	player.transform_->pos_ = Math::Lerp(player.transform_->pos_, player.info_.avoidPos_, COEFFICIENT);

	// 現在地から回避先までの距離を算出
	VECTOR vec = VSub(player.info_.avoidPos_, player.transform_->pos_);
	vec.y = 0.0f;
	float dis = VSize(vec);

	// 移動できているか
	VECTOR prevToNow = VSub(player.transform_->prevPos_, player.transform_->pos_);
	prevToNow.y = 0.0f;
	float prevToNowDistance = VSize(prevToNow);

	// 回避先の座標にほぼ近いかほぼ移動していなかったら
	if (dis < AVOID_MIN_DISTANCE ||
		prevToNowDistance < 0.00001f)
	{
		// 待機状態へ
		player.ChangeState(PLAYER_STATE_IDLE);
	}
}

void Player::UpdateJump(Player& player)
{
	// 角度処理
	player.RotAngle();

	// 移動していたら
	if (player.InputMove())
	{
		// プレイヤーの移動速度を設定
		player.info_.moveSpeed_ = MOVE_SPEED;
		// 指定された方向と移動速度を使用し座標に反映
		player.Move();
		player.info_.moveSpeed_ = 0.0f;
	}

	// 攻撃ボタンが押されていたら
	if (InputManager::GetInstance()->AttackButton())
	{
		// 攻撃状態へ
		player.ChangeState(PLAYER_STATE_ATTACK);
		return;
	}

	// 回避ボタンが押されていたら
	if (InputManager::GetInstance()->AvoidButton() &&
		!player.info_.isAvoid_)
	{
		// 回避状態へ
		player.ChangeState(PLAYER_STATE_AVOID);
		return;
	}

	// nullチェック
	if (player.stateCtrl_.updateJumpTable_[player.stateCtrl_.jumpState_])
	{
		// 状態別更新
		player.stateCtrl_.updateJumpTable_[player.stateCtrl_.jumpState_](player);
	}
}

void Player::UpdateHit(Player& player)
{
	// nullチェック
	if (player.stateCtrl_.updateHitTable_[player.stateCtrl_.hitState_])
	{
		// 状態別更新
		player.stateCtrl_.updateHitTable_[player.stateCtrl_.hitState_](player);
	}
}

void Player::UpdateDead(Player& player)
{
	// 死亡アニメーションが終了したら
	if (player.animation_->IsEnd())
	{
		// 完全に死亡へ
		player.ChangeState(PLAYER_STATE_END);
	}
}

void Player::UpdateEnd(Player& player)
{
}

void Player::ChangeState(PLAYER_STATE state)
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

void Player::InitAttack1(Player& player)
{
	// 攻撃角度補正
	player.ApplyAttackAssist();

	// 攻撃開始処理
	player.StartAttack(PLAYER_ANIMATION::PUNCH);
}

void Player::InitAttack2(Player& player)
{
	// 攻撃角度補正
	player.ApplyAttackAssist();

	// 攻撃開始処理
	player.StartAttack(PLAYER_ANIMATION::PUNCH_2);
}

void Player::InitAttack3(Player& player)
{
	// 攻撃角度補正
	player.ApplyAttackAssist();

	// 攻撃開始処理
	player.StartAttack(PLAYER_ANIMATION::PUNCH_3);
}

void Player::InitAttackEnd(Player& player)
{
}

void Player::UpdateAttack1(Player& player)
{
	// 攻撃が当たった場合の後処理
	if (player.OnAttackHit())return;

	// 選んだ敵の方へ向く
	player.FaceTarget();

	// アニメーション進行度に応じて攻撃判定のON/OFF	次の攻撃予約を管理する
	player.UpdateAttackState(HIT_ATTACK_FRAME);
}

void Player::UpdateAttack2(Player& player)
{
	// 攻撃が当たった場合の後処理
	if (player.OnAttackHit())return;

	// 選んだ敵の方へ向く
	player.FaceTarget();

	// アニメーション進行度に応じて攻撃判定のON/OFF	次の攻撃予約を管理する
	player.UpdateAttackState(HIT_ATTACK_FRAME);
}

void Player::UpdateAttack3(Player& player)
{
	// 攻撃が当たった場合の後処理
	if (player.OnAttackHit())return;

	// 選んだ敵の方へ向く
	player.FaceTarget();

	// アニメーション進行度に応じて攻撃判定のON/OFF
	player.UpdateAttackState(HIT_ATTACK_FRAME);
}

void Player::UpdateAttackEnd(Player& player)
{
	// 次の攻撃入力を受け付ける
	player.AcceptNextAttackInput();

	// アニメーションを再生し終えていなかったら処理を行わない
	if (!player.animation_->IsEnd())return;

	// 次の攻撃が予約されていなかったら
	if (player.info_.nextAttack_ == PLAYER_ATTACK_MAX ||
		player.info_.nextAttack_ == PLAYER_ATTACK_END ||
		player.info_.currentAttack_ == player.info_.nextAttack_)
	{
		// 待機状態へ
		player.ChangeState(PLAYER_STATE_IDLE);
	}
	// 次の攻撃が予約されていたら
	else
	{
		// 予約している攻撃の種類へ
		player.ChangeAttackState(player.info_.nextAttack_);
	}
}

void Player::ChangeAttackState(PLAYER_ATTACK_STATE state)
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

void Player::InitJumpStart(Player& player)
{
	// ジャンプ力を設定
	player.info_.velocityY_ = JUMP_POW;
}

void Player::InitJumping(Player& player)
{
	// ジャンプエフェクトを再生
	EffectResManager::GetInstance()->PlayEffect(
		0.5f,
		{},
		player.transform_->pos_,
		EffectResManager::TYPE::JUMP);

	player.animation_->Play(static_cast<int>(PLAYER_ANIMATION::JUMP));
}

void Player::InitJumpEnd(Player& player)
{
}

void Player::UpdateJumpStart(Player& player)
{
	player.ChangeJumpState(PLAYER_JUMPING);
}

void Player::UpdateJumping(Player& player)
{
	// 床についているため
	if (player.transform_->pos_.y <= 0.0f)
	{
		// ジャンプ終了状態へ
		player.ChangeJumpState(PLAYER_JUMP_END);
	}
}

void Player::UpdateJumpEnd(Player& player)
{
	// 待機状態へ
	player.ChangeState(PLAYER_STATE_IDLE);
}

void Player::ChangeJumpState(PLAYER_JUMP_STATE state)
{
	// 指定されたステートへ変更
	stateCtrl_.jumpState_ = state;

	// nullチェック
	if (stateCtrl_.initJumpTable_[stateCtrl_.jumpState_])
	{
		// 状態別初期化
		stateCtrl_.initJumpTable_[stateCtrl_.jumpState_](*this);
	}
}

void Player::InitHitStart(Player& player)
{
	MV1SetShapeRate(player.render3D_->GetHandle(), 13, 1.0f);
}

void Player::InitHitStun(Player& player)
{
}

void Player::InitHitEnd(Player& player)
{
	// プレイヤーの移動向きを元に戻す
	player.info_.moveDir_.x = player.info_.prevMoveDir_.x;
	player.info_.moveDir_.z = player.info_.prevMoveDir_.z;
}

void Player::UpdateHitStart(Player& player)
{
	player.ChangeHitState(PLAYER_HIT_STUN);
}

void Player::UpdateHitStun(Player& player)
{
	// 移動速度が0より大きく移動している場合
	if (player.info_.moveSpeed_ > 0.0f)
	{
		// だんだん移動量を少なくする
		player.info_.moveSpeed_ =
			Math::SubtractClampZero(player.info_.moveSpeed_, FRICTION);

		// 指定された方向と移動速度を使用し座標に反映
		player.Move();
	}
	else
	{
		// 地面に足が付いていなかったら処理を行わない
		if (player.transform_->pos_.y > 0.0f)return;

		// 吹き飛びリアクション終了へ
		player.ChangeHitState(PLAYER_HIT_END);
	}
}

void Player::UpdateHitEnd(Player& player)
{
	if (player.info_.hp_ <= 0)
	{
		// 死亡状態へ
		player.ChangeState(PLAYER_STATE_DEAD);
	}
	else
	{
		// 待機状態へ
		player.ChangeState(PLAYER_STATE_IDLE);
	}
}

void Player::ChangeHitState(PLAYER_HIT_STATE state)
{
	// 指定されたステートへ変更
	stateCtrl_.hitState_ = state;

	// nullチェック
	if (stateCtrl_.initHitTable_[stateCtrl_.hitState_])
	{
		// 状態別初期化
		stateCtrl_.initHitTable_[stateCtrl_.hitState_](*this);
	}
}

void Player::AddComponets(void)
{
	// 座標の設定
	transform_ = owner_->AddComponent<Transform>();
	transform_->pos_ = {};
	transform_->angle_ = DEFAULT_ANGLE;
	transform_->scale_ = { 4.0f,4.0f,4.0f };

	// 当たり判定の設定(カプセル)
	capsuleCollder_ = owner_->AddComponent<CapsuleCollider>();
	capsuleCollder_->Init();
	// カプセルの設定
	capsuleCollder_->AddCapsule(
		VGet(0.0f, 75.0f, 0.0f),
		VGet(0.0f, 30.0f, 0.0f),
		PLAYER_RADIUS);
	// タグの設定
	capsuleCollder_->SetCollisionTag(CollisionTag::PLAYER);
	capsuleCollder_->SetInverseMass(1.0f);

	// 当たり判定の設定(球)
	sphereCollder_ = owner_->AddComponent<SphereCollider>();
	sphereCollder_->Init();
	// 球の設定
	sphereCollder_->SetCenterOffset(ATTACK_CENTER_OFFSET);
	sphereCollder_->SetRadius(ATTACK_RADIUS);
	// タグの設定
	sphereCollder_->SetCollisionTag(CollisionTag::NONE);
	sphereCollder_->SetInverseMass(-1.0f);

	// 3Dモデル設定
	render3D_ = owner_->AddComponent<Render3D>();
	render3D_->Init();
	render3D_->SetModel("Data/Model/Player/Player.mv1");
	// 3Dモデルシャドウ設定
	render3DShadow_ = owner_->AddComponent<RenderShadow>();
	render3DShadow_->Init();
	render3DShadow_->SetModel("Data/Model/Object/Shadow/Shadow.mv1", { 0.5f,1.0f,0.5f });

	// アニメーション設定
	animation_ = owner_->AddComponent<Animation>();
	animation_->Init();
	// アニメーション登録
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::STANDING_IDLE),
		ANIM_SPEED_STANDING_IDLE,
		static_cast<int>(PLAYER_ANIMATION::STANDING_IDLE));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::SITTING_IDLE),
		ANIM_SPEED_SITTING_IDLE,
		static_cast<int>(PLAYER_ANIMATION::SITTING_IDLE));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::WALK),
		ANIM_SPEED_WALK,
		static_cast<int>(PLAYER_ANIMATION::WALK));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::RUN),
		ANIM_SPEED_RUN,
		static_cast<int>(PLAYER_ANIMATION::RUN));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::JUMP),
		ANIM_SPEED_JUMP,
		static_cast<int>(PLAYER_ANIMATION::JUMP));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::PUNCH),
		ANIM_SPEED_PUNCH,
		static_cast<int>(PLAYER_ANIMATION::PUNCH));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::PUNCH_2),
		ANIM_SPEED_PUNCH_2,
		static_cast<int>(PLAYER_ANIMATION::PUNCH_2));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::PUNCH_3),
		ANIM_SPEED_PUNCH_3,
		static_cast<int>(PLAYER_ANIMATION::PUNCH_3));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::SCRATCH),
		ANIM_SPEED_SCRATCH,
		static_cast<int>(PLAYER_ANIMATION::SCRATCH));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::LOAF),
		ANIM_SPEED_LOAF,
		static_cast<int>(PLAYER_ANIMATION::LOAF));
	animation_->AddInFbx(
		static_cast<int>(PLAYER_ANIMATION::GROOMING),
		ANIM_SPEED_GROOMING,
		static_cast<int>(PLAYER_ANIMATION::GROOMING));
}

void Player::ApplyGravity(void)
{
	// 回避中は重力処理を行わない
	if (stateCtrl_.state_ == PLAYER_STATE_AVOID)return;

	// Y座標へ反映
	transform_->pos_.y += info_.velocityY_;

	// 接地判定
	if (transform_->pos_.y > 0.0f)
	{
		// 重力加算
		info_.velocityY_ += GRAVITY;

		// 最大落下速度
		if (info_.velocityY_ < MAX_FALL)
			info_.velocityY_ = MAX_FALL;
	}
	else
	{
		transform_->pos_.y = 0.0f;

		// 地面上なら少し下方向に押す
		// 0だと浮く場合があるため
		info_.velocityY_ = -0.1f;

		// 地面についたためジャンプフラグを折る
		info_.isJump_ = false;
	}
}

void Player::UpdateInvincible(void)
{
	// 無敵時間を減らす
	if (info_.invincibleTime_ > 0)
	{
		--info_.invincibleTime_;

		if (info_.invincibleTime_ % BLINK_INTERVAL > (BLINK_INTERVAL / 2 - 1))
		{
			MV1SetMaterialDifColor(render3D_->GetHandle(), 0, COLOR_DIF_BLINK);

		}
		else
		{
			MV1SetMaterialDifColor(render3D_->GetHandle(), 0, COLOR_DIF_DEFAULT);
		}
	}
	// タグがNONEなため
	else if (capsuleCollder_->GetCollisionTag() == CollisionTag::NONE)
	{
		// プレイヤータグをセット
		capsuleCollder_->SetCollisionTag(CollisionTag::PLAYER);
	}
}

void Player::UpdateAvoidCoolTime(void)
{
	if (info_.avoidCoolTime_ > 0)
	{
		info_.avoidCoolTime_--;
		if (info_.avoidCoolTime_ <= 0)
		{
			info_.isAvoid_ = false;
		}
	}
}

void Player::UpdateBlink(void)
{
	// カウンターを進める
	info_.changeCatCount++;

	if (info_.isOpenEye)
	{
		// 変更タイミングに到達していなければ処理を行わない
		if (info_.changeCatCount < BRINK_COUNT_OPEN)return;

		// カウンター初期化
		info_.changeCatCount = 0;
		// 目を閉じる
		MV1SetShapeRate(render3D_->GetHandle(), 13, 1.0f);
		info_.isOpenEye = false;
	}
	else
	{
		// 変更タイミングに到達していなければ処理を行わない
		if (info_.changeCatCount < BRINK_COUNT_CLOSE)return;

		// カウンター初期化
		info_.changeCatCount = 0;
		// 目を開ける
		MV1SetShapeRate(render3D_->GetHandle(), 13, 0.0f);
		info_.isOpenEye = true;
	}
}

bool Player::InputMove(void)
{
	// 移動量
	VECTOR dir = Math::VECTOR_ZERO;

	// WASDで移動する
	if (InputManager::GetInstance()->MoveBeforeButton()) { dir = VAdd(dir, { 0.0f, 0.0f, 1.0f }); }
	if (InputManager::GetInstance()->MoveBackButton()) { dir = VAdd(dir, { 0.0f, 0.0f, -1.0f }); }
	if (InputManager::GetInstance()->MoveLeftButton()) { dir = VAdd(dir, { -1.0f, 0.0f, 0.0f }); }
	if (InputManager::GetInstance()->MoveRightButton()) { dir = VAdd(dir, { 1.0f, 0.0f, 0.0f }); }

	if (!Math::EqualsVZero(dir))
	{
		// 正規化
		dir = VNorm(dir);

		// XYZの回転行列
		// XZ平面移動にする場合は、XZの回転を考慮しないようにする
		MATRIX mat = MGetIdent();

		// カメラのY軸角度回転行列を出す
		mat = MMult(mat, MGetRotY(CameraUtility::GetCameraAngle().y));

		// 回転行列を使用して、ベクトルを回転させる
		info_.moveDir_ = VTransform(dir, mat);

		// 移動している
		return true;
	}

	// 移動していない
	return false;
}

void Player::Move(void)
{
	// 移動速度が0以下であれば処理を行わない
	if (info_.moveSpeed_ <= 0.0f)return;

	// 方向×スピードで移動量を作って、座標に足して移動
	transform_->pos_ =
		VAdd(transform_->pos_,
			VScale(info_.moveDir_, info_.moveSpeed_));
}

void Player::IsReachedDeadPos(void)
{
	// 死亡処理中は行わない
	if (stateCtrl_.state_ == PLAYER_STATE_DEAD ||
		stateCtrl_.state_ == PLAYER_STATE_END) return;

	if (transform_->pos_.y >= DAMAGE_POS_Y) return;

	// ダメージを受ける
	SetDamage(1);

	// 座標を初期化
	transform_->pos_ = {};

	// 重力も初期化
	info_.velocityY_ = 0;

	// HPが0なら
	if (info_.hp_ <= 0)
	{
		// 死亡状態へ
		ChangeState(PLAYER_STATE_DEAD);
	}
	else
	{
		// 待機状態へ
		ChangeState(PLAYER_STATE_IDLE);
	}
}

void Player::UpdateJumpBuffer(void)
{
	// ジャンプボタンが押されていたら
	if (InputManager::GetInstance()->JumpButton())
	{
		// カウントを初期化
		info_.jumpBufferCount_ = JUMP_BUFFER_FRAME;
	}
	else if (info_.jumpBufferCount_ > 0)
	{
		// カウントを減らす
		info_.jumpBufferCount_--;
	}
}

bool Player::IsJumpRequested(void)
{
	// 先行入力カウントがあるかつ、地面についていたらtrue
	return info_.jumpBufferCount_ > 0 && !info_.isJump_;
}

void Player::RotAngle(void)
{
	// 方向から角度を算出
	float targetAngle = atan2f(info_.moveDir_.x, info_.moveDir_.z);
	// 今回のモデルのY軸向きが逆なので向きを反転させる
	targetAngle += DX_PI_F;

	// 角度補間をかける
	transform_->angle_.y = Math::LerpAngle(
		transform_->angle_.y,
		targetAngle,
		ANGLE_COEFFICIENT);

	transform_->angle_.x = transform_->angle_.z = 0.0f;
}

void Player::SetDamage(int damage)
{
	// HPにダメージを与える
	info_.hp_ -= damage;

	// 球の当たり判定を行わないようタグをNONEへ
	sphereCollder_->SetCollisionTag(CollisionTag::NONE);

	// HPが0以下になったら
	if (info_.hp_ <= 0)
	{
		// 0初期化しておく
		info_.hp_ = 0;
	}
	else
	{
		// 無敵時間を設ける
		info_.invincibleTime_ = INVINCIBLE_TIME;

		// 当たり判定を行わないようタグをNONEへ
		capsuleCollder_->SetCollisionTag(CollisionTag::NONE);
	}
}

void Player::SetHitReact(VECTOR moveDir)
{
	// 吹っ飛び方向を算出のため反転
	moveDir.x *= -1.0f;
	moveDir.z *= -1.0f;

	// 前回向きを保持しておく
	info_.prevMoveDir_ = info_.moveDir_;
	// 指定された移動向きを設定
	info_.moveDir_ = moveDir;

	// 指定された移動速度を設定
	info_.moveSpeed_ = HIT_MOVE_SPEED;

	// 指定されたジャンプ力を設定
	info_.velocityY_ = HIT_JUMP_POW;

	// ダメージを受けたステートへ
	ChangeState(PLAYER_STATE_HIT);
}

void Player::AcceptNextAttackInput(void)
{
	// 攻撃ボタンが押されたかつ、次の攻撃が予約されていなかったら
	if (InputManager::GetInstance()->AttackButton() && info_.currentAttack_ == info_.nextAttack_)
	{
		// 現在の攻撃から次の攻撃を算出
		int attack = static_cast<int>(info_.nextAttack_);

		attack++;

		// 上限
		if (attack >= static_cast<int>(PLAYER_ATTACK_END))
		{
			attack = static_cast<int>(PLAYER_ATTACK_END);
		}

		// 次の攻撃を予約する
		info_.nextAttack_ = static_cast<PLAYER_ATTACK_STATE>(attack);
	}
}

void Player::StartAttack(PLAYER_ANIMATION anim)
{
	// 移動先の向きを,
	InputMove();

	// 攻撃音
	AudioManager::GetInstance()->PlaySE(SoundID::SE_ATTACK_1);

	// プレイヤーの移動速度を設定
	info_.moveSpeed_ = ATTACK_MOVE_SPEED;

	// 攻撃アニメーションを再生
	animation_->Play(static_cast<int>(anim), false);

	// 攻撃が当たったかフラグ初期化
	info_.isAttackHit_ = false;

	// 攻撃予約フラグ
	info_.currentAttack_ = info_.nextAttack_ = stateCtrl_.attackState_;
}

void Player::UpdateAttackState(float StartAttackFrame)
{
	// アニメーションが攻撃終了フレーム以上になっていたら
	if (animation_->GetStep() >= animation_->GetTotalAnimTime())
	{
		// カプセルコライダーのタグがNONEになってたら処理を行わない
		if (sphereCollder_->GetCollisionTag() == CollisionTag::NONE)return;

		// 攻撃状態を終了
		EndAttaking();
	}
	// アニメーションが攻撃開始フレーム以上になっているかつ攻撃終了フレームより小さければ
	else if (animation_->GetStep() >= StartAttackFrame && animation_->GetStep() < animation_->GetTotalAnimTime())
	{
		// 次の攻撃入力を受け付ける
		AcceptNextAttackInput();

		// カプセルコライダーのタグがNONEではなかったら処理を行わない
		if (sphereCollder_->GetCollisionTag() != CollisionTag::NONE)return;

		// 攻撃の種類が３段目だったら強攻撃へ
		if (stateCtrl_.attackState_ == PLAYER_ATTACK_3)
		{
			// カプセルコライダーのタグをプレイヤー強攻撃へ
			sphereCollder_->SetCollisionTag(CollisionTag::PLAYER_STRONG_ATTACK);
		}
		else
		{
			// カプセルコライダーのタグをプレイヤー攻撃へ
			sphereCollder_->SetCollisionTag(CollisionTag::PLAYER_ATTACK);
		}
	}
}

bool Player::OnAttackHit(void)
{
	// 攻撃が当たっていたら
	if (info_.isAttackHit_)
	{
		EndAttaking();
		// 攻撃フラグを折る
		info_.isAttackHit_ = false;
		return true;
	}

	return false;
}

void Player::EndAttaking(void)
{
	// カプセルコライダーのタグをNONEへ
	sphereCollder_->SetCollisionTag(CollisionTag::NONE);

	// 攻撃終了状態へ
	ChangeAttackState(PLAYER_ATTACK_STATE::PLAYER_ATTACK_END);
}

bool Player::IsInAssistRange(const Transform* ratTransform)
{
	// プレイヤーから敵への距離を求める
	VECTOR vec = VSub(ratTransform->pos_, transform_->pos_);
	float distanceXZ = vec.x * vec.x + vec.z * vec.z;
	float rad = ASSIST_RANGE * ASSIST_RANGE;

	// プレイヤー周辺の円内にいればtrueを返す
	return distanceXZ <= rad;
}

bool Player::IsWithinAssistAngle(const Transform* ratTransform)
{
	VECTOR vec = VSub(ratTransform->pos_, transform_->pos_);

	// XZ上の距離を算出
	float distance = std::sqrt(vec.x * vec.x + vec.z * vec.z);

	// 基準となる向き（XZのみ）
	float dirX = info_.moveDir_.x;
	float dirZ = info_.moveDir_.z;
	float dirLen = std::sqrt(dirX * dirX + dirZ * dirZ);

	if (dirLen < 0.0001f)
	{
		// 入力がないときはモデルの向きを使う
		// ※モデルのY軸向きが逆なので符号を反転している
		dirX = -std::sin(transform_->angle_.y);
		dirZ = -std::cos(transform_->angle_.y);
		dirLen = 1.0f;
	}

	dirX /= dirLen;
	dirZ /= dirLen;

	const float cosTheta =
		(vec.x * dirX + vec.z * dirZ) / distance;

	return cosTheta >= std::cos((ASSIST_ANGLE * DX_PI_F / 180.0f) * 0.5f);
}

void Player::SelectNearestTarget(void)
{
	// 最短距離
	float minDistance = FLT_MAX;
	// 候補の中から一番近いものを選ぶ
	for (const auto& transform : info_.attackAssistCandidates_)
	{
		// 自分から敵へのベクトルを求める
		VECTOR vec = VSub(transform->pos_, transform_->pos_);
		// 距離を求める
		float distance = vec.x * vec.x + vec.z * vec.z;

		// 一番距離が近いものを選ぶ
		if (distance < minDistance)
		{
			// 近かったら最短距離と決定対象を更新
			minDistance = distance;
			info_.finalCandidateTransform_ = transform;
		}
	}
}

void Player::FaceTarget(void)
{
	// 中身がなかったら処理を行わない
	if (info_.finalCandidateTransform_ == nullptr) return;

	// 相手へのベクトルを計算
	VECTOR vec = VSub(info_.finalCandidateTransform_->pos_, transform_->pos_);

	// ベクトルの正規化で単位ベクトル(方向)を取得する
	float length = sqrtf(vec.x * vec.x + vec.z * vec.z);

	if (length < 0.0001f)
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

	// 目標の角度を算出
	float targetAngle = atan2f(vec.x, vec.z);

	// 今回のモデルのY軸向きが逆なので向きを反転させる
	targetAngle += DX_PI_F;

	// 角度補間をかける
	Math::SmoothAngle(
		transform_->angle_.y,
		targetAngle,
		info_.velocityRot_,
		ANGLE_COEFFICIENT);

	transform_->angle_.x = transform_->angle_.z = 0.0f;
}

void Player::ApplyAttackAssist(void)
{
	// 前回のものを引き継がないよう初期化
	info_.velocityRot_ = 0.0f;					// 角速度
	info_.attackAssistCandidates_.clear();		// 補正対象
	info_.finalCandidateTransform_ = nullptr;	// 決定対象

	for (const auto& rat : rats_)
	{
		// 死亡していたら次の処理へ
		if (rat->GetState() == RAT_STATE_DEAD ||
			rat->GetState() == RAT_STATE_END)continue;

		// プレイヤー周辺の円内にいなければ次の処理へ
		if (!IsInAssistRange(rat->GetTransform()))continue;

		// 角度判定内に入ってなければ次の処理へ
		if (!IsWithinAssistAngle(rat->GetTransform()))continue;

		// 補正対象に追加
		info_.attackAssistCandidates_.emplace_back(rat->GetTransform());
	}

	// 中身がなければ処理終了
	if (info_.attackAssistCandidates_.empty())return;

	// 距離が近い対象を選ぶ
	SelectNearestTarget();
}

void Player::OnCollision(Collider* other)
{
	// 当たったオブジェクトが何の種類かを判断
	// 衝突したオブジェクトをタグごとに判別
	switch (other->GetCollisionTag())
	{
	case CollisionTag::ENEMY:
		// 敵本体と接触した
		break;

	case CollisionTag::ENEMY_ATTACK:
		// 敵の攻撃を受けた
		// 死亡処理に入っていたら処理を行わない
		if (stateCtrl_.state_ == PLAYER_STATE_DEAD ||
			stateCtrl_.state_ == PLAYER_STATE_END)return;

		// 被ダメージ音
		AudioManager::GetInstance()->PlaySE(SoundID::SE_PLAYER_DAMAGE);

		// ダメージ処理
		SetDamage(1);

		// 吹っ飛びリアクションをさせる
		SetHitReact(capsuleCollder_->GetCollisionInfo().normal);
		break;

	default:
		break;
	}

	// 攻撃判定の検知
	AttackOnCollision();
}

void Player::AttackOnCollision(void)
{
	// 自分の球が当たったかどうかを判断
	// 衝突したオブジェクトをタグごとに判別
	switch (sphereCollder_->GetCollisionTag())
	{
	case CollisionTag::PLAYER_ATTACK:
	case CollisionTag::PLAYER_STRONG_ATTACK:
		// 敵本体と接触した
		// 攻撃が当たったフラグを立てる
		info_.isAttackHit_ = true;
		break;

	default:
		break;
	}
}

void Player::ClampPosition(void)
{
	// 中心 -> 自分 のベクトル(高さは無視)
	VECTOR vec = VSub(transform_->pos_, tableTransform_->pos_);
	vec.y = 0.0f;

	float distance = VSize(vec);

	float radius = Table::TABLE_RADIUS - CLAMP_POS_RADIUS;

	// 範囲内なら何もしない
	if (distance <= radius) return;

	// 範囲外なら、境界上に引き戻す
	VECTOR dir = VNorm(vec);
	transform_->pos_.x = tableTransform_->pos_.x + dir.x * radius;
	transform_->pos_.z = tableTransform_->pos_.z + dir.z * radius;

	// 回避状態であれば固まってしまうため
	if (stateCtrl_.state_ == PLAYER_STATE_AVOID)
	{
		// 強制的に待機状態へ
		ChangeState(PLAYER_STATE_IDLE);
	}
}

void Player::UpdateGuideButton(void)
{
	if (InputManager::GetInstance()->GetActiveDevice() == InputManager::ActiveDevice::KEY_MOUSE)
	{
		// マウス時更新
		UpdateGuideButtonMouse();
	}
	else
	{
		// ゲームパッド時更新
		UpdateGuideButtonPad();
	}
}

void Player::UpdateGuideButtonMouse(void)
{
	for (auto& button : uiInfo_.guideMouse_)
	{
		// 押されたら表示カウント追加
		switch (button.type)
		{
		case GUIDE_TYPE::LEFT_CLICK_MOUSE:
			if (InputManager::GetInstance()->AttackButton())
			{
				button.onCount = BUTTON_GUIDE_ON_COUNT;
			}
			break;

		case GUIDE_TYPE::L_SHIFT:
			if (InputManager::GetInstance()->AvoidButton())
			{
				button.onCount = BUTTON_GUIDE_ON_COUNT;
			}
			break;

		case GUIDE_TYPE::SPACE:
			if (InputManager::GetInstance()->JumpButton())
			{
				button.onCount = BUTTON_GUIDE_ON_COUNT;
			}
			break;

		default:
			break;
		}

		// カウントが0より大きければ減らす
		if (button.onCount <= 0)continue;
		button.onCount--;
	}
}

void Player::UpdateGuideButtonPad(void)
{
	for (auto& button : uiInfo_.guidePad_)
	{
		// 押されたら表示カウント追加
		switch (button.type)
		{
		case GUIDE_TYPE::A:
			if (InputManager::GetInstance()->JumpButton())
			{
				button.onCount = BUTTON_GUIDE_ON_COUNT;
			}
			break;
		case GUIDE_TYPE::X:
			if (InputManager::GetInstance()->AttackButton())
			{
				button.onCount = BUTTON_GUIDE_ON_COUNT;
			}
			break;
		case GUIDE_TYPE::LB:
			if (InputManager::GetInstance()->IsPadBtnTrgDown(InputManager::JOYPAD_NO::PAD1, InputManager::JOYPAD_BTN::LB))
			{
				button.onCount = BUTTON_GUIDE_ON_COUNT;
			}
			break;
		case GUIDE_TYPE::RB:
			if (InputManager::GetInstance()->IsPadBtnTrgDown(InputManager::JOYPAD_NO::PAD1, InputManager::JOYPAD_BTN::RB))
			{
				button.onCount = BUTTON_GUIDE_ON_COUNT;
			}
			break;
		default:
			break;
		}

		// カウントが0より大きければ減らす
		if (button.onCount <= 0)continue;
		button.onCount--;
	}
}

void Player::DrawHP(void)
{
	// HP描画
	DrawRotaGraph(
		HP_UI_DEAW_SIZE_X / 2,
		Application::SCREEN_SIZE_Y - HP_UI_DEAW_SIZE_Y / 2,
		HP_UI_DEAW_RATE,
		0.0,
		uiInfo_.hpImage_[info_.hp_],
		true);
}

void Player::DrawButtonGuide(void)
{
	// 攻撃ガイド描画
	DrawRotaGraph(
		ATTACK_BUTTON_GUIDE_UI_POS_X,
		ATTACK_BUTTON_GUIDE_UI_POS_Y,
		0.4,
		0.0,
		uiInfo_.attackImage_,
		true);

	// ジャンプガイド描画
	DrawRotaGraph(
		JUMP_BUTTON_GUIDE_UI_POS_X,
		JUMP_BUTTON_GUIDE_UI_POS_Y,
		0.4,
		0.0,
		uiInfo_.jumpImage_,
		true);

	// 回避ガイド描画
	DrawRotaGraph(
		AVOID_BUTTON_GUIDE_UI_POS_X,
		AVOID_BUTTON_GUIDE_UI_POS_Y,
		0.4,
		0.0,
		uiInfo_.avoidImage_,
		true);

	// 回避クールタイムがあれば
	if (info_.avoidCoolTime_ > 0)
	{
		// 回避ガイドの上にクールタイム描画
		DrawRotaGraph(
			AVOID_BUTTON_GUIDE_UI_POS_X,
			AVOID_BUTTON_GUIDE_UI_POS_Y,
			0.4,
			0.0,
			uiInfo_.coolTimeImage_,
			true);

		// 残り秒数を表示
		int i = info_.avoidCoolTime_ / 60 + 1;
		DrawFormatStringToHandle(
			AVOID_BUTTON_GUIDE_UI_POS_X - FONT_OFFSET_X,
			AVOID_BUTTON_GUIDE_UI_POS_Y - FONT_OFFSET_Y,
			0xffffff,
			uiInfo_.font_,
			"%d",
			i);
	}

	if (InputManager::GetInstance()->GetActiveDevice() == InputManager::ActiveDevice::KEY_MOUSE)
	{
		// ボタンガイド描画マウス
		DrawButtonGuideMouse();
	}
	else
	{
		// ボタンガイド描画ゲームパッド
		DrawButtonGuidePad();
	}
}

void Player::DrawButtonGuideMouse(void)
{
	// 全てのボタンを描画
	for (auto& button : uiInfo_.guideMouse_)
	{
		// オンカウントが0より大きければ
		if (button.onCount > 0)
		{
			// On画像
			DrawRotaGraph(button.x, button.y, 0.5f, 0.0f, button.graphHandleOn, true);
		}
		else
		{
			// Off画像
			DrawRotaGraph(button.x, button.y, 0.5f, 0.0f, button.graphHandleOff, true);
		}
	}
}

void Player::DrawButtonGuidePad(void)
{
	// 全てのボタンを描画
	for (auto& button : uiInfo_.guidePad_)
	{
		// オンカウントが0より大きければ
		if (button.onCount > 0)
		{
			// On画像
			DrawRotaGraph(button.x, button.y, 0.5f, 0.0f, button.graphHandleOn, true);
		}
		else
		{
			// Off画像
			DrawRotaGraph(button.x, button.y, 0.5f, 0.0f, button.graphHandleOff, true);
		}
	}
}

#ifdef _DEBUG
void Player::DebugDraw2D(void)
{
	// プレイヤー座標表示
	DrawFormatString(20,
		300,
		0xff0000,
		"プレイヤー座標 : %.f,%.f,%.f",
		transform_->pos_.x, transform_->pos_.y, transform_->pos_.z);
}
void Player::DebugDraw3D(void)
{
	// 攻撃補正範囲の描画
	DrawSphere3D(
		transform_->pos_,
		ASSIST_RANGE,
		16,
		0x0000ff,
		0x0000ff,
		false
	);

	// 範囲外用の描画
	DrawSphere3D(
		transform_->pos_,
		CLAMP_POS_RADIUS,
		16,
		0x00ff00,
		0x00ff00,
		false
	);
}
#endif // _DEBUG

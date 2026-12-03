#include <DxLib.h>

#include "../../../Input/InputManager.h"
#include "../../../Audio/AudioManager.h"
#include "../../SceneManager.h"
#include "../Title/TitleScene.h"
#include "../../../Input/MouseCursor/MouseCursor.h"
#include "../../../Object/ObjectManager.h"
#include "../../../Object/Tag.h"
#include "../../../Object/Camera/Camera.h"
#include "../../../Object/Camera/CameraUtility.h"
#include "../../../Object/Enemy/ClearRat/ClearRat.h"
#include "../../../Object/Player/ClearPlayer/ClearPlayer.h"

#include "GameClear.h"

namespace
{
	// スクロール量
	constexpr int SCROLL_SPEED = 1;

	// アルファ値
	constexpr int ALPHA_STEP = 10;

	// 最大アルファ値
	constexpr int ALPHA_MAX = 255;

	// 画像のYサイズ
	constexpr int IMAGE_SIZE_Y = 3600;

	// エンドロールのY軸リミット値
	constexpr int LIMIT_Y = Application::SCREEN_SIZE_Y - IMAGE_SIZE_Y;

	// スキップ画像のサイズ
	constexpr int SKIP_IMAGE_SIZE = 120;

	// スキップ時間の最大値
	constexpr float MAX_SKIP_TIME = 120.0f;

	// スキップ画像の位置
	constexpr int SKIP_POS_X = Application::SCREEN_SIZE_X - SKIP_IMAGE_SIZE;
	constexpr int SKIP_POS_Y = Application::SCREEN_SIZE_Y - SKIP_IMAGE_SIZE;

	// ゲージの位置
	constexpr int GAUGE_POS_X = Application::SCREEN_SIZE_X - SKIP_IMAGE_SIZE / 2;
	constexpr int GAUGE_POS_Y = Application::SCREEN_SIZE_Y - SKIP_IMAGE_SIZE / 2;

	// ゲージの最大値
	constexpr float GAUGE_MAX_PERCENT = 100.0f;
	// ゲージの開始位置
	constexpr double GAUGE_START_PERCENT = 0.0;

	// スクロール後、タイトルへ行くまでの待ち時間
	constexpr int WAIT_END_TIME = 120;

	// カメラの設定
	constexpr VECTOR CAMERA_POS = { -480.0f, 300.0f, -600.0f };
	constexpr VECTOR CAMERA_ANGLE = { 0.0f, 0.0f, 0.0f };

	// ネズミの設定
	constexpr VECTOR RAT_POS = { 0.0f, 0.0f, 0.0f };
	constexpr VECTOR RAT_ANGLE = { 0.0f, -70.0f * DX_PI_F / 180.0f, 0.0f };
	constexpr VECTOR RAT_SCALE = { 2.0f, 2.0f, 2.0f };
	constexpr RAT_ANIMATION RAT_ANIM = RAT_ANIMATION::MOVE;

	// プレイヤーの設定
	constexpr VECTOR PLAYER_POS = { -200.0f, 0.0f, 0.0f };
	constexpr VECTOR PLAYER_ANGLE = { 0.0f, -80.0f * DX_PI_F / 180.0f, 0.0f };
	constexpr VECTOR PLAYER_SCALE = { 4.0f, 4.0f, 4.0f };
	constexpr PLAYER_ANIMATION PLAYER_ANIM = PLAYER_ANIMATION::RUN;

	// 汗の画像
	constexpr int SWEAT_SIZE_X = 694;
	constexpr int SWEAT_SIZE_Y = 621;
	constexpr int SWEAT_NUM_X = 5;
	constexpr int SWEAT_NUM_Y = 2;
}

GameClear::GameClear(void)
{
	// マウスの表示する
	MouseCursor::GetInstance()->SetMouseDraw(true);
}

GameClear::~GameClear(void)
{
}

void GameClear::Init(void)
{
	// オブジェクトマネージャー初期化
	objectManager_->Init();

	// BGM再生
	AudioManager::GetInstance()->PlayBGM(SoundID::BGM_GAMECLEAR, true, 120);
}

void GameClear::Load(void)
{
	// オブジェクトマネージャーの生成
	objectManager_ = new ObjectManager();

	// カメラの作成
	CameraCreate();

	// プレイヤー・ネズミの作成
	ClearRatCreate();
	ClearPlayerCreate();

	// 各オブジェクトのロード
	objectManager_->Load();

	// 画像の読み込み
	LoadImages();

	AudioManager::GetInstance()->LoadSceneSound(LoadScene::GAME_CLEAR);
}

void GameClear::LoadEnd(void)
{
	Init();

	// 参照がほしいクラスにポインタを渡す
	SetUp();
}

void GameClear::Update(void)
{
	switch (state_)
	{
	case GameClear::STATE::WAIT_ACROLL:
		waitTimer_++;
		if (waitTimer_ >= WAIT_END_TIME)
		{
			waitTimer_ = 0;
			state_ = STATE::SCROLL;
		}
		break;

	case GameClear::STATE::SCROLL:
		// 早送りボタンを押されていたらスクロール速度を上げる
		if(InputManager::GetInstance()->FastForwardButton())
					{
			scrollY_ -= SCROLL_SPEED * 3;
		}
		else
		{
			scrollY_ -= SCROLL_SPEED;
		}

		// 画像の最大値まで来たら
		if (scrollY_ <= LIMIT_Y)
		{
			// 終了へ
			scrollY_ = LIMIT_Y;
			state_ = STATE::WAIT_END;
		}

		// スキップ処理
		UpdateSkip();
		break;

	case GameClear::STATE::WAIT_END:
		waitTimer_++;
		if (waitTimer_ >= WAIT_END_TIME)
		{
			// タイトルシーンへ
			SceneManager::GetInstance()->NextChangeScene(std::make_shared<TitleScene>(), TITLE);
			return;
		}
		break;

	default:
		break;
	}

	// オブジェクトの更新
	objectManager_->Update();

	// 汗画像変更処理
	sweatCounter_++;
	nowSweatImage_ = sweatCounter_ / 5;
	// 最大値を超えたら
	if (nowSweatImage_ > SWEAT_NUM)
	{
		// 初期化
		sweatCounter_ = 0;
		nowSweatImage_ = 0;
	}
}

void GameClear::Draw(void)
{
	// エンドロール表示
	DrawGraph(0, scrollY_, backImage_, true);

	// オブジェクトの描画前
	objectManager_->PreDraw();

	// オブジェクトの3D描画
	objectManager_->Draw3D();

	// オブジェクトの2D描画
	objectManager_->Draw2D();

	// 汗の画像
	DrawRotaGraph(
		Application::SCREEN_SIZE_X - 180,
		Application::SCREEN_SIZE_Y - 170,
		0.1,
		0.0,
		sweatImage_[nowSweatImage_],
		true,
		true);

	// アルファ値を設定
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);

	// スキップボタン表示
	float rate = (static_cast<float>(skipTimer_) / MAX_SKIP_TIME) * GAUGE_MAX_PERCENT;
	DrawCircleGauge(GAUGE_POS_X, GAUGE_POS_Y, rate, skipGauge_, GAUGE_START_PERCENT);
	DrawGraph(SKIP_POS_X, SKIP_POS_Y, skipImage_, true);

	// アルファ値を元に戻す
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void GameClear::Release(void)
{
	// 画像開放
	DeleteGraph(backImage_);
	DeleteGraph(skipImage_);
	DeleteGraph(skipGauge_);
	for (int i = 0; i < SWEAT_NUM; i ++)
	{
		DeleteGraph(sweatImage_[i]);
	}

	// オブジェクトマネージャー削除
	delete objectManager_;
	objectManager_ = nullptr;

	AudioManager::GetInstance()->DeleteSceneSound(LoadScene::GAME_CLEAR);
}

void GameClear::CameraCreate(void)
{
	// カメラ生成
	auto cameraObj = objectManager_->CreateObject();

	// タグの付与
	cameraObj->SetTagAndPriority(TAG_3D::CAMERA);

	// カメラコンポーネントの付与
	auto camera = cameraObj->AddComponent<Camera>();
}

void GameClear::ClearRatCreate(void)
{
	// ネズミ生成
	auto rat = objectManager_->CreateObject();

	// タグを付与
	rat->SetTagAndPriority(TAG_3D::RAT);

	// ネズミ機能セット
	rat->AddComponent<ClearRat>();
}

void GameClear::ClearPlayerCreate(void)
{
	// プレイヤー生成
	auto player = objectManager_->CreateObject();

	// タグを付与
	player->SetTagAndPriority(TAG_3D::PLAYER);

	// プレイヤー機能セット
	player->AddComponent<ClearPlayer>();
}

void GameClear::SetUp(void)
{
	// カメラ
	auto camera = objectManager_->FindComponentWithTag<Camera>(TAG_3D::CAMERA);
	camera->ChangeMode(Camera::MODE::FIXED, CAMERA_POS, CAMERA_ANGLE);
	// カメラユーティリティにカメラのポインタを渡す
	CameraUtility::SetCameraPoint(camera);

	// ネズミ
	auto rat = objectManager_->FindComponentWithTag<ClearRat>(TAG_3D::RAT);
	rat->SetParam(RAT_POS, RAT_ANGLE, RAT_SCALE, RAT_ANIM);

	// プレイヤー
	auto player = objectManager_->FindComponentWithTag<ClearPlayer>(TAG_3D::PLAYER);
	player->SetParam(PLAYER_POS, PLAYER_ANGLE, PLAYER_SCALE, PLAYER_ANIM);
}

void GameClear::LoadImages(void)
{
	//　背景画像
	backImage_ = LoadGraph("Data/Image/GameClear/menu.png");
	// スキップ画像
	skipImage_ = LoadGraph("Data/Image/Game/skip.png");
	// スキップゲージ画像
	skipGauge_ = LoadGraph("Data/Image/Game/skipGauge.png");
	// 汗の画像
	LoadDivGraph(
		"Data/Image/GameClear/sweat.png",
		SWEAT_NUM,
		SWEAT_NUM_X,
		SWEAT_NUM_Y,
		SWEAT_SIZE_X,
		SWEAT_SIZE_Y,
		sweatImage_);
}

void GameClear::UpdateSkip(void)
{
	// スキップ処理を1秒以上押されたら、タイトルに遷移
	if (skipTimer_ >= MAX_SKIP_TIME)
	{
		// タイトルシーンへ
		SceneManager::GetInstance()->NextChangeScene(std::make_shared<TitleScene>(), TITLE);
		return;
	}

	// 一定までスペースキーを押したらイベントシーンをスキップする
	if (InputManager::GetInstance()->SkipButton())
	{
		skipTimer_++;	// ボタンが押されるとスキップカウンターをカウントさせる

		alpha_ += ALPHA_STEP;
		if (alpha_ >= ALPHA_MAX)
		{
			alpha_ = ALPHA_MAX;
		}
	}
	else
	{
		skipTimer_ = 0.0f;	// ボタンが離されたら、カウンターを0にする

		alpha_ -= ALPHA_STEP;
		if (alpha_ <= 0)
		{
			alpha_ = 0;
		}
	}
}

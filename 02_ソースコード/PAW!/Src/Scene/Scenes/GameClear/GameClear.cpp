#include "GameClear.h"

#include <DxLib.h>

#include "../../../Input/InputManager.h"
#include "../../../Audio/AudioManager.h"
#include "../../SceneManager.h"
#include "../Title/TitleScene.h"
#include "../../../Input/MouseCursor/MouseCursor.h"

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
}

void GameClear::Load(void)
{
	handle_ = LoadGraph("Data/Image/GameClear/menu.png");
	// スキップ画像のハンドルを読み込む
	skipHandle_ = LoadGraph("Data/Image/Game/skip.png");
	// スキップゲージの画像を読み込む
	skipGauge_ = LoadGraph("Data/Image/Game/skipGauge.png");

	//AudioManager::GetInstance()->LoadSceneSound(LoadScene::GAME_CLEAR);
}

void GameClear::LoadEnd(void)
{
	Init();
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
		scrollY_ -= SCROLL_SPEED;

		if (scrollY_ <= LIMIT_Y)
		{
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
}

void GameClear::Draw(void)
{
	// エンドロール表示
	DrawGraph(0, scrollY_, handle_, true);

	// アルファ値を設定
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);

	// スキップボタン表示
	float rate = (static_cast<float>(skipTimer_) / MAX_SKIP_TIME) * GAUGE_MAX_PERCENT;
	DrawCircleGauge(GAUGE_POS_X, GAUGE_POS_Y, rate, skipGauge_, GAUGE_START_PERCENT);
	DrawGraph(SKIP_POS_X, SKIP_POS_Y, skipHandle_, true);

	// アルファ値を元に戻す
	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
}

void GameClear::Release(void)
{
	// 画像開放
	DeleteGraph(handle_);
	DeleteGraph(skipHandle_);
	DeleteGraph(skipGauge_);

	//AudioManager::GetInstance()->DeleteSceneSound(LoadScene::GAME_CLEAR);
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

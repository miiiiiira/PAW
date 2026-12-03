#include <DxLib.h>

#include "../../../Input/InputManager.h"
#include "../../../Audio/AudioManager.h"
#include "../../SceneManager.h"
#include "../../../Collision/CollisionMath.h"
#include "../Game/GameScene.h"
#include "../Title/TitleScene.h"
#include "../../../Input/MouseCursor/MouseCursor.h"
#include "../../../Object/UI/Paw/Paw.h"
#include "../../../Object/ObjectManager.h"
#include "../../../Object/Tag.h"
#include "../../../Object/Camera/Camera.h"
#include "../../../Object/Camera/CameraUtility.h"
#include "../../../Object/Enemy/ClearRat/ClearRat.h"
#include "../../../Object/Stage/Table/Table.h"

#include "GameOver.h"

namespace
{
	// 画像サイズ
	constexpr int IMAGE_SIZE_X = 400;
	constexpr int IMAGE_SIZE_Y = 75;

	// CONTINUE
	constexpr float CONTINUE_POS_X = Application::SCREEN_SIZE_X / 2;
	constexpr float CONTINUE_POS_Y = Application::SCREEN_SIZE_Y / 2 + 180.0f;

	// TITLE
	constexpr float TITLE_POS_X = Application::SCREEN_SIZE_X / 2;
	constexpr float TITLE_POS_Y = Application::SCREEN_SIZE_Y / 2 + 280.0f;

	// 肉球のオフセット値
	constexpr float PAW_OFFSET_X = 240.0f;

	// カメラの設定
	constexpr VECTOR CAMERA_POS = { 0.0f, 60.0f, -300.0f };
	constexpr VECTOR CAMERA_ANGLE = { 0.0f, 0.0f, 0.0f };

	// ネズミの設定
	constexpr int CREATE_RAT_NUM = 3;
	// 座標
	constexpr VECTOR RAT_POS_1 = { -100.0f, 0.0f,60.0f };
	constexpr VECTOR RAT_POS_2 = { 0.0f, 0.0f, 0.0f };
	constexpr VECTOR RAT_POS_3 = { 100.0f, 0.0f, 60.0f };
	// 角度
	constexpr VECTOR RAT_ANGLE_1 = { 0.0f, 0.0f, 0.0f };
	constexpr VECTOR RAT_ANGLE_2 = { 0.0f, 0.0f, 0.0f };
	constexpr VECTOR RAT_ANGLE_3 = { 0.0f, 0.0f, 0.0f };
	// 大きさ
	constexpr VECTOR RAT_SCALE_1 = { 2.0f, 2.0f, 2.0f };
	constexpr VECTOR RAT_SCALE_2 = { 2.0f, 2.0f, 2.0f };
	constexpr VECTOR RAT_SCALE_3 = { 2.0f, 2.0f, 2.0f };
	// アニメーション
	constexpr RAT_ANIMATION RAT_ANIM_1 = RAT_ANIMATION::SUPPORT;
	constexpr RAT_ANIMATION RAT_ANIM_2 = RAT_ANIMATION::IDLE;
	constexpr RAT_ANIMATION RAT_ANIM_3 = RAT_ANIMATION::SUPPORT2;

	// テーブルの設定
	constexpr VECTOR TABLE_POS = { 0.0f, 0.0f, 1800.0f };
	constexpr VECTOR TABLE_SCALE = { 1.0f, 1.0f, 1.0f };
}

GameOver::GameOver(void)
{
	// マウスの表示する
	MouseCursor::GetInstance()->SetMouseDraw(true);
}

GameOver::~GameOver(void)
{
}

void GameOver::Init(void)
{
	// 現在の選択タイプを初期化
	currentType_ = BUTTON_TYPE::NONE;

	// テーブルの初期設定
	auto table = objectManager_->FindComponentWithTag<Table>(TAG_3D::STAGE);
	table->SetModelPath("Data/Model/Object/Table/GameOverTable.mv1");

	// オブジェクトマネージャー初期化
	objectManager_->Init();

	// BGMを再生する
	AudioManager::GetInstance()->PlayBGM(SoundID::BGM_GAMEOVER, true);
}

void GameOver::Load(void)
{
	// オブジェクトマネージャーの生成
	objectManager_ = new ObjectManager();

	// カメラの作成
	CameraCreate();

	// ネズミの作成
	for (int i = 0; i < CREATE_RAT_NUM; i++)
	{
		ClearRatCreate();
	}

	// テーブルの作成
	ClearTableCreate();

	// 各オブジェクトのロード
	objectManager_->Load();

	// 画像を読み込み
	LoadImages();

	// サウンドを読み込み
	AudioManager::GetInstance()->LoadSceneSound(LoadScene::GAME_OVER);
}

void GameOver::LoadEnd(void)
{
	// 初期化
	Init();

	// 参照がほしいクラスにポインタを渡す
	SetUp();
}

void GameOver::Update(void)
{
	// 選択処理
	SelectUpdate();

	// 肉球の更新
	Paw::GetInstance()->Update();

	// オブジェクトの更新
	objectManager_->Update();

	// 種類が選択されていない場合、処理を行わない
	if (currentType_ == BUTTON_TYPE::NONE) return;

	switch (currentType_)
	{
	case GameOver::BUTTON_TYPE::CONTINUE:
		UpdateContinue();
		return;

		break;
	case GameOver::BUTTON_TYPE::TITLE:
		UpdateTitle();
		return;

		break;
	default:
		break;
	}
}

void GameOver::Draw(void)
{
	// 背景とゲームオーバー画像を描画
	DrawGraph(0, 0, handle_, true);

	// オブジェクトの描画前
	objectManager_->PreDraw();

	// オブジェクトの3D描画
	objectManager_->Draw3D();

	// オブジェクトの2D描画
	objectManager_->Draw2D();

	DrawGraph(0, 0, gameOverhandle_, true);

	// 全てのボタンを描画
	for (const auto& button : buttons_)
	{
		// 選択されているボタン
		if (button.type == currentType_)
		{
			DrawRotaGraphF(button.x, button.y, 1.0f, 0.0f, button.graphHandleOn, true);
			// ゲームオーバーだったら
			if (SceneManager::GetInstance()->GetNowSceneTag() == SCENE_TAG::OVER)
			{
				// 肉球描画
				Paw::GetInstance()->DrawF(button.x - PAW_OFFSET_X, button.y);
			}
		}
		// 選択されていないボタン
		else
		{
			DrawRotaGraphF(button.x, button.y, 1.0f, 0.0f, button.graphHandleOff, true);
		}
	}
}

void GameOver::Release(void)
{
	// 画像の解放
	DeleteGraph(handle_);
	DeleteGraph(gameOverhandle_);

	for (const auto& button : buttons_)
	{
		DeleteGraph(button.graphHandleOff);
		DeleteGraph(button.graphHandleOn);
	}
	buttons_.clear();

	// オブジェクトマネージャー削除
	delete objectManager_;
	objectManager_ = nullptr;

	// サウンドの解放
	AudioManager::GetInstance()->DeleteSceneSound(LoadScene::GAME_OVER);
}

void GameOver::CameraCreate(void)
{
	// カメラ生成
	auto cameraObj = objectManager_->CreateObject();

	// タグの付与
	cameraObj->SetTagAndPriority(TAG_3D::CAMERA);

	// カメラコンポーネントの付与
	auto camera = cameraObj->AddComponent<Camera>();
}

void GameOver::ClearRatCreate(void)
{
	// ネズミ生成
	auto rat = objectManager_->CreateObject();

	// タグを付与
	rat->SetTagAndPriority(TAG_3D::RAT);

	// ネズミ機能セット
	rat->AddComponent<ClearRat>();
}

void GameOver::ClearTableCreate(void)
{
	// テーブルの生成
	auto table = objectManager_->CreateObject();

	// タグを付与
	table->SetTagAndPriority(TAG_3D::STAGE);

	// テーブルの付与
	table->AddComponent<Table>();
}

void GameOver::SetUp(void)
{
	// カメラ
	auto camera = objectManager_->FindComponentWithTag<Camera>(TAG_3D::CAMERA);
	camera->ChangeMode(Camera::MODE::FIXED, CAMERA_POS, CAMERA_ANGLE);
	// カメラユーティリティにカメラのポインタを渡す
	CameraUtility::SetCameraPoint(camera);

	// ネズミ
	auto rats = objectManager_->FindComponentWithTagAll<ClearRat>(TAG_3D::RAT);
	rats[0]->SetParam(RAT_POS_1, RAT_ANGLE_1, RAT_SCALE_1, RAT_ANIM_1);
	rats[1]->SetParam(RAT_POS_2, RAT_ANGLE_2, RAT_SCALE_2, RAT_ANIM_2);
	rats[2]->SetParam(RAT_POS_3, RAT_ANGLE_3, RAT_SCALE_3, RAT_ANIM_3);

	// テーブル
	auto table = objectManager_->FindComponentWithTag<Table>(TAG_3D::STAGE);
	table->SetParam(TABLE_POS, TABLE_SCALE);
}

void GameOver::LoadImages(void)
{
	// ゲームオーバー画像
	handle_ = LoadGraph("Data/Image/GameOver/back.png");
	gameOverhandle_ = LoadGraph("Data/Image/GameOver/gameOver.png");

	// CONTINUE画像
	buttons_.push_back({
		BUTTON_TYPE::CONTINUE,
		LoadGraph("Data/Image/GameOver/Button/ContinueOff.png"),
		LoadGraph("Data/Image/GameOver/Button/ContinueOn.png"),
		CONTINUE_POS_X,CONTINUE_POS_Y,
		IMAGE_SIZE_X,IMAGE_SIZE_Y });
	// TITLE画像
	buttons_.push_back({
		BUTTON_TYPE::TITLE,
		LoadGraph("Data/Image/GameOver/Button/TitleOff.png"),
		LoadGraph("Data/Image/GameOver/Button/TitleOn.png"),
		TITLE_POS_X, TITLE_POS_Y,
		IMAGE_SIZE_X,IMAGE_SIZE_Y });
}

void GameOver::SelectUpdate(void)
{
	// 前回の選択物を入れておく
	BUTTON_TYPE prevType = currentType_;

	if (InputManager::GetInstance()->GetActiveDevice() == InputManager::ActiveDevice::KEY_MOUSE)
	{
		// マウス選択
		MouseSelect();
	}
	else
	{
		// パッド選択
		PadSelect();
	}

	// 中身がNONじゃないかつ、選択物が変わっていたら
	if (currentType_ != BUTTON_TYPE::NONE
		&& currentType_ != prevType)
	{
		// ボタンに乗ったサウンドを出す
		AudioManager::GetInstance()->PlaySE(SoundID::SYS_SELECT_ON);

		// 肉球のサイズ変化用の値をリセット
		Paw::GetInstance()->ResetValue();
	}
}

void GameOver::MouseSelect(void)
{
	BUTTON_TYPE nextType = BUTTON_TYPE::NONE;

	// 衝突判定
	for (const auto& button : buttons_)
	{
		// 当たっていたら
		if (Collision::HitMouseImg2Box(
			{ button.x - static_cast<float>(button.sizeX / 2),
			button.y - static_cast<float>(button.sizeY / 2) },
			static_cast<float>(button.sizeX),
			static_cast<float>(button.sizeY)))
		{
			// 選択している種類へ変更
			nextType = button.type;
			break;
		}
	}

	// 選択している種類を反映
	currentType_ = nextType;
}

void GameOver::PadSelect(void)
{
	// 現在選択しているメニュー
	int current = static_cast<int>(currentType_);

	// 上が押されたら
	if (InputManager::GetInstance()->SelectUpPad())
	{
		// メニューを上に移動
		current--;
	}
	// 下が押されたら
	else if (InputManager::GetInstance()->SelectDownPad())
	{
		// メニューを下に移動
		current++;
	}

	// 移動先をキャスト
	BUTTON_TYPE next = static_cast<BUTTON_TYPE>(current);

	// 下限設定
	if (next <= BUTTON_TYPE::NONE)
	{
		next = BUTTON_TYPE::CONTINUE;
	}

	// 上限設定
	if (next >= BUTTON_TYPE::MAX)
	{
		next = BUTTON_TYPE::TITLE;
	}

	// メニューを切り替える
	currentType_ = next;
}

void GameOver::UpdateContinue(void)
{
	// 決定ボタンを押されたら
	if (InputManager::GetInstance()->DecideButton())
	{
		// ボタン押下のSEを流す
		AudioManager::GetInstance()->PlaySE(SoundID::SYS_BUTTON);

		// ゲームシーンへ
		SceneManager::GetInstance()->NextChangeScene(std::make_shared<GameScene>(), GAME);
	}
}

void GameOver::UpdateTitle(void)
{
	// 決定ボタンを押されたら
	if (InputManager::GetInstance()->DecideButton())
	{
		// ボタン押下のSEを流す
		AudioManager::GetInstance()->PlaySE(SoundID::SYS_BUTTON);

		// タイトルシーンへ
		SceneManager::GetInstance()->NextChangeScene(std::make_shared<TitleScene>(), TITLE);
	}
}

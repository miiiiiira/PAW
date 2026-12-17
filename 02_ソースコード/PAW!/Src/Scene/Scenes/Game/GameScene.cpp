#include <algorithm>
#include <EffekseerForDXLib.h>

#include "../../../Application.h"
#include "../../../Input/InputManager.h"
#include "../../../Audio/AudioManager.h"
#include "../../SceneManager.h"
#include "../GameClear/GameClear.h"
#include "../GameOver/GameOver.h"
#include "../Pause/Pause.h"
#include "../../../Collision/CollisionMath.h"
#include "../../../Collision/CollisionManager.h"
#include "../../../Input/MouseCursor/MouseCursor.h"
#include "../../../Math/Math.h"
#include "../../../Object/ObjectManager.h"
#include "../../../Object/Tag.h"
#include "../../../Object/Player/Player.h"
#include "../../../Object/Enemy/Rat/Rat.h"
#include "../../../Object/Enemy/CatRobot/CatRobot.h"
#include "../../../Object/Camera/Camera.h"
#include "../../../Object/Camera/CameraUtility.h"
#include "../../../Object/Enemy/EnemyCommander.h"
#include "../../../Object/Stage/Table/Table.h"
#include "../../../Object/Stage/Floor/Floor.h"
#include "../../../Object/Stage/SkyDome/SkyDome.h"
#include "../../../Object/Enemy/Wave/WaveManager.h"
#include "../../../Object/Enemy/Wave/Wave1.h"
#include "../../../Object/Enemy/Wave/Wave2.h"
#include "../../../Object/Enemy/Wave/Wave3.h"
#include "../../../Object/Enemy/Wave/Wave4.h"
#include "../../../Object/Enemy/Wave/WaveEvent.h"
#include "../../../Object/UI/DangerIndicator/DangerIndicator.h"
#include "../../../Graphics/EffectResManager.h"
#include "../../../Object/Enemy/Wave/WaveFirstEvent.h"

#include "GameScene.h"

namespace
{
	// 生成するネズミの数
	constexpr int CREATE_RAT_NUM = 4;
}

GameScene::GameScene(void)
{
	// マウスの表示を消す
	MouseCursor::GetInstance()->SetMouseDraw(false);
}

GameScene::~GameScene(void)
{
}

void GameScene::Init(void)
{
	// オブジェクトマネージャー初期化
	objectManager_->Init();

	// 敵司令官の初期化
	// ネズミの参照を渡す
	auto rats = objectManager_->FindComponentWithTagAll<Rat>(TAG_3D::RAT);
	auto catRobot = objectManager_->FindComponentWithTag<CatRobot>(TAG_3D::CAT_ROBOT);
	enemyCommander_->Init(rats,catRobot);

	auto camera = objectManager_->FindComponentWithTag<Camera>(TAG_3D::CAMERA);
	auto player = objectManager_->FindComponentWithTag<Player>(TAG_3D::PLAYER);

	// ウェーブの作成・各ウェーブの追加
	WaveManager::CreateInstance();

	switch (SceneManager::GetInstance()->GetWaveTag())
	{
	case WAVE_TAG::WAVE_FIRST_EVENT:
	case WAVE_TAG::WAVE_1:
		WaveManager::GetInstance().AddWave(std::make_unique<WaveFirstEvent>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<Wave1>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<Wave2>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<Wave3>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<Wave4>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<WaveEvent>(), player, rats, catRobot, camera);
		break;

	case WAVE_TAG::WAVE_2:
		WaveManager::GetInstance().AddWave(std::make_unique<Wave2>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<Wave3>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<Wave4>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<WaveEvent>(), player, rats, catRobot, camera);
		break;

	case WAVE_TAG::WAVE_3:
		WaveManager::GetInstance().AddWave(std::make_unique<Wave3>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<Wave4>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<WaveEvent>(), player, rats, catRobot, camera);
		break;

	case WAVE_TAG::WAVE_4:
		WaveManager::GetInstance().AddWave(std::make_unique<Wave4>(), player, rats, catRobot, camera);
		WaveManager::GetInstance().AddWave(std::make_unique<WaveEvent>(), player, rats, catRobot, camera);
		break;

	case WAVE_TAG::NONE:
	case WAVE_TAG::WAVE_EVENT:
	case WAVE_TAG::MAX:
		break;
	default:
		break;
	}

	// 危険表示器の初期化
	indicator_->Init();
}

void GameScene::Load(void)
{
	// オブジェクトマネージャーの生成
	objectManager_ = new ObjectManager();

	// カメラの作成
	CameraCreate();

	// プレイヤーの作成
	PlayerCreate();

	// ネズミの作成
	for (int i = 0; i < CREATE_RAT_NUM; ++i)
	{
		RatCreate();
	}

	// 猫ロボットの作成
	CatRobotCreate();

	// ステージの作成
	StageCreate();

	// 各オブジェクトのロード
	objectManager_->Load();

	// 当たり判定のマネジャー生成
	CollisionManager::CreateInstance();

	// 敵司令官の生成
	enemyCommander_ = new EnemyCommander();

	// 危険表示器の生成
	auto catRobot = objectManager_->FindComponentWithTag<CatRobot>(TAG_3D::CAT_ROBOT);
	indicator_ = new DangerIndicator(*catRobot);
	indicator_->Load();

	// サウンド読みこみ
	AudioManager::GetInstance()->LoadSceneSound(LoadScene::GAME);

	// エフェクト管理初期化
	EffectResManager::CreateInstance();
}

void GameScene::LoadEnd(void)
{
	// エフェクシアが非同期ロードに対応していないためここでロード
	EffectResManager::GetInstance()->Load();

	Init();

	// 参照がほしいクラスにポインタを渡す
	SetUp();
}

void GameScene::Update(void)
{
#ifdef _DEBUG
	if (InputManager::GetInstance()->IsTrgDown(KEY_INPUT_C))
	{
		// ステージクリアにする
		SceneManager::GetInstance()->TrueGameClear();
	}

	if (InputManager::GetInstance()->IsTrgDown(KEY_INPUT_O))
	{
		// ゲームオーバーにする
		SceneManager::GetInstance()->TrueGameOver();
	}
#endif // _DEBUG

	// 敵司令官の更新
	enemyCommander_->Update();

	// 危険表示器の更新
	indicator_->Update();

	// 毎フレーム登録をリセット
	CollisionManager::GetInstance()->Clear();

	// オブジェクトの更新
	objectManager_->Update();

	// 全ての登録コライダーを検査
	CollisionManager::GetInstance()->CheckAll();

	// ウェーブの更新
	WaveManager::GetInstance().Update();

	// WAVEが最終段階かつ、敵全てが死亡していたら
	if (WaveManager::GetInstance().AllCleared())
	{
		// ゲームクリアに遷移
		SceneManager::GetInstance()->TrueGameClear();
	}

	// Effekseerにより再生中のエフェクトを更新する
	UpdateEffekseer3D();

	// ポーズシーン遷移
	if (ChangePauseScene())return;

	// ゲームクリア遷移
	if (ChangeGameClearScene())return;

	// ゲームオーバー遷移
	if (ChangeGameOverScene())return;
}

void GameScene::Draw(void)
{
	// オブジェクトの描画前
	objectManager_->PreDraw();

	// オブジェクトの3D描画
	objectManager_->Draw3D();

	// Effekseerにより再生中のエフェクトを描画する
	DrawEffekseer3D();

	// オブジェクトの2D描画
	objectManager_->Draw2D();

	// ウェーブの描画
	WaveManager::GetInstance().Draw();

	// 危険表示器描画
	indicator_->Draw();

#ifdef _DEBUG

	DrawString(0, 0, "Game", 0xffffff);
	CollisionManager::GetInstance()->DrawDebug();

#endif // _DEBUG
}

void GameScene::Release(void)
{
	// 危険表示器の解放
	indicator_->Release();
	delete indicator_;
	indicator_ = nullptr;

	// ウェーブの解放
	WaveManager::GetInstance().DeleteInstance();

	// 敵司令官の解放
	enemyCommander_->Release();
	delete enemyCommander_;
	enemyCommander_ = nullptr;

	// 当たり判定のマネジャー削除
	CollisionManager::GetInstance()->Clear();
	CollisionManager::DeleteInstance();

	// オブジェクトマネージャー削除
	delete objectManager_;
	objectManager_ = nullptr;

	// エフェクト管理解放
	EffectResManager::GetInstance()->Destroy();

	// 音の解放
	AudioManager::GetInstance()->DeleteSceneSound(LoadScene::GAME);
}

void GameScene::CameraCreate(void)
{
	// カメラ生成
	auto cameraObj = objectManager_->CreateObject();

	// タグの付与
	cameraObj->SetTagAndPriority(TAG_3D::CAMERA);

	// カメラコンポーネントの付与
	auto camera = cameraObj->AddComponent<Camera>();
}

void GameScene::PlayerCreate(void)
{
	// プレイヤー生成
	auto player = objectManager_->CreateObject();

	// タグを付与
	player->SetTagAndPriority(TAG_3D::PLAYER,TAG_2D::PLAYER);

	// プレイヤー機能セット
	player->AddComponent<Player>();
}

void GameScene::RatCreate(void)
{
	// ネズミ生成
	auto rat = objectManager_->CreateObject();

	// タグを付与
	rat->SetTagAndPriority(TAG_3D::RAT);

	// ネズミ機能セット
	rat->AddComponent<Rat>();
}

void GameScene::CatRobotCreate(void)
{
	// 猫ロボット生成
	auto catRobot = objectManager_->CreateObject();

	// タグを付与
	catRobot->SetTagAndPriority(TAG_3D::CAT_ROBOT);

	// 猫ロボット機能セット
	catRobot->AddComponent<CatRobot>();
}

void GameScene::StageCreate(void)
{
	// テーブルの生成
	auto table = objectManager_->CreateObject();

	// タグを付与
	table->SetTagAndPriority(TAG_3D::STAGE);

	// テーブルの付与
	table->AddComponent<Table>();

	// 床の生成
	auto floor = objectManager_->CreateObject();

	// タグを付与
	floor->SetTagAndPriority(TAG_3D::STAGE);

	// 床の付与
	floor->AddComponent<Floor>();

	// 空の生成
	auto sky = objectManager_->CreateObject();

	// タグを付与
	sky->SetTagAndPriority(TAG_3D::STAGE);

	// 床の付与
	sky->AddComponent<SkyDome>();
}

void GameScene::SetUp(void)
{
	// ポインタを取得
	// プレイヤー
	auto player = objectManager_->FindComponentWithTag<Player>(TAG_3D::PLAYER);
	// カメラ
	auto camera = objectManager_->FindComponentWithTag<Camera>(TAG_3D::CAMERA);
	// ネズミ
	auto rats = objectManager_->FindComponentWithTagAll<Rat>(TAG_3D::RAT);
	// 猫ロボット
	auto catRobot = objectManager_->FindComponentWithTag<CatRobot>(TAG_3D::CAT_ROBOT);
	// テーブル
	auto table = objectManager_->FindComponentWithTag<Table>(TAG_3D::STAGE);

	// プレイヤーのTransformをカメラに設定
	camera->SetTarget(player->GetTransform());
	camera->SetCatRobot(catRobot);

	// カメラユーティリティにカメラのポインタを渡す
	CameraUtility::SetCameraPoint(camera);

	for (const auto& rat : rats)
	{
		// プレイヤーにネズミを渡す
		player->SetRatPoint(rat);

		// ネズミにプレイヤーTransformを渡す
		rat->SetPlayerTransform(player->GetTransform());
		// ネズミにテーブルTransformを渡す
		rat->SetTablePoint(table->GetTransform());
	}

	// 猫ロボットにプレイヤーTransformを渡す
	catRobot->SetPlayerTransform(player->GetTransform());

	// プレイヤーにテーブルTransformを渡す
	player->SetTablePoint(table->GetTransform());
}

bool GameScene::ChangePauseScene(void)
{
	if (InputManager::GetInstance()->PauseButton())
	{
		// ポーズ画面を開いたサウンド
		AudioManager::GetInstance()->PlaySE(SoundID::SYS_PAUSE_ON);
		
		// ポーズモードへ
		SceneManager::GetInstance()->PushScene(std::make_shared<Pause>(), SCENE_TAG::PAUSE);
		return true;
	}

	return false;
}

bool GameScene::ChangeGameClearScene(void)
{
	if (SceneManager::GetInstance()->GetIsClear())
	{
		// ステージ情報などを初期化する
		SceneManager::GetInstance()->ResetGame();
		// ゲームクリアシーンへ
		SceneManager::GetInstance()->NextChangeScene(std::make_shared<GameClear>(), CLEAR);
		return true;
	}

	return false;
}

bool GameScene::ChangeGameOverScene(void)
{
	if (SceneManager::GetInstance()->GetIsOver())
	{
		// ゲームオーバーシーンへ
		SceneManager::GetInstance()->NextChangeScene(std::make_shared<GameOver>(), OVER);
		return true;
	}

	return false;
}

#pragma once

#include "../../SceneBase.h"
#include "../../../Application.h"

class ObjectManager;

class GameClear : public SceneBase
{
public:
	GameClear(void);				// コンストラクタ
	~GameClear(void) override;		// デストラクタ

	void Init(void)		override;	// 初期化
	void Load(void)		override;	// 読み込み
	void LoadEnd(void)	override;	// 読み込み後の処理
	void Update(void)	override;	// 更新
	void Draw(void)		override;	// 描画
	void Release(void)	override;	// 解放

private:
	// ゲームクリアのステート
	enum class STATE
	{
		WAIT_ACROLL,
		SCROLL,
		WAIT_END,
	};

private:
	static constexpr int SWEAT_NUM = 10;

private:
	// オブジェクトマネージャー
	ObjectManager* objectManager_ = nullptr;

private:
	// 現在のステート
	STATE state_ = STATE::WAIT_ACROLL;

	// 画像ハンドル
	int backImage_ = -1;		// 背景
	int skipImage_ = -1;		// スキップ画像
	int skipGauge_ = -1;		// スキップゲージ
	int sweatImage_[SWEAT_NUM];	// 汗の画像

	// スキップ系
	float skipTimer_ = 0.0f;	// スキップ用のカウンター

	// 待ち時間のカウンター
	int waitTimer_ = 0;

	// Y座標のスクロール値
	int scrollY_ = 0;

	// アルファ値
	int alpha_ = 0;

	// 現在の汗画像
	int nowSweatImage_ = 0;
	int sweatCounter_ = 0;

private:
	// カメラの作成
	void CameraCreate(void);
	// ゲームクリアネズミの作成
	void ClearRatCreate(void);
	// ゲームクリアプレイヤーの作成
	void ClearPlayerCreate(void);
	// 参照系
	void SetUp(void);

	// 画像の読み込み
	void LoadImages(void);

	// スキップ処理
	void UpdateSkip(void);

};

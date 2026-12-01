#pragma once

#include "../../SceneBase.h"
#include "../../../Application.h"
#include <vector>

class GameOver : public SceneBase
{
public:
	GameOver(void);					// コンストラクタ
	~GameOver(void) override;		// デストラクタ

	void Init(void)		override;	// 初期化
	void Load(void)		override;	// 読み込み
	void LoadEnd(void)	override;	// 読み込み後の処理
	void Update(void)	override;	// 更新
	void Draw(void)		override;	// 描画
	void Release(void)	override;	// 解放

private:
	// 選択ボタンの種類
	enum class BUTTON_TYPE
	{
		NONE,		// 選択されていない
		CONTINUE,	// 続ける
		TITLE,		// タイトルへ戻る
		MAX,
	};

	struct ButtonInfo
	{
		BUTTON_TYPE type;	// 選択している種類
		int graphHandleOff;	// 選択されていない場合の画像ハンドル
		int graphHandleOn;	// 選択されている場合の画像ハンドル
		float x, y;			// 座標
		int sizeX, sizeY;	// 画像サイズ
	};

private:
	// オブジェクトマネージャー
	ObjectManager* objectManager_ = nullptr;

private:
	// 画像ハンドル
	int handle_ = -1;	// 背景
	int gameOverhandle_ = -1;	// ゲームオーバー画像	

	// ボタンの情報を格納する配列
	std::vector<ButtonInfo> buttons_;		
	
	// 現在選択している種類
	BUTTON_TYPE currentType_;	

private:
	// カメラの作成
	void CameraCreate(void);
	// ゲームクリアネズミの作成
	void ClearRatCreate(void);
	// テーブル作成
	void ClearTableCreate(void);
	// 参照系
	void SetUp(void);

	// 画像の読み込み
	void LoadImages(void);

	// 選択処理
	void SelectUpdate(void);
	void MouseSelect(void);		// マウス選択
	void PadSelect(void);		// パッド選択

	// 続けるボタンの処理
	void UpdateContinue(void);	
	// タイトルへ戻るボタンの処理
	void UpdateTitle(void);
};


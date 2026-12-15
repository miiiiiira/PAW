#pragma once

#include "WaveBase.h"

class WaveFirstEvent : public WaveBase
{
public:
	WaveFirstEvent(void);            // コンストラクタ
	~WaveFirstEvent(void)override;   // デストラクタ

	void Update(void)override;  // 更新
	void Draw(void)override;    // 描画

protected:
	// システム起動
	void OnStart(void) override;

	// クリア後
	void OnEvent(void)override;
	void OnClear(void) override;

	// クリア条件
	bool CheckEventClear(void)override;
	bool CheckCatRobotClear(void)override;

	// ウェーブ状態を変更時の初期化関数
	void ChangeInit(void)override;

private:
	// アルファ値設定
	static constexpr int ALPHA_STEP = 10;		// アルファ値の増減量

private:
	// 画像ハンドル
	int napImage_ = -1;
	int questionImage_ = -1;
	int giveMeImage_ = -1;
	int stealItImage_ = -1;
	int goImage_ = -1;
	int letYouImage_ = -1;

	// エフェクトハンドル
	int effectId_ = -1;

	// アルファ値
	int alpha_ = 1;
	int alpha2_ = -1;
	int alpha3_ = -1;
	int alpha4_ = -1;
	int alpha5_ = -1;

	// 描画フラグ
	bool isDraw_ = true;
	bool isDraw2_ = true;
	bool isDraw3_ = true;
	bool isDraw4_ = true;
	bool isDraw5_ = true;

	// 描画終了までのカウント
	int count_ = 0;
	int count2_ = 0;
	int count3_ = 0;
	int count4_ = 0;
	int count5_ = 0;

private:
	void UpdateAlpha(int& alpha, bool& isDraw, int& count,int endCount,int alphaStep = ALPHA_STEP);
};
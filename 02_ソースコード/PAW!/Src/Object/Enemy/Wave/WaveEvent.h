#pragma once

#include "WaveBase.h"

class WaveEvent : public WaveBase
{
public:
	WaveEvent(void);            // コンストラクタ
	~WaveEvent(void)override;   // デストラクタ

	void Update(void)override;    // 描画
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
	// 画像ハンドル
	int gahImage_ = -1;
	int aaarghImage_ = -1;
	int runAwayImage_ = -1;

	// エフェクトハンドル
	int effectId_ = -1;

	// アルファ値
	int alpha_ = 0;
	int alpha2_ = 0;
	int alpha3_ = 0;
};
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
	int alpha_ = 0;
	int alpha2_ = 0;
	int alpha3_ = 0;
};
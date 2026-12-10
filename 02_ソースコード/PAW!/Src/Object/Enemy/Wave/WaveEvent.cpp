#include "../../Player/Player.h"
#include "../Rat/Rat.h"
#include "../CatRobot/CatRobot.h"
#include "../../../Audio/AudioManager.h"
#include "../../Component/Transform/Transform.h"
#include "../../Camera/Camera.h"
#include "../../../System/Fader/Fader.h"
#include "../../../Graphics/EffectResManager.h"

#include "WaveEvent.h"

namespace
{
	constexpr VECTOR RAT_SPAWN_POS = { -90.0f, 0.0f, 150.0f };
	constexpr VECTOR RAT2_SPAWN_POS = { 0.0f, 0.0f, 200.f };
	constexpr VECTOR RAT3_SPAWN_POS = { 90.0f, 0.0f, 150.f };

	// アルファ値設定
	constexpr int ALPHA_STEP = 10;		// アルファ値の増減量
	constexpr int ALPHA_SUB_STEP = 5;	// アルファ値の減量

	// イベントシーン時のカメラ座標
	static constexpr VECTOR EVENT_CAMERA_POS_FINAL = { 90.0f,155.0f,-180.0f };
	static constexpr VECTOR EVENT_CAMERA_ANGLE_FINAL =
	{ 5.0f * DX_PI_F / 180.0f, -10.0f * DX_PI_F / 180.0f,0.0f };
}

WaveEvent::WaveEvent(void)
{
	// 画像読み込み
	gahImage_ = LoadGraph("Data/Image/Game/Gah.png");
	aaarghImage_ = LoadGraph("Data/Image/Game/Aaargh.png");
	runAwayImage_ = LoadGraph("Data/Image/Game/runAway.png");

	// ウェーブタグの初期化
	waveTag_ = WAVE_TAG::WAVE_EVENT;
}

WaveEvent::~WaveEvent(void)
{
	// 画像解放
	DeleteGraph(gahImage_);
	DeleteGraph(aaarghImage_);
	DeleteGraph(runAwayImage_);

	// エフェクト解放
	DeleteEffekseerEffect(effectId_);
}

void WaveEvent::Update(void)
{
	// ウェーブクリア済みだったら処理しない
	if (state_ == WAVE_STATE::CLEARED) return;

	// 各状態で遷移
	switch (state_)
	{
	case WAVE_STATE::EVENT:

		// イベント中
		OnEvent();

		// クリア条件を達成したら
		if (CheckEventClear())
		{
			// クリアへ
			ChangeState(WAVE_STATE::CLEARED);
			OnClear();
		}
		break;

	case WAVE_STATE::RAT:
	case WAVE_STATE::CLEARED:
		// ウェーブクリア後は特に処理なし
		break;
	}
}

void WaveEvent::Draw(void)
{
	if (rats_[0]->GetState() == RAT_STATE_EVENT_DOWN ||
		rats_[0]->GetState() == RAT_STATE_EVENT_UP)
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);
		// ぐわー画像
		DrawBillboard3D(
			{ rats_[0]->GetTransform()->pos_.x,
			rats_[0]->GetTransform()->pos_.y + 200.0f ,
			rats_[0]->GetTransform()->pos_.z - 15.0f },
			0.7f, 0.7f,
			180.0f,
			0.0f,
			gahImage_,
			true);

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha2_);
		// やられたー！画像
		DrawBillboard3D(
			{ rats_[2]->GetTransform()->pos_.x + 80.0f ,
			rats_[2]->GetTransform()->pos_.y + 200.0f ,
			rats_[2]->GetTransform()->pos_.z - 15.0f },
			0.7f, 0.7f,
			180.0f,
			0.0f,
			aaarghImage_,
			true);
	}
	else
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha3_);
		// にげろー！画像
		DrawBillboard3D(
			{ rats_[1]->GetTransform()->pos_.x ,
			rats_[1]->GetTransform()->pos_.y + 300.0f ,
			rats_[1]->GetTransform()->pos_.z },
			0.5f, 0.5f,
			400.0f,
			0.0f,
			runAwayImage_,
			true);
	}

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// 基底クラスの描画処理
	WaveBase::Draw();
}

void WaveEvent::OnStart(void)
{
	player_->ResetPlayerEvent(true);

	rats_[0]->ResetRatEvent(RAT_SPAWN_POS);
	rats_[1]->ResetRatEvent(RAT2_SPAWN_POS);
	rats_[2]->ResetRatEvent(RAT3_SPAWN_POS);

	// 猫ロボットに故障エフェクトを再生
	effectId_ = EffectResManager::GetInstance()->PlayEffect(
		1.5f,
		{},
		{
			catRobot_->GetHeadPos().x - 200.0f,
			catRobot_->GetHeadPos().y + 100.0f,
			catRobot_->GetHeadPos().z
		},
		EffectResManager::TYPE::BREAK_SMOKE);
}

void WaveEvent::OnEvent(void)
{
	// 基底クラスのイベント処理
	WaveBase::OnEvent();

	if (alpha3_ > 0)
	{
		alpha3_ += ALPHA_STEP;

		if (alpha3_ > ALPHA_MAX)
		{
			alpha3_ = ALPHA_MAX;
		}
	}

	if (rats_[0]->GetState() != RAT_STATE_EVENT_DOWN)
	{
		alpha_ -= ALPHA_SUB_STEP;
		alpha2_ -= ALPHA_SUB_STEP;
		if (alpha_ < 0)
		{
			alpha_ = 0;
			alpha2_ = 0;
		}
	}
	else
	{
		if (alpha2_ > 0)
		{
			alpha2_ += ALPHA_STEP;

			if (alpha2_ > ALPHA_MAX)
			{
				alpha2_ = ALPHA_MAX;
			}
		}

		if (alpha_ > 0)
		{
			alpha_ += ALPHA_STEP;
			if (alpha_ > ALPHA_MAX)
			{
				alpha_ = ALPHA_MAX;

				if (alpha2_ <= 0)
				{
					alpha2_++;
				}
			}
		}
	}

	if (alpha_ <= 0)
	{
		// ネズミが倒れるのを開始したらアルファ値を増やす
		if (rats_[0]->GetState() == RAT_STATE_EVENT_DOWN &&
			rats_[0]->IsEndEventDown())
		{
			alpha_++;
		}

		// ネズミが逃亡を開始したらアルファ値を増やす
		if (rats_[0]->GetState() == RAT_STATE_EVENT_RETREAT)
		{
			alpha3_++;
		}
	}
}

void WaveEvent::OnClear(void)
{
	if (IsEffekseer3DEffectPlaying(effectId_) != -1)
	{
		StopEffekseer3DEffect(effectId_);
	}
}

bool WaveEvent::CheckEventClear(void)
{
	// 全ネズミがイベント移動中かイベント逃亡中かを確認
	bool allClear = true;
	for (int i = 0; i < 3; i++)
	{
		if (rats_[i]->GetState() != RAT_STATE_EVENT_RETREAT ||
			!rats_[i]->IsEndEventRetreat())
		{
			allClear = false;
		}
	}

	// スキップ処理を一定以上押されるか、イベント移動が終了したら
	if (skipTimer_ >= MAX_SKIP_TIME ||
		allClear)
	{
		return true;
	}

	return allClear;
}

bool WaveEvent::CheckCatRobotClear(void)
{
	return false;
}

void WaveEvent::ChangeInit(void)
{
	switch (state_)
	{
	case WaveBase::WAVE_STATE::EVENT:
		// BGM再生
		AudioManager::GetInstance()->PlayBGM(SoundID::BGM_RAT_EVENT, true);

		// カメラのモード変更
		camera_->ChangeMode(
			Camera::MODE::FIXED,
			EVENT_CAMERA_POS_FINAL,
			EVENT_CAMERA_ANGLE_FINAL);
		break;

	case WaveBase::WAVE_STATE::RAT:
		break;

	case WaveBase::WAVE_STATE::CAT_ROBOT:
		break;

	case WaveBase::WAVE_STATE::CLEARED:
		AudioManager::GetInstance()->StopBGM(true, 150);
		break;

	default:
		break;
	}
}

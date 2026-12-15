#include "../../Player/Player.h"
#include "../Rat/Rat.h"
#include "../CatRobot/CatRobot.h"
#include "../../../Audio/AudioManager.h"
#include "../../Component/Transform/Transform.h"
#include "../../Camera/Camera.h"
#include "../../../System/Fader/Fader.h"
#include "../../../Graphics/EffectResManager.h"

#include "WaveFirstEvent.h"

namespace
{
	// イベントシーン時のネズミの開始座標
	constexpr VECTOR RAT_SPAWN_POS = { -90.0f, 0.0f, 500.0f };
	constexpr VECTOR RAT2_SPAWN_POS = { 0.0f, 0.0f, 500.0f };
	constexpr VECTOR RAT3_SPAWN_POS = { 90.0f, 0.0f, 500.0f };

	// イベントシーン時のアニメーション変更時間
	constexpr int EVENT_CHANGE_ANIM_TIME = 50;

	// アルファ値設定
	constexpr int ALPHA_STEP = 10;		// アルファ値の増減量
	constexpr int ALPHA_SUB_STEP = 5;	// アルファ値の減量

	// イージングの開始値から最終値になるまでの時間
	constexpr float EASING_MAX_TIME = 100;

	// イベントシーン時のカメラ座標
	// 1回目
	static constexpr VECTOR EVENT_CAMERA_POS_1 =
	{ 0.0f,155.0f,250.0f };
	static constexpr VECTOR EVENT_CAMERA_ANGLE_1 =
	{ 5.0f * DX_PI_F / 180.0f, -180.0f * DX_PI_F / 180.0f,0.0f };
	// 2回目
	static constexpr VECTOR EVENT_CAMERA_POS_2 =
	{ 90.0f,155.0f,-180.0f };
	static constexpr VECTOR EVENT_CAMERA_ANGLE_2 =
	{ 5.0f * DX_PI_F / 180.0f, -10.0f * DX_PI_F / 180.0f,0.0f };
}

WaveFirstEvent::WaveFirstEvent(void)
{
	// 画像読み込み
	napImage_ = LoadGraph("Data/Image/Game/nap.png");
	questionImage_ = LoadGraph("Data/Image/Game/question.png");
	giveMeImage_ = LoadGraph("Data/Image/Game/giveMe.png");
	stealItImage_ = LoadGraph("Data/Image/Game/stealIt.png");
	goImage_ = LoadGraph("Data/Image/Game/go.png");
	letYouImage_ = LoadGraph("Data/Image/Game/won'tLetYou.png");

	// ウェーブタグの初期化
	waveTag_ = WAVE_TAG::WAVE_FIRST_EVENT;
}

WaveFirstEvent::~WaveFirstEvent(void)
{
	// 画像解放
	DeleteGraph(napImage_);
	DeleteGraph(questionImage_);
	DeleteGraph(giveMeImage_);
	DeleteGraph(stealItImage_);
	DeleteGraph(goImage_);
	DeleteGraph(letYouImage_);
}

void WaveFirstEvent::Update(void)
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

void WaveFirstEvent::Draw(void)
{
	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);
	// お昼寝画像
	DrawBillboard3D(
		{ player_->GetTransform()->pos_.x,
		player_->GetTransform()->pos_.y + 200.0f ,
		player_->GetTransform()->pos_.z - 15.0f },
		0.7f, 0.7f,
		180.0f,
		0.0f,
		napImage_,
		true);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha2_);
	// にゃ？画像
	DrawBillboard3D(
		{ rats_[2]->GetTransform()->pos_.x + 80.0f ,
		rats_[2]->GetTransform()->pos_.y + 200.0f ,
		rats_[2]->GetTransform()->pos_.z - 15.0f },
		0.7f, 0.7f,
		180.0f,
		0.0f,
		questionImage_,
		true);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha3_);
	// わたせ！画像
	DrawBillboard3D(
		{ rats_[1]->GetTransform()->pos_.x ,
		rats_[1]->GetTransform()->pos_.y + 300.0f ,
		rats_[1]->GetTransform()->pos_.z },
		0.5f, 0.5f,
		400.0f,
		0.0f,
		giveMeImage_,
		true);

	// うばってやる！画像
	DrawBillboard3D(
		{ rats_[1]->GetTransform()->pos_.x ,
		rats_[1]->GetTransform()->pos_.y + 300.0f ,
		rats_[1]->GetTransform()->pos_.z },
		0.5f, 0.5f,
		400.0f,
		0.0f,
		stealItImage_,
		true);

	// いくぞー！画像
	DrawBillboard3D(
		{ rats_[1]->GetTransform()->pos_.x ,
		rats_[1]->GetTransform()->pos_.y + 300.0f ,
		rats_[1]->GetTransform()->pos_.z },
		0.5f, 0.5f,
		400.0f,
		0.0f,
		goImage_,
		true);

	// すきにはさせない画像
	DrawBillboard3D(
		{ rats_[1]->GetTransform()->pos_.x ,
		rats_[1]->GetTransform()->pos_.y + 300.0f ,
		rats_[1]->GetTransform()->pos_.z },
		0.5f, 0.5f,
		400.0f,
		0.0f,
		letYouImage_,
		true);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// 基底クラスの描画処理
	WaveBase::Draw();
}

void WaveFirstEvent::OnStart(void)
{
	player_->ResetPlayerEvent(true);

	rats_[0]->ResetRatFirstEvent(RAT_SPAWN_POS, RAT_ANIMATION::SUPPORT, EVENT_CHANGE_ANIM_TIME);
	rats_[1]->ResetRatFirstEvent(RAT2_SPAWN_POS, RAT_ANIMATION::ORDER, EVENT_CHANGE_ANIM_TIME, false);
	rats_[2]->ResetRatFirstEvent(RAT3_SPAWN_POS, RAT_ANIMATION::SUPPORT2, EVENT_CHANGE_ANIM_TIME);
}

void WaveFirstEvent::OnEvent(void)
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

				// カメラのモード変更
				camera_->ChangeMode(
					Camera::MODE::FIXED_EASING,
					EVENT_CAMERA_POS_2,
					EVENT_CAMERA_ANGLE_2,
					EASING_MAX_TIME);
			}
		}
	}

	if (alpha_ <= 0)
	{
		alpha_++;
	}
}

void WaveFirstEvent::OnClear(void)
{
}

bool WaveFirstEvent::CheckEventClear(void)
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

bool WaveFirstEvent::CheckCatRobotClear(void)
{
	return false;
}

void WaveFirstEvent::ChangeInit(void)
{
	switch (state_)
	{
	case WaveBase::WAVE_STATE::EVENT:
		// BGM再生
		AudioManager::GetInstance()->PlayBGM(SoundID::BGM_RAT_EVENT, true);

		// カメラのモード変更
		camera_->ChangeMode(
			Camera::MODE::FIXED,
			EVENT_CAMERA_POS_1,
			EVENT_CAMERA_ANGLE_1);
		break;

	case WaveBase::WAVE_STATE::RAT:
		break;

	case WaveBase::WAVE_STATE::CAT_ROBOT:
		break;

	case WaveBase::WAVE_STATE::CLEARED:
		Fader::GetInstance()->SetFade(Fader::STATE::FADE_OUT, Fader::TYPE::NORMAL, true);

		break;

	default:
		break;
	}
}

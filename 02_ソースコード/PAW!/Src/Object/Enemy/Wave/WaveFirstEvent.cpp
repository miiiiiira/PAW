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
	// アルファ値設定
	constexpr int ALPHA_SUB_STEP = 5;	// アルファ値の減量
	constexpr int ALPHA_STEP_2 = 15;	// アルファ値の減量

	// イージングの開始値から最終値になるまでの時間
	constexpr float EASING_MAX_TIME = 140;
	constexpr float EASING_MAX_TIME_2 = 120;

	// コメント終了カウント
	constexpr int COMMENT_END_COUNT = 120;
	constexpr int COMMENT_END_COUNT_2 = 75;
	constexpr int COMMENT_END_COUNT_3 = 120;
	constexpr int COMMENT_END_COUNT_4 = 75;
	constexpr int COMMENT_END_COUNT_5 = 180;

	// イベントシーン時のカメラ座標
	// 1回目
	static constexpr VECTOR EVENT_CAMERA_POS_1 =
	{ 0.0f,110.0f,220.0f };
	static constexpr VECTOR EVENT_CAMERA_ANGLE_1 =
	{ 5.0f * DX_PI_F / 180.0f, -180.0f * DX_PI_F / 180.0f,0.0f };
	// 2回目
	static constexpr VECTOR EVENT_CAMERA_POS_2 =
	{ 90.0f,155.0f,-180.0f };
	static constexpr VECTOR EVENT_CAMERA_ANGLE_2 =
	{ 5.0f * DX_PI_F / 180.0f, -10.0f * DX_PI_F / 180.0f,0.0f };

	// イベントシーン時のネズミの開始座標
	constexpr VECTOR RAT_SPAWN_POS = { -90.0f, 0.0f, 500.0f };
	constexpr VECTOR RAT2_SPAWN_POS = { 0.0f, 0.0f, 500.0f };
	constexpr VECTOR RAT3_SPAWN_POS = { 90.0f, 0.0f, 500.0f };

	// イベントシーン時のアニメーション変更時間
	constexpr int EVENT_CHANGE_ANIM_TIME = 340 + COMMENT_END_COUNT + COMMENT_END_COUNT_2;
	constexpr int EVENT_CHANGE_ANIM_TIME_2 = 40 + EVENT_CHANGE_ANIM_TIME + COMMENT_END_COUNT_3;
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
		{ player_->GetTransform()->pos_.x - 60.0f,
		player_->GetTransform()->pos_.y + 180.0f ,
		player_->GetTransform()->pos_.z - 15.0f },
		0.7f, 0.7f,
		120.0f,
		0.0f,
		napImage_,
		true);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha2_);
	// にゃ？画像
	DrawBillboard3D(
		{ player_->GetTransform()->pos_.x + 60.0f ,
		player_->GetTransform()->pos_.y + 180.0f ,
		player_->GetTransform()->pos_.z - 15.0f },
		0.7f, 0.7f,
		120.0f,
		0.0f,
		questionImage_,
		true);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha3_);
	// わたせ！画像
	DrawBillboard3D(
		{ rats_[1]->GetTransform()->pos_.x ,
		rats_[1]->GetTransform()->pos_.y + 250.0f ,
		rats_[1]->GetTransform()->pos_.z },
		0.5f, 0.5f,
		350.0f,
		0.0f,
		giveMeImage_,
		true);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha4_);
	// うばってやる！画像
	DrawBillboard3D(
		{ rats_[2]->GetTransform()->pos_.x + 50.0f,
		rats_[2]->GetTransform()->pos_.y + 190.0f ,
		rats_[2]->GetTransform()->pos_.z },
		0.5f, 0.5f,
		180.0f,
		0.0f,
		stealItImage_,
		true);

	// いくぞー！画像
	DrawBillboard3D(
		{ rats_[0]->GetTransform()->pos_.x - 50.0f,
		rats_[0]->GetTransform()->pos_.y + 200.0f ,
		rats_[0]->GetTransform()->pos_.z },
		0.5f, 0.5f,
		180.0f,
		0.0f,
		goImage_,
		true);

	SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha5_);
	// すきにはさせない画像
	DrawBillboard3D(
		{ player_->GetTransform()->pos_.x - 120.0f,
		player_->GetTransform()->pos_.y + 170.0f ,
		player_->GetTransform()->pos_.z - 15.0f },
		0.7f, 0.7f,
		120.0f,
		0.0f,
		letYouImage_,
		true);

	SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

	// 基底クラスの描画処理
	WaveBase::Draw();
}

void WaveFirstEvent::OnStart(void)
{
	player_->ResetPlayerFirstEvent();

	rats_[0]->ResetRatFirstEvent(RAT_SPAWN_POS, RAT_ANIMATION::SUPPORT, EVENT_CHANGE_ANIM_TIME_2);
	rats_[1]->ResetRatFirstEvent(RAT2_SPAWN_POS, RAT_ANIMATION::ORDER, EVENT_CHANGE_ANIM_TIME, false);
	rats_[2]->ResetRatFirstEvent(RAT3_SPAWN_POS, RAT_ANIMATION::SUPPORT2, EVENT_CHANGE_ANIM_TIME_2);
}

void WaveFirstEvent::OnEvent(void)
{
	// 基底クラスのイベント処理
	WaveBase::OnEvent();

	if (Fader::GetInstance()->GetState() != Fader::STATE::NONE)return;

	// お昼寝終了
	if (!isDraw_ && alpha_ <= 0)
	{
		// にゃ？が始まる
		if (alpha2_ < 0)
		{
			alpha2_++;
		}
	}

	// にゃ？が終了
	if (!isDraw2_ && alpha2_ <= 0)
	{
		// わたせが始まる
		if (alpha3_ < 0)
		{
			// BGM再生
			AudioManager::GetInstance()->PlayBGM(SoundID::BGM_RAT_EVENT, true);

			alpha3_++;
			// カメラのモード変更
			camera_->ChangeMode(
				Camera::MODE::FIXED_EASING,
				EVENT_CAMERA_POS_2,
				EVENT_CAMERA_ANGLE_2,
				EASING_MAX_TIME);
		}
	}

	// わたせが終了
	if (!isDraw3_ && alpha3_ <= 0)
	{
		// 奪ってやる、いくぞーが始まる
		if (alpha4_ < 0)
		{
			alpha4_++;
		}
	}

	// 奪ってやる、いくぞーが終了
	if (!isDraw4_ && alpha4_ <= 0)
	{
		// すきにはさせないが始まる
		if (alpha5_ < 0)
		{
			alpha5_++;
			// カメラのモード変更
			camera_->ChangeMode(
				Camera::MODE::FIXED_EASING,
				EVENT_CAMERA_POS_1,
				EVENT_CAMERA_ANGLE_1,
				EASING_MAX_TIME_2);
		}
	}

	UpdateAlpha(alpha_, isDraw_, count_, COMMENT_END_COUNT);
	UpdateAlpha(alpha2_, isDraw2_, count2_, COMMENT_END_COUNT_2);
	UpdateAlpha(alpha4_, isDraw4_, count4_, COMMENT_END_COUNT_4);
	if (camera_->IsGoal())
	{
		UpdateAlpha(alpha3_, isDraw3_, count3_, COMMENT_END_COUNT_3);
		UpdateAlpha(alpha5_, isDraw5_, count5_, COMMENT_END_COUNT_5, ALPHA_STEP_2);
	}
}

void WaveFirstEvent::OnClear(void)
{
	rats_[0]->ChangeState(RAT_STATE_END);
	rats_[1]->ChangeState(RAT_STATE_END);
	rats_[2]->ChangeState(RAT_STATE_END);
}

bool WaveFirstEvent::CheckEventClear(void)
{
	// スキップ処理を一定以上押されるか、イベント移動が終了したら
	if (skipTimer_ >= MAX_SKIP_TIME ||
		count5_ >= COMMENT_END_COUNT_5)
	{
		return true;
	}

	return false;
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
		AudioManager::GetInstance()->PlayBGM(SoundID::BGM_FIRST_EVENT, true);

		// カメラのモード変更
		camera_->ChangeMode(
			Camera::MODE::FIXED_EASING,
			EVENT_CAMERA_POS_1,
			EVENT_CAMERA_ANGLE_1);
		break;

	case WaveBase::WAVE_STATE::RAT:
		break;

	case WaveBase::WAVE_STATE::CAT_ROBOT:
		break;

	case WaveBase::WAVE_STATE::CLEARED:
		Fader::GetInstance()->SetFade(Fader::STATE::FADE_OUT, Fader::TYPE::IRIS, true);
		AudioManager::GetInstance()->StopBGM();
		break;

	default:
		break;
	}
}

void WaveFirstEvent::UpdateAlpha(int& alpha, bool& isDraw, int& count, int endCount, int alphaStep)
{
	if (isDraw)
	{
		// 始まっていなければ処理を行わない
		if (alpha < 0)return;

		alpha += alphaStep;
		if (alpha > ALPHA_MAX)
		{
			alpha = ALPHA_MAX;
			count++;

			if (count > endCount)
			{
				isDraw = false;
			}
		}
	}
	else
	{
		alpha -= ALPHA_SUB_STEP;
		if (alpha < 0)
		{
			alpha = 0;
		}
	}
}

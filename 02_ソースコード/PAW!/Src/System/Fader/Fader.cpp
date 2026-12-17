#include <DxLib.h>
#include "../../Application.h"
#include "../../Scene/SceneManager.h"
#include "Fader.h"

namespace
{
	// 穴の半径
	constexpr float HOLE_RADIUS = 490.0f * 0.5f;

	// 最大アルファ値
	constexpr int ALPHA_MAX = 255;
	// フェードが進む速さ
	constexpr int SPEED_ALPHA = 3;
	constexpr int SPEED_ALPHA_2 = 5;
}

Fader* Fader::instance_ = nullptr;

Fader::Fader(void)
{
	// 画像読み込み
	irisImg_ = LoadGraph("Data/Image/iris.png");
}

Fader::~Fader(void)
{
	// 画像解放
	DeleteGraph(irisImg_);
}

void Fader::Init(void)
{
	state_ = STATE::NONE;
	type_ = TYPE::NORMAL;
	alpha_ = 0;
	color_ = 0x000000;
}

void Fader::Update(void)
{
	switch (state_)
	{
	case STATE::NONE:
		return;

	case STATE::FADE_OUT:

		// アルファ値を増やす
		if (type_ == TYPE::IRIS)
		{
			alpha_ += SPEED_ALPHA_2;
		}
		else
		{
			alpha_ += SPEED_ALPHA;
		}


		// 最大アルファ値に達したら
		if (alpha_ > ALPHA_MAX)
		{
			alpha_ = ALPHA_MAX;

			if (isOutIn_)
			{
				state_ = STATE::FADE_IN;
			}
			else
			{
				// フェード終了
				state_ = STATE::END;
			}
		}

		break;

	case STATE::FADE_IN:

		// アルファ値を減らす
		if (type_ == TYPE::IRIS)
		{
			alpha_ -= SPEED_ALPHA_2;
		}
		else
		{
			alpha_ -= SPEED_ALPHA;
		}

		// 最低アルファ値に達したら
		if (alpha_ < 0)
		{
			alpha_ = 0;

			// フェード終了
			state_ = STATE::END;
		}

		break;

	case STATE::END:

		// 初期化
		Init();

		break;
	default:
		return;
	}

}

void Fader::Draw(void)
{
	// フェード中でないなら描画しない
	if (state_ == STATE::NONE ||
		state_ == STATE::END)
	{
		return;
	}

	// 描画範囲
	const int screenX = Application::SCREEN_SIZE_X;
	const int screenY = Application::SCREEN_SIZE_Y;

	float rate = alpha_ / 255.0f;

	int x = 0;
	int h = 0;
	int w = 0;

	switch (type_)
	{
	case Fader::TYPE::NORMAL:

		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);

		// 画面全体に指定された色のボックスを描画
		DrawBox(
			0, 0,
			Application::SCREEN_SIZE_X,
			Application::SCREEN_SIZE_Y,
			color_, true);

		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);

		break;
	case Fader::TYPE::IRIS:
	{
		SetDrawBlendMode(DX_BLENDMODE_ALPHA, alpha_);
		w = screenX / 2;
		h = screenY / 2;

		// 穴が画面の四隅まで届く拡大率(開ききった状態)
		const float maxScale =
			std::sqrt(static_cast<float>(w * w + h * h)) / HOLE_RADIUS;

		// alpha_ が増えるほど穴を小さくする
		const float scale = maxScale * (1.0f - rate);

		// 画像を描画する範囲
		const int halfW = static_cast<int>(Application::SCREEN_SIZE_X * scale * 0.5f);
		const int halfH = static_cast<int>(Application::SCREEN_SIZE_Y * scale * 0.5f);
		const int left = w - halfW;
		const int right = w + halfW;
		const int top = h - halfH;
		const int bottom = h + halfH;

		// 画像の外側を黒で塗る
		if (top > 0)          DrawBox(0, 0, screenX, top, 0xF8B9B9, TRUE);
		if (bottom < screenY) DrawBox(0, bottom, screenX, screenY, 0xF8B9B9, TRUE);
		if (left > 0)         DrawBox(0, top, left, bottom, 0xF8B9B9, TRUE);
		if (right < screenX)  DrawBox(right, top, screenX, bottom, 0xF8B9B9, TRUE);

		// 画像
		if (halfW > 0 && halfH > 0)
		{
			SetDrawMode(DX_DRAWMODE_BILINEAR);	// 縁を滑らかにする
			DrawExtendGraph(left, top, right, bottom, irisImg_, TRUE);
			SetDrawMode(DX_DRAWMODE_NEAREST);
		}
		SetDrawBlendMode(DX_BLENDMODE_NOBLEND, 0);
	}
	break;
	case Fader::TYPE::WIPE:

		w = static_cast<int>(screenX * 0.5f * rate);

		DrawBox(0, 0, w, screenY, color_, true);
		DrawBox(screenX - w, 0, screenX, screenY, color_, true);

		break;
	case Fader::TYPE::CROSS:

		h = static_cast<int>(screenY * 0.5f * rate);
		w = static_cast<int>(screenX * 0.5f * rate);

		DrawBox(0, 0, screenX, h, color_, true);
		DrawBox(0, screenY - h, screenX, screenY, color_, true);
		DrawBox(0, 0, w, screenY, color_, true);
		DrawBox(screenX - w, 0, screenX, screenY, color_, true);

		break;
	default:
		break;
	}
}

Fader::STATE Fader::GetState(void)
{
	return state_;
}

void Fader::SetFade(STATE state, TYPE type, bool isOutIn, unsigned int color)
{
	state_ = state;
	type_ = type;
	isOutIn_ = isOutIn;

	switch (state)
	{
	case Fader::STATE::NONE:
		break;
	case Fader::STATE::FADE_IN:
		alpha_ = ALPHA_MAX;
		color_ = color;
		break;
	case Fader::STATE::FADE_OUT:
		alpha_ = 0;
		color_ = color;
		break;
	default:
		break;
	}
}

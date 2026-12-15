#include <EffekseerForDXLib.h>

#include "../Object.h"
#include "../../Math/Math.h"
#include "../../Math/Easing.h"
#include "../../Input/InputManager.h"
#include "../../Application.h"
#include "../../Object/Enemy/CatRobot/CatRobot.h"

#include "Camera.h"

namespace
{
	// カメラの半径
	constexpr float CAMERA_RADIUS = 10.0f;

	// イージングの補間係数
	constexpr float COEFFICIENT = 0.09f;
}

void Camera::Init(void)
{
	// 座標の設定
	transform_ = owner_->AddComponent<Transform>();
	transform_->pos_ = { 0.0f,0.0f,0.0f };
	transform_->angle_ = { 0.0f,0.0f,0.0f };

	// マウスカーソルを画面中央に戻す
	SetMousePoint(Application::SCREEN_SIZE_X / 2, Application::SCREEN_SIZE_Y / 2);

	// カメラの角度を初期化
	SetCameraPositionAndAngle(
		transform_->pos_,
		transform_->angle_.x,
		transform_->angle_.y,
		transform_->angle_.z
	);
}

void Camera::Update(void)
{
	switch (mode_)
	{
	case Camera::MODE::FIXED:
		break;

	case Camera::MODE::FREE:
		break;

	case Camera::MODE::FIXED_EASING:
		UpdateEasingFixed();
		break;

	case Camera::MODE::CATROBOT:
		UpdateFollowCatRobot();
		break;

	case Camera::MODE::FOLLOW:
		// カメラの回転処理
		ProcessRot(true);

		UpdateFollowTarget();
		break;

	case Camera::MODE::NONE:
		break;

	default:
		break;
	}
}

void Camera::PreDraw(void)
{
	SetBeforeDraw();
}

void Camera::SetBeforeDraw(void)
{
	// NearFarの初期化
	SetCameraNearFar(VIEW_NEAR, VIEW_FAR);

	switch (mode_)
	{
	case Camera::MODE::FIXED:
		SetBeforeDrawFixedPoint();
		break;

	case Camera::MODE::FREE:
		SetBeforeDrawFree();
		break;

	case Camera::MODE::FIXED_EASING:
		SetBeforeDrawFixedPoint();
		break;

	case Camera::MODE::CATROBOT:
		SetBeforeDrawFollow();
		break;

	case Camera::MODE::FOLLOW:
		SetBeforeDrawFollow();
		break;

	case Camera::MODE::NONE:
	default:
		SetBeforeDrawFree();
		break;
	}

	// DXライブラリのカメラとEffekseerのカメラを同期する
	Effekseer_Sync3DSetting();
}

void Camera::ChangeMode(MODE mode, VECTOR pos, VECTOR angle, float easeTime)
{
	// 同じモードであれば処理を行わない
	if (mode_ == mode && mode_ != Camera::MODE::FIXED_EASING)return;

	mode_ = mode;

	switch (mode_)
	{
	case Camera::MODE::FIXED:
		transform_->pos_ = pos;
		transform_->angle_ = angle;
		break;

	case Camera::MODE::FREE:
		break;

	case Camera::MODE::FIXED_EASING:
		easeTime_ = 0;
		goalPos_ = pos;
		goalAngle_ = angle;
		easeTimeMax_ = easeTime;
		break;

	case Camera::MODE::CATROBOT:
		transform_->pos_ = pos;
		transform_->angle_ = angle;
		break;

	case Camera::MODE::FOLLOW:
		transform_->pos_ = pos;
		transform_->angle_ = angle;

		// マウスカーソルを画面中央に戻す
		SetMousePoint(Application::SCREEN_SIZE_X / 2, Application::SCREEN_SIZE_Y / 2);
		break;

	case Camera::MODE::NONE:
	default:
		break;
	}
}

void Camera::UpdateEasingFixed(void)
{
	easeTime_++;
	if (easeTime_ >= easeTimeMax_)
	{
		// 時間になったら目標座標にぴったり合わせる
		transform_->pos_ = goalPos_;
		// 時間になったら目標角度にぴったり合わせる
		transform_->angle_ = goalAngle_;

	}
	else
	{
		// 座標の補間
		transform_->pos_.x = SineInOut(easeTime_, easeTimeMax_, transform_->pos_.x, goalPos_.x);
		transform_->pos_.y = SineInOut(easeTime_, easeTimeMax_, transform_->pos_.y, goalPos_.y);
		transform_->pos_.z = SineInOut(easeTime_, easeTimeMax_, transform_->pos_.z, goalPos_.z);

		// 角度の補間
		transform_->angle_.x = SineInOut(easeTime_, easeTimeMax_, transform_->angle_.x, goalAngle_.x);
		transform_->angle_.y = SineInOut(easeTime_, easeTimeMax_, transform_->angle_.y, goalAngle_.y);
		transform_->angle_.z = SineInOut(easeTime_, easeTimeMax_, transform_->angle_.z, goalAngle_.z);
	}
}

void Camera::UpdateFollowTarget(void)
{
	// カメラの回転行列を作成
	MATRIX mat = MGetIdent();
	mat = MMult(mat, MGetRotX(transform_->angle_.x));
	mat = MMult(mat, MGetRotY(transform_->angle_.y));

	// 注視点の移動
	TargetPosUpdateTarget(mat);

	// カメラの移動
	CameraPosUpdateTarget(mat);

	// 下に行き過ぎないようにする
	if (transform_->pos_.y < CAMERA_RADIUS)
	{
		transform_->pos_.y = CAMERA_RADIUS;
	}
}

void Camera::UpdateFollowCatRobot(void)
{
	// カメラの回転行列を作成
	MATRIX mat = MGetIdent();
	mat = MMult(mat, MGetRotX(transform_->angle_.x));
	mat = MMult(mat, MGetRotY(transform_->angle_.y));

	// 注視点の移動
	TargetPosUpdateCatRobot(mat);

	// カメラの移動
	CameraPosUpdateCatRobot(mat);

	// 下に行き過ぎないようにする
	if (transform_->pos_.y < CAMERA_RADIUS)
	{
		transform_->pos_.y = CAMERA_RADIUS;
	}
}

void Camera::SetBeforeDrawFixedPoint()
{
	// カメラの角度を設定
	SetCameraPositionAndAngle(
		transform_->pos_,
		transform_->angle_.x,
		transform_->angle_.y,
		transform_->angle_.z
	);
}

void Camera::SetBeforeDrawFree(void)
{
	// カメラの角度を設定
	SetCameraPositionAndAngle(
		transform_->pos_,
		transform_->angle_.x,
		transform_->angle_.y,
		transform_->angle_.z
	);
}

void Camera::SetBeforeDrawFollow(void)
{
	// カメラの回転行列を作成
	MATRIX mat = MGetIdent();
	mat = MMult(mat, MGetRotX(transform_->angle_.x));
	mat = MMult(mat, MGetRotY(transform_->angle_.y));

	// カメラの上方向を計算
	VECTOR up = VTransform(Math::DIR_U, mat);

	// カメラの設定(位置と注視点による制御)
	SetCameraPositionAndTargetAndUpVec(
		transform_->pos_,
		targetPos_,
		up
	);
}

void Camera::ProcessRot(bool isLimit)
{
	if (InputManager::GetInstance()->GetActiveDevice() == InputManager::ActiveDevice::KEY_MOUSE)
	{
		// 方向回転によるXYZの移動(キーボード)
		RotKeyboard(isLimit);

		// 方向回転によるXYZの移動(マウス)
		RotMouse(isLimit);
	}
	else
	{
		// 方向回転によるXYZの移動(ゲームパッド)
		RotGamePad(isLimit);
	}

	// Y軸回転の上限値
	float rad360 = 360.0f * (DX_PI_F / 180.0f);

	// 0 ～ 360度の範囲にまるめる
	transform_->angle_.y = fmodf(transform_->angle_.y, rad360);

	// fmodfの結果がマイナスになった場合の補正
	if (transform_->angle_.y < 0.0f)
	{
		transform_->angle_.y += rad360;
	}

	// 座標とアングルを更新
	SetCameraPositionAndAngle(
		transform_->pos_,
		transform_->angle_.x,
		transform_->angle_.y,
		transform_->angle_.z
	);
}

void Camera::RotKeyboard(bool isLimit)
{
	// 矢印キーでカメラの角度を変える
	float rotPow = 1.0f * DX_PI_F / 180.0f;

	// isLimitがtrueだった場合カメラの視点操作(上下)に上限を付ける
	if (InputManager::GetInstance()->IsNew(KEY_INPUT_UP))
	{
		transform_->angle_.x += rotPow;

		if (isLimit && transform_->angle_.x > LIMIT_X_DW_RAD)
		{
			transform_->angle_.x = LIMIT_X_DW_RAD;
		}
	}

	if (InputManager::GetInstance()->IsNew(KEY_INPUT_DOWN))
	{
		transform_->angle_.x -= rotPow;

		if (isLimit && transform_->angle_.x < LIMIT_X_UP_RAD)
		{
			transform_->angle_.x = LIMIT_X_UP_RAD;
		}
	}

	// 視点操作(左右)
	if (InputManager::GetInstance()->IsNew(KEY_INPUT_RIGHT)) { transform_->angle_.y += rotPow; }
	if (InputManager::GetInstance()->IsNew(KEY_INPUT_LEFT)) { transform_->angle_.y -= rotPow; }
}

void Camera::RotGamePad(bool isLimit)
{
	// スティックの状態を取得
	DINPUT_JOYSTATE inputState;
	if (GetJoypadDirectInputState(DX_INPUT_PAD1, &inputState) != 0)return;

	// 右スティックのデータ(-1000～1000)
	int rawX = inputState.Rx;
	int rawY = inputState.Ry;

	// -1.0f～1.0fの範囲に正規化
	float rightStickX = rawX / STICK_AXIS_MAX;
	float rightStickY = rawY / STICK_AXIS_MAX;

	// 入力ベクトルの長さを計算
	float stickInput = std::sqrt(rightStickX * rightStickX + rightStickY * rightStickY);
	if (stickInput > 1.0f) stickInput = 1.0f;

	// スティックの傾きがデッドゾーンより小さければ視点回転処理を行わない
	if (stickInput < DEAD_ZONE) {
		return;
	}

	// デッドゾーンを超えた分を0.0f～1.0fに再正規化
	float normalizedInput = (stickInput - DEAD_ZONE) / (1.0f - DEAD_ZONE);

	// イージングで速度を出す
	float rotPowDegree = SineIn(normalizedInput, 1.0f, START_DEG, END_DEG);

	// ラジアンへ変換
	float rotPow = rotPowDegree * DX_PI_F / 180.0f;

	// スティックの方向ベクトル
	float dirX = 0.0f;
	float dirY = 0.0f;
	if (stickInput > 0.0001f) {
		dirX = rightStickX / stickInput;
		dirY = rightStickY / stickInput;
	}

	// 角度に反映
	transform_->angle_.y += dirX * rotPow * PAD_SENSITIVITY;
	transform_->angle_.x += dirY * rotPow * PAD_SENSITIVITY;

	// ピッチ角の角度制限（真上や真下を向きすぎないようにする）
	if (isLimit && transform_->angle_.x > LIMIT_X_DW_RAD)
	{
		transform_->angle_.x = LIMIT_X_DW_RAD;
	}
	if (isLimit && transform_->angle_.x < LIMIT_X_UP_RAD)
	{
		transform_->angle_.x = LIMIT_X_UP_RAD;
	}
}

void Camera::RotMouse(bool isLimit)
{
	// 現在のマウス座標を取得
	GetMousePoint(&mousePosX_, &mousePosY_);

	// 画面中央からのマウスの移動量を調べる
	int deltaX = mousePosX_ - Application::SCREEN_SIZE_X / 2;
	int deltaY = mousePosY_ - Application::SCREEN_SIZE_Y / 2;

	// マウスの移動量が一定のしきい値以下であれば処理をスキップ
	if ((float)std::abs(deltaX) < THRESHOLD && (float)std::abs(deltaY) < THRESHOLD)
	{
		// マウスカーソルを画面中央に戻す
		SetMousePoint(Application::SCREEN_SIZE_X / 2, Application::SCREEN_SIZE_Y / 2);
		return;
	}

	// マウスの移動量からカメラの回転量を更新する
	transform_->angle_.y += deltaX * MOUSE_SENSITIVITY;
	transform_->angle_.x += deltaY * MOUSE_SENSITIVITY;

	// ピッチ角の角度制限（真上や真下を向きすぎないようにする）
	if (isLimit && transform_->angle_.x > LIMIT_X_DW_RAD)
	{
		transform_->angle_.x = LIMIT_X_DW_RAD;
	}
	if (isLimit && transform_->angle_.x < LIMIT_X_UP_RAD)
	{
		transform_->angle_.x = LIMIT_X_UP_RAD;
	}

	// マウスカーソルを画面中央に戻す
	SetMousePoint(Application::SCREEN_SIZE_X / 2, Application::SCREEN_SIZE_Y / 2);
}

void Camera::TargetPosUpdateTarget(MATRIX mat)
{
	// 回転させた相対座標
	VECTOR targetLocalRotPos = VTransform(FOLLOW_TARGET_LOCAL_POS, mat);

	// カメラ座標との高さを一致させるためカメラ座標から回転させた相対座標を足す
	targetPos_ = VAdd(targetTransform_->pos_, targetLocalRotPos);

	// 3Dサウンドのリスナーの位置とリスナーの前方位置を設定する
	Set3DSoundListenerPosAndFrontPos_UpVecY(transform_->pos_, targetPos_);
}

void Camera::TargetPosUpdateCatRobot(MATRIX mat)
{
	// 回転させた相対座標
	VECTOR targetLocalRotPos = VTransform(CATROBOT_TARGET_LOCAL_POS, mat);

	// カメラ座標との高さを一致させるためカメラ座標から回転させた相対座標を足す
	targetPos_ = VAdd(catRobot_->GetHeadPos(), targetLocalRotPos);

	// 3Dサウンドのリスナーの位置とリスナーの前方位置を設定する
	Set3DSoundListenerPosAndFrontPos_UpVecY(transform_->pos_, targetPos_);
}

void Camera::CameraPosUpdateTarget(MATRIX mat)
{
	// 回転させた相対座標
	VECTOR targetLocalRotPos = VTransform(FOLLOW_CAMERA_LOCAL_POS, mat);

	// カメラ座標との高さを一致させるためカメラ座標から回転させた相対座標を足す
	transform_->pos_ = VAdd(targetTransform_->pos_, targetLocalRotPos);
}

void Camera::CameraPosUpdateCatRobot(MATRIX mat)
{
	// 回転させた相対座標
	VECTOR targetLocalRotPos = VTransform(CATROBOT_CAMERA_LOCAL_POS, mat);

	// カメラ座標との高さを一致させるためカメラ座標から回転させた相対座標を足す
	transform_->pos_ = VAdd(catRobot_->GetHeadPos(), targetLocalRotPos);
}

#pragma once

#include <DxLib.h>
#include "Camera.h"

class Camera;

namespace CameraUtility
{
	namespace
	{
		// カメラポインタ
		Camera* camera_ = nullptr;
	}

	// カメラのポインタをセット
	void SetCameraPoint(Camera* camera);

	// カメラの座標を渡す
	VECTOR GetCameraPos(void);

	// カメラのアングルを渡す
	VECTOR GetCameraAngle(void);

	// カメラのモードを変更
	void ChangeCameraMode(Camera::MODE mode, VECTOR pos = {}, VECTOR angle = {});

	// カメラの回転行列を渡す
	MATRIX  GetCameraMatrix(void);

	// 指定の座標にカメラの回転を適用する
	VECTOR CameraRotToPos(VECTOR pos);

	// 指定の角度を行列に変換し、カメラの回転を反映する
	MATRIX AngleToMatrix(VECTOR angle);

	// ローカル座標とカメラ座標を足す
	VECTOR AddCameraPosLocalPos(VECTOR localPos);
}


#pragma once

#include <vector>
#include "../../Component/Component.h"
#include "../../Component/Transform/Transform.h"
#include "../../../Collision/3DCollider/CapsuleCollider.h"
#include "CatRobotInfo.h"
#include "CatRobotAttackInfo.h"
#include "Attack/Attack1/Attack1Info.h"

// 前方宣言
class Transform;
class Render3D;
class Animation;
class CapsuleCollider;
class SphereCollider;
class Attack1;
class PlateAttack;
class CutleryAttack;

class CatRobot : public Component
{
public:
	// 体力設定
	static constexpr int DEFAULT_HP = 52;	// 初期HP
	static constexpr int WAVE_1_HP = DEFAULT_HP - 7;	// 初期HP
	static constexpr int WAVE_2_HP = WAVE_1_HP - 15;	// 初期HP
	static constexpr int WAVE_3_HP = WAVE_2_HP - 15;	// 初期HP

public:
	CatRobot(void);				// コンストラクタ
	~CatRobot(void);			// デストラクタ

	void Load(void) override;	// 読み込み
	void Init(void) override;	// 初期化
	void Update(void) override;	// 更新
	void Draw2D(void) override;	// 2D描画

public:
	// Transformを返す
	Transform* GetTransform(void) { return transform_; }

	// 頭座標を返す
	VECTOR GetHeadPos(void) { return capsuleCollder_->GetStart(); }

	// 状態を取得
	CAT_ROBOT_STATE GetState(void)const { return stateCtrl_.state_; }
	CAT_ROBOT_ATTACK_STATE GetAttackState(void)const { return stateCtrl_.attackState_; }

	// 状態を変更させる
	void ChangeState(CAT_ROBOT_STATE state);

	// プレイヤーのTransformポインタを取得
	void SetPlayerTransform(const Transform* transform) { playerTransform_ = transform; }

	// HPを返す
	int GetNowHP(void) { return info_.hp_; }

	// 攻撃のポインタを返す
	const std::vector<PlateAttack*>& GetPlateAttack(void) { return plateAttack_; }
	const std::vector<CutleryAttack*>& GetCutleryAttack(void) { return cutleryAttack_; }

	// 攻撃の座標参照を返す
	const VECTOR& GetPlateCutleryAttackPos(void) { return info_.plateCutleryAttackPos_; }

	// 猫ロボットのステータスを現在ウェーブに合う設定にしなおす
	void SetCatRobotData(void);

	// 猫ロボットのステータスを現在ウェーブに合うパラメータに設定しなおす
	void ResetParam(void);

	int GetUsePlateNum(void) const { return info_.usePlateNum_; }
	const std::vector<CutleryAttack*>& GetUseCutleryAttack(void) const { return useCutleryAttack_; }

private:
	// 状態別更新処理
	void UpdateState(void);

	// 行動状態
	// 状態別初期化
	static void InitIdle(CatRobot& catRobot);		// 待機
	static void InitMove(CatRobot& catRobot);		// 移動
	static void InitAttack(CatRobot& catRobot);		// 攻撃
	static void InitChance(CatRobot& catRobot);		// プレイヤーの攻撃チャンス
	static void InitDead(CatRobot& catRobot);		// 死亡
	static void InitEnd(CatRobot& catRobot);		// 終了
	// 状態別更新
	static void UpdateIdle(CatRobot& catRobot);		// 待機
	static void UpdateMove(CatRobot& catRobot);		// 移動
	static void UpdateAttack(CatRobot& catRobot);	// 攻撃
	static void UpdateChance(CatRobot& catRobot);	// プレイヤーの攻撃チャンス
	static void UpdateDead(CatRobot& catRobot);		// 死亡
	static void UpdateEnd(CatRobot& catRobot);		// 終了

	// 攻撃状態
	// 状態別初期化
	static void InitAttackSelect(CatRobot& catRobot);		// 攻撃選択
	static void InitAttack1(CatRobot& catRobot);			// 食材爆撃
	static void InitAttack2(CatRobot& catRobot);			// お皿攻撃左右
	static void InitAttack3(CatRobot& catRobot);			// お皿攻撃上下
	static void InitAttack4(CatRobot& catRobot);			// ナイフ攻撃左右
	static void InitAttack5(CatRobot& catRobot);			// ナイフ攻撃上下
	static void InitAttack6(CatRobot& catRobot);			/// お皿攻撃左右(ランダム)
	static void InitAttack7(CatRobot& catRobot);			/// お皿攻撃上下(ランダム)
	static void InitAttack8(CatRobot& catRobot);			/// お皿攻撃-+(L字)
	static void InitAttack9(CatRobot& catRobot);			/// お皿攻撃++(L字)
	static void InitAttack10(CatRobot& catRobot);			// ナイフ攻撃-+(L字)
	static void InitAttack11(CatRobot& catRobot);			// ナイフ攻撃++(L字)
	static void InitAttackEnd(CatRobot& catRobot);			// 攻撃終了
	// 状態別更新
	static void UpdateAttackSelect(CatRobot& catRobot);		// 攻撃選択
	static void UpdateAttack1(CatRobot& catRobot);			// 食材爆撃
	static void UpdateAttack2(CatRobot& catRobot);			// お皿攻撃左右
	static void UpdateAttack3(CatRobot& catRobot);			// お皿攻撃上下
	static void UpdateAttack4(CatRobot& catRobot);			// ナイフ攻撃左右
	static void UpdateAttack5(CatRobot& catRobot);			// ナイフ攻撃上下
	static void UpdateAttack6(CatRobot& catRobot);			// お皿攻撃左右(ランダム)
	static void UpdateAttack7(CatRobot& catRobot);			// お皿攻撃上下(ランダム)
	static void UpdateAttack8(CatRobot& catRobot);			// お皿攻撃-+(L字)
	static void UpdateAttack9(CatRobot& catRobot);			// お皿攻撃++(L字)
	static void UpdateAttack10(CatRobot& catRobot);			// ナイフ攻撃-+(L字)
	static void UpdateAttack11(CatRobot& catRobot);			// ナイフ攻撃++(L字)
	static void UpdateAttackEnd(CatRobot& catRobot);		// 攻撃終了
	// 攻撃状態を変更させる
	void ChangeAttackState(CAT_ROBOT_ATTACK_STATE state);

	// プレイヤーの攻撃チャンス状態
	// 状態別初期化
	static void InitChanceStart(CatRobot& catRobot);	// 攻撃を受けられる位置まで移動する
	static void InitChanceStun(CatRobot& catRobot);		// スタンして無防備になる(プレイヤーの攻撃チャンス)
	static void InitChanceEnd(CatRobot& catRobot);		// スタンから回復し、通常行動へ戻る
	// 状態別更新
	static void UpdateChanceStart(CatRobot& catRobot);	// 攻撃を受けられる位置まで移動する
	static void UpdateChanceStun(CatRobot& catRobot);	// スタンして無防備になる(プレイヤーの攻撃チャンス)
	static void UpdateChanceEnd(CatRobot& catRobot);	// スタンから回復し、通常行動へ戻る
	// プレイヤーの攻撃チャンス状態を変更させる
	void ChangeChanceState(CAT_ROBOT_CHANCE_STATE state);

private:
	// コンポーネント追加
	void AddComponents(void);

	// 攻撃1の初期化処理
	void InitUseAttack1(void);
	// 攻撃1のコンポーネント
	void Attack1Component(ATTACK1_TAG tag, int useNum);

	// 攻撃4のコンポーネント
	void ComponentAttack4(void);
	// 攻撃5のコンポーネント
	void ComponentAttack5(void);
	// 攻撃10のコンポーネント
	void ComponentAttack10(void);
	// 攻撃11のコンポーネント
	void ComponentAttack11(void);
	// 攻撃4,5のコンポーネント
	void CutleryComponent(int useNum);
	// カトラリーの初期化処理
	void CutleryInit(int useNum);

	// 無敵時間を更新
	void UpdateInvincible(void);

	// アルファ値更新
	void UpdateAlpha(void);

	// 移動処理
	void Move(void);

	// 移動方向を算出 
	// 引数をtrueにするとプレイヤーから離れる方向を算出
	void GetDirectionToPlayer(bool isRetreat = false);

	// 攻撃1（食材攻撃）
	void ResetAttack1Pos(void);							// 座標決め
	bool IsFarEnough(VECTOR pos, float rad, int i = 0);	// 攻撃の範囲が重なっていなかったらtrueを返す（円で見る）

	// 攻撃2,3（お皿攻撃）
	void UpdatePlateAttack(void);							// お皿攻撃更新処理
	void ResetPlateAttackPos(bool leftRight, bool random);	// 座標決め
	int FixsedPlateIdleTime(bool leftRight, int num);		// 固定待ち時間を決める
	float FixsedPlateMoveSpeed(bool leftRight);				// 固定待ち移動速度確認

	// 攻撃4,5（カトラリー攻撃）
	void UpdateCutleryAttack(void);					// カトラリー攻撃更新処理
	void ResetCutleryAttackPos(bool leftRight);		// 座標決め

	// 攻撃6,7（お皿のランダム攻撃）
	int RandomPlateIdleTime(bool leftRight);				// ランダムな待ち時間を決める
	float RandomPlateMoveSpeed(bool leftRight);				// ランダムな移動速度確認

	// 攻撃8,9（お皿のL字攻撃）
	void ResetPlateAttackLShapePos(bool plusMines);			// 座標決め
	int LShapePlateIdleTime(bool plusMines, int num);		// L字待ち時間を決める
	float LShapePlateMoveSpeed(bool plusMines);				// L字待ち移動速度確認

	// 攻撃10,11（カトラリーのL字攻撃）
	void ResetCutleryAttackLShapePos(bool plusMines);		// 座標決め
	int LShapeCutleryIdleTime(bool plusMines, int num);		// L字待ち時間を決める
	float LShapeCutleryMoveSpeed(bool plusMines);			// L字待ち移動速度確認

	// 攻撃向き決め
	VECTOR SelectAttackDir(bool leftRight);

	// ダメージを与える
	void SetDamage(void);

	// 攻撃1回分の終了処理
	// 残り回数があれば同じ攻撃をもう一度行い、なければ攻撃終了状態へ遷移する
	void FinishOneAttack(void);

	// 角度を更新
	bool UpdateAngle(VECTOR targetAngle, bool isRetern = false);

	// 衝突判定の検知
	void OnCollision(Collider* other) override;

	// 描画系
	void DrawHP(void);				// HP描画
	void DrawAttackChance(void);	// 攻撃チャンス描画

private:
	// コンポーネント
	Transform* transform_ = nullptr;
	CapsuleCollider* capsuleCollder_ = nullptr;
	Render3D* render3D_ = nullptr;
	Animation* animation_ = nullptr;

	// 攻撃コンポーネント
	std::vector<Attack1*> attack1_;		// 攻撃1
	std::vector<Attack1*> useAttack1_;	// 使用する攻撃1
	std::vector<PlateAttack*> plateAttack_;	// 攻撃2,3
	std::vector<CutleryAttack*> useCutleryAttack_;// 使用する攻撃4,5
	std::vector<CutleryAttack*> cutleryAttack_;// 攻撃4,5

	// プレイヤーTransform
	const Transform* playerTransform_ = nullptr;

private:
	// 猫ロボット情報
	CatRobotInfo info_;

	// 猫ロボット攻撃情報
	CatRobotAttackData catRobotAttackData_;
	// 攻撃1（食材攻撃）
	Attack1Data attack1Data_;
	// 攻撃2,3（お皿攻撃）
	PlateAttckData attack2Data_;
	PlateAttckData attack3Data_;
	// 攻撃4,5（カトラリー攻撃）
	CutleryAttackData attack4Data_;
	CutleryAttackData attack5Data_;
	// 攻撃6,7（お皿のランダム攻撃）
	PlateRandomAttckData attack6Data_;
	PlateRandomAttckData attack7Data_;
	// 攻撃8,9（お皿のL字攻撃）
	PlateAttckData attack8Data_;
	PlateAttckData attack9Data_;
	// 攻撃10,11（カトラリー攻撃）
	CutleryAttackData attack10Data_;
	CutleryAttackData attack11Data_;

	// 猫ロボットUI情報
	CatRobotUiInfo uiInfo_;

	// 猫ロボット状態情報
	CatRobotStateCtrl stateCtrl_;
};
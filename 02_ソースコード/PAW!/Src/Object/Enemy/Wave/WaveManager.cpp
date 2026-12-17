#include "../../../System/Fader/Fader.h"
#include "../../../Scene/SceneManager.h"

#include "WaveManager.h"

WaveManager* WaveManager::instance_ = nullptr;

WaveManager::WaveManager(void)
{
}

WaveManager::~WaveManager(void)
{
}

void WaveManager::AddWave(std::unique_ptr<WaveBase> wave, Player* player, std::vector<Rat*> rats, CatRobot* catRobot, Camera* camera)
{
	// ウェーブの追加
	wave->SetRatCatRobotPoint(player, rats, catRobot, camera);
	waves_.push_back(std::move(wave));
	if (waves_.size() <= 1)
	{
		// 最初のウェーブだったらウェーブ開始処理を行う
		waves_.front()->StartInWave();
		// ウェーブタグを保存する
		SceneManager::GetInstance()->SetWaveTag(waves_.front()->GetWaveTag());
	}
}

void WaveManager::Update()
{
	// 全てのウェーブが終わっていたら処理しない
	if (currentWaveIndex_ >= (int)waves_.size())
		return;

	// 現在のウェーブを取得して更新
	auto& wave = waves_[currentWaveIndex_];
	wave->Update();

	if (Fader::GetInstance()->GetState() == Fader::STATE::FADE_OUT)return;

	// 現在のウェーブがクリアしていたら
	if (wave->GetState() == WaveBase::WAVE_STATE::CLEARED)
	{
		// ウェーブを加算
		currentWaveIndex_++;
		if (currentWaveIndex_ < (int)waves_.size())
		{
			// ウェーブが終わっていなかったらクリア情報を保存する
			waveIsClear_ = true;
			// 次のウェーブを開始させる
			waves_[currentWaveIndex_]->StartInWave();
			// ウェーブタグを保存する
			SceneManager::GetInstance()->SetWaveTag(waves_[currentWaveIndex_]->GetWaveTag());
		}
	}
}

void WaveManager::Draw(void)
{
	// 全てのウェーブが終わっていたら処理しない
	if (currentWaveIndex_ >= (int)waves_.size())
		return;

	// 現在のウェーブを取得して更新
	auto& wave = waves_[currentWaveIndex_];
	wave->Draw();
}

WaveBase* WaveManager::GetCurrentWave()
{
	// 全てのウェーブが終わっていないなら
	if (currentWaveIndex_ < (int)waves_.size())
	{
		// 現在のウェーブを取得
		return waves_[currentWaveIndex_].get();
	}

	return nullptr;
}

WaveBase* WaveManager::GetNextWave(void)
{
	int nextWaveIndex = currentWaveIndex_ + 1;

	// まだ次のWAVEが残っていたら
	if (nextWaveIndex < (int)waves_.size())
	{
		// 次のウェーブを取得
		return waves_[nextWaveIndex].get();
	}

	// 次に控えているWAVEがなかったらnullptrを返す
	return nullptr;
}

WAVE_TAG WaveManager::GetNowWaveTag(void)
{
	// 全てのウェーブが終わっていないなら
	if (currentWaveIndex_ < (int)waves_.size())
	{
		// 現在のウェーブを取得しウェーブの種類を返す
		return waves_[currentWaveIndex_]->GetWaveTag();
	}

	// ウェーブ終了していればMAXを返す
	return WAVE_TAG::MAX;
}

bool WaveManager::AllCleared(void) const
{
	// 全てのウェーブが終わっていたらtrue
	return currentWaveIndex_ >= (int)waves_.size();
}


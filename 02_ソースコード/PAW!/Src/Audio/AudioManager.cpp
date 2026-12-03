#include "AudioManager.h"

#include <DxLib.h>
#include <algorithm>
#include "SoundTable.h"

AudioManager* AudioManager::instance_ = nullptr;

AudioManager::AudioManager(void)
{
	currentBgm_ = SoundID::NON;
	bgmVolume_ = 255;
	seVolume_ = 255;
	masterVolume_ = 255;

	bgmFadeState_ = BgmFadeState::NONE;
	bgmFadeElapsed_ = 0;
	bgmFadeDuration_ = 0;

	bgmFadeStartVolume_ = 1.0f;
	bgmFadeTargetVolume_ = 1.0f;
	bgmFadeVolume_ = 1.0f;
}

AudioManager::~AudioManager()
{
	// 念のため削除関数
	DeleteAll();
}

void AudioManager::Init(void)
{
	// 現在再生されているBGM
	currentBgm_ = SoundID::NON;

	bgmVolume_ = 255;		// bgm音量
	seVolume_ = 255;		// se音量
	masterVolume_ = 255;	// master音量

	bgmFadeState_ = BgmFadeState::NONE;
	bgmFadeElapsed_ = 0;
	bgmFadeDuration_ = 0;

	bgmFadeStartVolume_ = 1.0f;
	bgmFadeTargetVolume_ = 1.0f;
	bgmFadeVolume_ = 1.0f;
}

void AudioManager::Update(void)
{
	// フェード中でなければ終了
	if (bgmFadeState_ == BgmFadeState::NONE)
		return;

	// 経過フレームを加算
	bgmFadeElapsed_++;

	// フェード進行率を計算
	float t =
		static_cast<float>(bgmFadeElapsed_) /
		static_cast<float>(bgmFadeDuration_);

	// 0～1に収める
	t = std::clamp(t, 0.0f, 1.0f);

	// 開始音量から目標音量へ補間
	bgmFadeVolume_ =
		bgmFadeStartVolume_ +
		(bgmFadeTargetVolume_ - bgmFadeStartVolume_) * t;

	// 音量を反映
	UpdateBgmVolume();

	// フェード完了
	if (bgmFadeElapsed_ >= bgmFadeDuration_)
	{
		bgmFadeVolume_ = bgmFadeTargetVolume_;
		bgmFadeState_ = BgmFadeState::NONE;

		// 最終音量を反映
		UpdateBgmVolume();

		// フェードアウト完了ならBGMを停止
		if (bgmFadeTargetVolume_ <= 0.0f)
		{
			auto it = handles_.find(currentBgm_);

			if (it != handles_.end())
			{
				StopSoundMem(it->second.handle);
			}

			currentBgm_ = SoundID::NON;

			// 次回再生時に備えて初期化
			bgmFadeVolume_ = 1.0f;
		}
	}
}

void AudioManager::LoadSceneSound(LoadScene scene)
{
	// 空のテーブルを用意
	const std::unordered_map<SoundID, SoundData>* table = nullptr;

	// シーンで読み込みたいテーブルを切り替える
	switch (scene)
	{
	case LoadScene::SYSTEM: table = &SoundTable_System::Table; break;
	case LoadScene::TITLE: table = &SoundTable_Title::Table; break;
	case LoadScene::GAME:  table = &SoundTable_Game::Table; break;
	case LoadScene::GAME_OVER:  table = &SoundTable_GameOver::Table; break;
	case LoadScene::GAME_CLEAR:  table = &SoundTable_GameClear::Table; break;
	}

	// 存在しないテーブルを選んでいたら処理しない
	if (!table) return;

	// 指定したテーブルのサウンドを全て読み込む
	for (auto& [id, data] : *table)
	{
		// 既に読み込まれていたら削除
		auto it = handles_.find(id);
		if (it != handles_.end())
		{
			DeleteSoundMem(it->second.handle);
			handles_.erase(it);
		}

		// サウンドを読み込む
		SoundResource res;

		// 3Dサウンドだったら読み込むサウンドを3Dサウンド用に
		if (data.type == SoundType::SE_3D)
			SetCreate3DSoundFlag(true);

		// ピッチの変更
		if (data.pith != 0.0f)
		{
			SetCreateSoundPitchRate(data.pith);
		}

		// 曲の長さの変更
		if (data.stretchRate != 0.0f)
		{
			// ピッチの変更
			SetCreateSoundTimeStretchRate(data.stretchRate);
		}

		// イントロ付きBGMか？
		if (data.type == SoundType::BGM && !data.introPath.empty())
		{
			// 第一引数：イントロ
			// 第二引数：ループ部分
			res.handle = LoadSoundMem2(
				data.introPath.c_str(),
				data.path.c_str()
			);
		}
		else
		{
			// 通常のサウンドを読み込む
			res.handle = LoadSoundMem(data.path.c_str());
		}

		// サウンド変更に使用したものは戻しておく
		SetCreateSoundPitchRate(1.0f);
		SetCreateSoundTimeStretchRate(1.0f);
		SetCreate3DSoundFlag(false);

		res.volume = data.volume;
		res.type = data.type;

		handles_[id] = res;
	}
}

void AudioManager::DeleteSceneSound(LoadScene scene)
{
	// 空のテーブルを用意
	const std::unordered_map<SoundID, SoundData>* table = nullptr;

	// シーンで削除したいテーブルを切り替える
	switch (scene)
	{
	case LoadScene::SYSTEM: table = &SoundTable_System::Table; break;
	case LoadScene::TITLE: table = &SoundTable_Title::Table; break;
	case LoadScene::GAME:  table = &SoundTable_Game::Table; break;
	case LoadScene::GAME_OVER:  table = &SoundTable_GameOver::Table; break;
	case LoadScene::GAME_CLEAR:  table = &SoundTable_GameClear::Table; break;
	}

	// 存在しないテーブルを選んでいたら処理しない
	if (!table) return;

	// 指定したテーブルのサウンドを削除する
	for (auto& [id, _] : *table)
	{
		// IDからサウンドハンドルを抽出
		auto it = handles_.find(id);

		// サウンドが読み込まれているか？
		if (it != handles_.end())
		{
			// 削除する
			DeleteSoundMem(it->second.handle);

			// 配列からも削除
			handles_.erase(it);
		}
	}
}

void AudioManager::PlayBGM(SoundID id, bool fade, int fadeFrame)
{
	// IDからサウンドハンドルを抽出
	auto it = handles_.find(id);

	// サウンドが読み込まれているか？
	if (it == handles_.end())
		// 読み込まれていないので終了
		return;

	// 現在のBGMが同じならスキップ
	if (currentBgm_ == id && CheckSoundMem(it->second.handle))
		return;

	// 別のBGMが再生中なら停止
	if (currentBgm_ != SoundID::NON)
		StopBGM();

	// BGMを更新
	currentBgm_ = id;

	// フェードインなら音量0から開始
	if (fade)
	{
		bgmFadeVolume_ = 0.0f;
	}
	else
	{
		bgmFadeVolume_ = 1.0f;
	}

	// 再生前に音量を設定
	UpdateBgmVolume();

	// BGMなのでループ再生
	PlaySoundMem(it->second.handle, DX_PLAYTYPE_LOOP, true);

	// フェードイン開始
	if (fade)
	{
		StartBgmFade(
			BgmFadeState::FADE_IN,
			0.0f,
			1.0f,
			fadeFrame
		);
	}
}

void AudioManager::StopBGM(bool fade, int fadeFrame)
{
	// 何も再生されていないなら何もしない
	if (currentBgm_ == SoundID::NON)
		return;

	// フェードアウトしないなら即時停止
	if (!fade)
	{
		auto it = handles_.find(currentBgm_);

		if (it != handles_.end())
		{
			StopSoundMem(it->second.handle);
		}

		currentBgm_ = SoundID::NON;

		bgmFadeState_ = BgmFadeState::NONE;
		bgmFadeVolume_ = 1.0f;

		return;
	}

	// 現在の音量から0までフェードアウト
	StartBgmFade(
		BgmFadeState::FADE_OUT,
		bgmFadeVolume_,
		0.0f,
		fadeFrame
	);
}

void AudioManager::PlaySE(SoundID id, const VECTOR* pos, float dis)
{
	// IDからサウンドハンドルを抽出
	auto it = handles_.find(id);

	// サウンドが読み込まれているか？
	if (it == handles_.end())
		// 読み込まれていないので終了
		return;

	// 実音量を計算
	auto sound = it->second;

	// 3Dサウンドだったら出力座標を設定
	if (sound.type == SoundType::SE_3D)
	{
		// 聞こえる範囲を設定
		Set3DRadiusSoundMem(dis, sound.handle);

		// 引数で座標が設定されていれば
		if (pos)
		{
			Set3DPositionSoundMem(*pos, sound.handle);
		}
		else
		{
			Set3DPositionSoundMem({ 0.0f,0.0f,0.0f }, sound.handle);
		}
	}

	// 音量を設定
	int volume = static_cast<int>(sound.volume * (seVolume_ / 255.0f) * (masterVolume_ / 255.0f));
	ChangeVolumeSoundMem(volume, sound.handle);

	// SEは複数同時再生を許可
	PlaySoundMem(sound.handle, DX_PLAYTYPE_BACK, true);
}

void AudioManager::DeleteAll(void)
{
	// サウンドが1つも読み込まれてないなら処理しない
	if (handles_.empty())
		return;

	// 全てのサウンドを検索
	for (auto& [id, data] : handles_)
	{
		// エラーサウンドかをチェック
		if (CheckSoundMem(data.handle) != -1)
		{
			// 削除する
			DeleteSoundMem(data.handle);
		}
	}

	// 配列をクリア
	handles_.clear();
}

void AudioManager::SetBgmVolume(int volume)
{
	// 0 ～ 255 までに収める
	bgmVolume_ = std::clamp(volume, 0, 255);

	// 別のBGMが再生中
	if (currentBgm_ != SoundID::NON)
	{
		// IDからサウンドハンドルを抽出
		auto it = handles_.find(currentBgm_);

		// サウンドが読み込まれているか？
		if (it != handles_.end())
		{
			// 実音量を計算
			auto& sound = it->second;
			int volume = static_cast<int>(sound.volume * (bgmVolume_ / 255.0f) * (masterVolume_ / 255.0f));

			// 音量を変更
			ChangeVolumeSoundMem(volume, sound.handle);
		}
	}
}

void AudioManager::SetSeVolume(int volume)
{
	// 0 ～ 255 までに収める
	seVolume_ = std::clamp(volume, 0, 255);
}

void AudioManager::SetMasterVolume(int volume)
{
	// 0 ～ 255 までに収める
	masterVolume_ = std::clamp(volume, 0, 255);

	// 再生中のBGMに即時反映
	if (currentBgm_ != SoundID::NON)
	{
		// IDからサウンドハンドルを抽出
		auto it = handles_.find(currentBgm_);

		// サウンドが読み込まれているか？
		if (it != handles_.end())
		{
			// 実音量を計算
			auto& sound = it->second;
			int volume = static_cast<int>(sound.volume * (bgmVolume_ / 255.0f) * (masterVolume_ / 255.0f));

			// 音量を変更
			ChangeVolumeSoundMem(volume, sound.handle);
		}
	}
}

void AudioManager::StartBgmFade(BgmFadeState state, float startVolume, float targetVolume, int durationFrames)
{
	// フェード状態を設定
	bgmFadeState_ = state;

	// フェード時間が0以下なら即時反映
	if (durationFrames <= 0)
	{
		bgmFadeVolume_ = targetVolume;
		bgmFadeState_ = BgmFadeState::NONE;

		UpdateBgmVolume();
		return;
	}

	// フェード情報を設定
	bgmFadeElapsed_ = 0;
	bgmFadeDuration_ = durationFrames;

	bgmFadeStartVolume_ = startVolume;
	bgmFadeTargetVolume_ = targetVolume;

	bgmFadeVolume_ = startVolume;

	UpdateBgmVolume();
}

void AudioManager::UpdateBgmVolume(void)
{
	// 現在のBGMがないなら終了
	if (currentBgm_ == SoundID::NON)
		return;

	// IDからサウンドハンドルを抽出
	auto it = handles_.find(currentBgm_);

	// 読み込まれていないなら終了
	if (it == handles_.end())
		return;

	auto& sound = it->second;

	// 音量を計算
	float volume =
		sound.volume *
		(bgmVolume_ / 255.0f) *
		(masterVolume_ / 255.0f) *
		bgmFadeVolume_;

	// 0～255に収める
	int finalVolume = static_cast<int>(
		std::clamp(volume, 0.0f, 255.0f)
		);

	// 音量を反映
	ChangeVolumeSoundMem(finalVolume, sound.handle);
}

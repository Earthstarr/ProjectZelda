#pragma once

class SoundManager
{
	DECLARE_SINGLE(SoundManager);

	~SoundManager();

public:
	
	void Init(HWND hwnd);

	void Play(const wstring& key, bool loop = false);

	LPDIRECTSOUND GetSoundDevice() { return _soundDevice; }

	bool IsSoundEnabled() const
	{
		return _soundEnabled;
	}

	void PlayBGM(const wstring& key, int volume = 0);
	void StopBGM();
	LPDIRECTSOUNDBUFFER DuplicateBuffer(LPDIRECTSOUNDBUFFER original);
	LPDIRECTSOUNDBUFFER PlayDuplicate(const wstring& key, int volume = 0, bool loop = false);
	LPDIRECTSOUNDBUFFER _currentBGM = nullptr;

private:
	LPDIRECTSOUND _soundDevice = nullptr; // 사운드 카드
	bool _soundEnabled = true;
};


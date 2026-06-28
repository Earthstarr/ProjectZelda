#pragma once
#include "ResourceBase.h"

enum class SoundType
{
	BGM,
	Normal,
};

class Sound : public ResourceBase
{
public:
	Sound();
	virtual ~Sound();
	
	bool LoadWave(fs::path fullPath);
	void Play(bool loop = false);
	void Stop(bool reset = false);
	void SetVolume(int volume);
	void SetPlaybackSpeed(float speed);
	LPDIRECTSOUNDBUFFER GetBuffer() const { return _soundBuffer; }
	WAVEFORMATEX* GetWaveFormat() { return &_waveFormat; }


private:
	virtual void LoadFile(const wstring& path) {}
	virtual void SaveFile(const wstring& path) {}

private:
	LPDIRECTSOUNDBUFFER _soundBuffer = nullptr;
	DSBUFFERDESC _bufferDesc = {};
	WAVEFORMATEX _waveFormat;
	int _volume = 0;
};

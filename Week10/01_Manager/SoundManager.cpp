#include "pch.h"
#include "SoundManager.h"
#include "ResourceManager.h"
#include "Sound.h"

SoundManager::~SoundManager()
{
	if (_soundDevice)
		_soundDevice->Release();
}

void SoundManager::Init(HWND hwnd)
{
	// 사운드 디바이스 생성
	if (FAILED(::DirectSoundCreate(NULL, &_soundDevice, NULL)))
	{
		//::MessageBox(NULL, L"사운드디바이스생성실패", L"SYSTEM ERROR", MB_OK);
		_soundEnabled = false;
		return;
	}

	// 사운드 디바이스 협조레벨 설정
	if (FAILED(_soundDevice->SetCooperativeLevel(hwnd, DSSCL_PRIORITY)))
	{
		//::MessageBox(NULL, L"사운드디바이스 협조레벨 설정", L"SYSTEM ERROR", MB_OK);
		_soundEnabled = false;
		_soundDevice = nullptr;
		return;
	}
	_soundEnabled = true;
}

void SoundManager::Play(const wstring& key, bool loop /*= false*/)
{
	if (!_soundEnabled)
		return;

	Sound* sound = GET_SINGLE(ResourceManager)->GetSound(key);
	if (sound == nullptr)
		return;

	sound->Play(loop);
}

void SoundManager::PlayBGM(const wstring& key, int volume)
{
	// 기존 BGM 끄기
	StopBGM();

	Sound* sound = GET_SINGLE(ResourceManager)->GetSound(key);
	if (sound == nullptr)
		return;

	// 복제
	LPDIRECTSOUNDBUFFER dup = DuplicateBuffer(sound->GetBuffer());
	if (!dup)
		return;

	dup->SetCurrentPosition(0);
	dup->SetVolume(volume);
	dup->SetFrequency(sound->GetWaveFormat()->nSamplesPerSec);

	// 루프로 재생
	dup->Play(0, 0, DSBPLAY_LOOPING);

	_currentBGM = dup;  // 저장해서 나중에 Stop 가능하게
}

void SoundManager::StopBGM()
{
	if (_currentBGM)
	{
		_currentBGM->Stop();
		_currentBGM->Release();
		_currentBGM = nullptr;
	}
}



LPDIRECTSOUNDBUFFER SoundManager::DuplicateBuffer(LPDIRECTSOUNDBUFFER original)
{
	if (_soundDevice == nullptr || original == nullptr)
		return nullptr;

	LPDIRECTSOUNDBUFFER newBuffer = nullptr;
	if (FAILED(_soundDevice->DuplicateSoundBuffer(original, &newBuffer)))
		return nullptr;

	return newBuffer;
}

LPDIRECTSOUNDBUFFER SoundManager::PlayDuplicate(const wstring& key, int volume, bool loop)
{
	if (!_soundEnabled)
		return nullptr;

	Sound* sound = GET_SINGLE(ResourceManager)->GetSound(key);
	if (sound == nullptr)
		return nullptr;

	LPDIRECTSOUNDBUFFER original = sound->GetBuffer();
	if (original == nullptr)
		return nullptr;

	// 복제
	LPDIRECTSOUNDBUFFER dup = DuplicateBuffer(original);
	if (dup == nullptr)
		return nullptr;

	// 재생 상태 초기화
	dup->Stop();
	dup->SetCurrentPosition(0);		

	// 음량 조절
	dup->SetVolume(volume);

	// 원본 주파수 가져옴
	DWORD freq = sound->GetWaveFormat()->nSamplesPerSec;
	dup->SetFrequency(freq);

	if (loop)
		dup->Play(0, 0, DSBPLAY_LOOPING);
	else
		dup->Play(0, 0, 0);

	return dup;
}

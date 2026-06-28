#include "pch.h"
#include "Sound.h"
#include "SoundManager.h"

Sound::Sound()
{

}

Sound::~Sound()
{
	if (_soundBuffer)
		_soundBuffer->Release();
}

bool Sound::LoadWave(fs::path fullPath)
{
	if (!GET_SINGLE(SoundManager)->IsSoundEnabled())
		return false;

	if (fullPath.extension() != L".wav")
		return false;

	HMMIO file = ::mmioOpen((WCHAR*)fullPath.c_str(), NULL, MMIO_READ);
	if (file == 0)
	{
		::MessageBox(NULL, L"사운드 파일 없음", L"", MB_OK);
		return false;
	}

	MMCKINFO parent;
	::memset(&parent, 0, sizeof(parent));
	parent.fccType = mmioFOURCC('W', 'A', 'V', 'E');
	::mmioDescend(file, &parent, NULL, MMIO_FINDRIFF);

	MMCKINFO child;
	::memset(&child, 0, sizeof(child));
	child.ckid = mmioFOURCC('f', 'm', 't', ' ');
	::mmioDescend(file, &child, &parent, MMIO_FINDCHUNK);

	::memset(&_waveFormat, 0, sizeof(_waveFormat));

	// fmt 청크 크기만큼만 읽되, 구조체 크기를 넘지 않게 클램프
	DWORD fmtSize = child.cksize;
	if (fmtSize > sizeof(_waveFormat))
		fmtSize = sizeof(_waveFormat);

	::mmioRead(file, (char*)&_waveFormat, fmtSize);

	::mmioAscend(file, &child, 0);
	child.ckid = mmioFOURCC('d', 'a', 't', 'a');
	::mmioDescend(file, &child, &parent, MMIO_FINDCHUNK);

	::memset(&_bufferDesc, 0, sizeof(DSBUFFERDESC));
	_bufferDesc.dwBufferBytes = child.cksize;
	_bufferDesc.dwSize = sizeof(DSBUFFERDESC);
	_bufferDesc.dwFlags = DSBCAPS_STATIC | DSBCAPS_CTRLVOLUME | DSBCAPS_CTRLFREQUENCY;
	_bufferDesc.lpwfxFormat = &_waveFormat;

	if (FAILED(GET_SINGLE(SoundManager)->GetSoundDevice()->CreateSoundBuffer(&_bufferDesc, &_soundBuffer, NULL)))
	{
		::MessageBox(NULL, L"사운드 버퍼 생성 실패", L"", MB_OK);
		return false;
	}
	
	void* write1 = NULL;
	void* write2 = NULL;
	DWORD len1;
	DWORD len2;

	_soundBuffer->Lock(0, child.cksize, &write1, &len1, &write2, &len2, 0);

	if (write1)
		::mmioRead(file, (char*)write1, len1);

	if (write2)
		::mmioRead(file, (char*)write2, len2);

	_soundBuffer->Unlock(write1, len1, write2, len2);

	::mmioClose(file, 0);
	return true;
}


void Sound::Play(bool loop)
{
	if (!GET_SINGLE(SoundManager)->IsSoundEnabled())
		return;

	if (_soundBuffer == nullptr)
		return;

	if (loop)
	{
		// 반복 재생은 원본 버퍼 사용
		_soundBuffer->SetCurrentPosition(0);
		_soundBuffer->Play(0, 0, DSBPLAY_LOOPING);
		return;
	}

	LPDIRECTSOUNDBUFFER dup = GET_SINGLE(SoundManager)->DuplicateBuffer(_soundBuffer);
	if (dup)
	{
		dup->SetCurrentPosition(0);
		dup->SetVolume(_volume);
		dup->Play(0, 0, 0);

		// 재생 끝나면 알아서 해제되도록 Release
		dup->Release();
	}
}

void Sound::Stop(bool reset)
{
	_soundBuffer->Stop();

	if (reset)
		_soundBuffer->SetCurrentPosition(0);
}

void Sound::SetVolume(int volume)
{
	_volume = volume; // 내부에 저장

	if (_soundBuffer)
		_soundBuffer->SetVolume(volume);  // DirectSound dB 값
}

void Sound::SetPlaybackSpeed(float speed)
{
	if (_soundBuffer == nullptr)
		return;

	if (speed <= 0.f)
		speed = 0.01f; // 최소 안전값

	// WAV 원본 주파수 가져오기
	DWORD originalFreq = _bufferDesc.lpwfxFormat->nSamplesPerSec;

	// speed 배속으로 주파수 변경
	DWORD newFreq = DWORD(originalFreq * speed);

	// DirectSound 허용 범위 내로 클램프
	newFreq = max(DSBFREQUENCY_MIN, min(newFreq, DSBFREQUENCY_MAX));

	_soundBuffer->SetFrequency(newFreq);
}


// 값(dB)	   체감
// 0	    원본 그대로
// -1000 	 약 80 %
// -2000	 약 60 %
// -3000	 약 40 %
// -4000	 약 25 %
// -5000	 약 15 %
// -10000	 완전 무음
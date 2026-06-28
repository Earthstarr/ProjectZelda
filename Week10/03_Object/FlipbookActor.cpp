#include "pch.h"
#include "FlipbookActor.h"
#include "Flipbook.h"
#include "Texture.h"
#include "Sprite.h"
#include "TimeManager.h"
#include "SceneManager.h"

FlipbookActor::FlipbookActor()
{

}

FlipbookActor::~FlipbookActor()
{

}

void FlipbookActor::BeginPlay()
{
	Super::BeginPlay();
}

void FlipbookActor::Tick()
{
	Super::Tick();

	if (_flipbook == nullptr)
		return;

	const FlipbookInfo& info = _flipbook->GetInfo();
	if (info.loop == false && _idx == info.end)
		return;

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_sumTime += deltaTime;

	int32 frameCount = (info.end - info.start + 1);
	float delta = info.duration / frameCount;

	if (_sumTime >= delta)
	{
		_sumTime = 0.f;
		_idx = (_idx + 1) % frameCount;
	}
}

void FlipbookActor::Render(HDC hdc)
{
	OutputDebugStringA("FlipbookActor Render\n");

	Super::Render(hdc);

	if (_flipbook == nullptr)
		return;

	const FlipbookInfo& info = _flipbook->GetInfo();
	Vec2 cameraPos = GET_SINGLE(SceneManager)->GetCameraPos();

	// 스케일 적용
	int scaledW = (int)(info.size.x * _scaleX);
	int scaledH = (int)(info.size.y * _scaleY);

	int drawX = (int)(_pos.x - scaledW / 2 - (cameraPos.x - GWinSizeX / 2));
	int drawY = (int)(_pos.y - scaledH / 2 - (cameraPos.y - GWinSizeY / 2));

	// 원본 이미지 좌표
	int srcX = (info.start + _idx) * info.size.x;
	int srcY = info.line * info.size.y;

	/*if (!_fixed)
	{
		::TransparentBlt(hdc,
			(int32)_pos.x - info.size.x / 2 - ((int32)cameraPos.x - GWinSizeX / 2),
			(int32)_pos.y - info.size.y / 2 - ((int32)cameraPos.y - GWinSizeY / 2),
			info.size.x,
			info.size.y,
			info.texture->GetDC(),
			(info.start + _idx) * info.size.x,
			info.line * info.size.y,
			info.size.x,
			info.size.y,
			info.texture->GetTransparent());
	}	*/

	TransparentBlt(
		hdc,
		drawX, drawY,
		scaledW, scaledH,
		info.texture->GetDC(),
		srcX, srcY,
		info.size.x, info.size.y,
		info.texture->GetTransparent()
	);
}

void FlipbookActor::SetFlipbook(Flipbook* flipbook)
{
	if (flipbook && _flipbook == flipbook)
		return;

	_flipbook = flipbook;
	Reset();
}

void FlipbookActor::Reset()
{
	_sumTime = 0.f;
	_idx = 0;
}

bool FlipbookActor::IsAnimationEnded()
{
	if (_flipbook == nullptr)
		return true;

	const FlipbookInfo& info = _flipbook->GetInfo();
	if (info.loop == false && _idx == info.end)
		return true;

	return false;
}

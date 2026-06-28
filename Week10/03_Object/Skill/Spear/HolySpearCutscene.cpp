#include "pch.h"
#include "HolySpearCutscene.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "TimeManager.h"
#include "DevScene.h"

HolySpearCutscene::HolySpearCutscene()
{
	SetLayer(LAYER_UI);
}

void HolySpearCutscene::BeginPlay()
{
	Super::BeginPlay();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"HolySpear");

	// 화면 중앙 고정
	SetPos(Vec2(GWinSizeX / 2, GWinSizeY / 2));
}

void HolySpearCutscene::Tick()
{
	Super::Tick();

	// 서서히 등장하는 느낌
	_alpha -= 200.f * GET_SINGLE(TimeManager)->GetDeltaTime();
	if (_alpha < 0) _alpha = 0;
}

void HolySpearCutscene::Render(HDC hdc)
{
	if (_sprite == nullptr)
		return;

	// 화면 크게 보이도록
	_sprite->Render(hdc, GetPos(), Vec2(3.f, 3.f));  
}

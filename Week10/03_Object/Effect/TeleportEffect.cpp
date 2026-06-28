#include "pch.h"
#include "TeleportEffect.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Scene.h"

TeleportEffect::TeleportEffect()
{
	SetLayer(LAYER_EFFECT);
	SetScale(2.5f, 2.5f);
	UpdateAnimation();
}

TeleportEffect::~TeleportEffect()
{

}

void TeleportEffect::BeginPlay()
{
	Super::BeginPlay();
}

void TeleportEffect::Tick()
{
	Super::Tick();

	if (IsAnimationEnded())
	{
		Scene* scene = GET_SINGLE(SceneManager)->GetCurrentScene();
		scene->RemoveActor(this);
	}
}

void TeleportEffect::Render(HDC hdc)
{
	Super::Render(hdc);

}

void TeleportEffect::UpdateAnimation()
{
	SetFlipbook(GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_TeleportEffect"));
}

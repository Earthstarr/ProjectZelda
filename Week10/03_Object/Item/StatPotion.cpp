#include "pch.h"
#include "StatPotion.h"
#include "ResourceManager.h"
#include "DevScene.h"
#include "SceneManager.h"

StatPotion::StatPotion()
{
	SetLayer(LAYER_TYPE::LAYER_ITEM);
	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_HealPotion");
}

StatPotion::~StatPotion()
{

}

void StatPotion::BeginPlay()
{
	Super::BeginPlay();

	// 포션 종류 랜덤 선택
	int randomNumber = rand() % 5;
	_type = static_cast<PotionType>(randomNumber);

	// 스테이지 기반 증가치 설정
	DevScene* scene = (DevScene*)GET_SINGLE(SceneManager)->GetCurrentScene();
	SetupPotion(scene->GetStageLevel());

	UpdateAnimation();
}

void StatPotion::Tick()
{
	Super::Tick();
}

void StatPotion::Render(HDC hdc)
{
	Super::Render(hdc);
}

void StatPotion::UpdateAnimation()
{
	SetFlipbook(_flipbook);
}

void StatPotion::SetupPotion(int stage)
{
    // 스테이지별로 증가
    switch (_type)
    {
    case PotionType::MaxHp:        
        _value = 10 + stage * 5;
        break;

    case PotionType::MaxMp:
        _value = 5 + stage * 3;
        break;

    case PotionType::Attack:
        _value = 1 + stage / 2;
        break;

    case PotionType::Defence:
        _value = 1 + stage / 3;
        break;
    case PotionType::Critical:
        _value = 2 + stage / 3;
        break;
    }
}
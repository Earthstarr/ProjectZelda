#include "pch.h"
#include "Monster.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "Flipbook.h"
#include "CameraComponent.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "Player.h"
#include "HitEffect.h"

Monster::Monster()
{
	
}

Monster::~Monster()
{

}

void Monster::BeginPlay()
{
	Super::BeginPlay();

	SetState(ObjectState::Move);
	SetState(ObjectState::Idle);
}

void Monster::Tick()
{
	Super::Tick();

}

void Monster::Render(HDC hdc)
{
	Super::Render(hdc);

}

void Monster::TickIdle()
{
}

void Monster::TickMove()
{
}

void Monster::TickSkill()
{
}

void Monster::UpdateAnimation()
{
}

void Monster::ApplyStageMultiplier(int stage)
{
    int reinforceCount = max(0, stage - _appearStage);

    float mul_1 = 1.f + reinforceCount * 0.5f; // 공격, 체력 증가율 : 50%
    float mul_2 = 1.f + reinforceCount * 0.2f; // 속도 증가율 : 20%

    _stat.maxHp = _stat.maxHp * mul_1;
    _stat.hp = _stat.maxHp;
    _stat.attack = _stat.attack * mul_1;
    _stat.defence = _stat.defence * mul_1;
    _stat.speed = _stat.speed * mul_2;

    // 한계치 적용
    _stat.maxHp = min(_stat.maxHp, _maxHpLimit);
    _stat.hp = _stat.maxHp;
    _stat.attack = min(_stat.attack, _attackLimit);
    _stat.defence = min(_stat.defence, _defLimit);
    _stat.speed = min(_stat.speed, _speedLimit);
}

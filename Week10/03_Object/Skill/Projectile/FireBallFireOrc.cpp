#include "pch.h"
#include "FireBallFireOrc.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Flipbook.h"
#include "DevScene.h"
#include "Creature.h"
#include "Player.h"
#include "HitEffect.h"


FireBallFireOrc::FireBallFireOrc()
{
    // 기존 FireBall Flipbook 재사용
    _flipbookMove[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallBlueUp");
    _flipbookMove[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallBlueDown");
    _flipbookMove[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallBlueLeft");
    _flipbookMove[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallBlueRight");
}

void FireBallFireOrc::BeginPlay()
{
    Super::BeginPlay();

    // 크기 조절
    SetScaleSize(3.f, 3.f);

    UpdateAnimation();
}

void FireBallFireOrc::Tick()
{
    Super::Tick();

    float dt = GET_SINGLE(TimeManager)->GetDeltaTime();
    float speed = 800.f;   // 속도

    Vec2 dir;
    switch (_dir)
    {
    case DIR_UP:    dir = { 0, -1 }; break;
    case DIR_DOWN:  dir = { 0,  1 }; break;
    case DIR_LEFT:  dir = { -1, 0 }; break;
    case DIR_RIGHT: dir = { 1,  0 }; break;
    }

    Vec2 delta = dir * speed * dt;
    _pos += delta;

    // 이동 거리
    _travelDistance += delta.Length();

    if (_travelDistance >= _maxTravelDistance)
    {
        auto* scene = (DevScene*)GET_SINGLE(SceneManager)->GetCurrentScene();
        scene->RemoveActor(this);
        return;
    }

    // 적 1칸만 타격
    HitTarget();
}

void FireBallFireOrc::Render(HDC hdc)
{
    OutputDebugStringA("FireOrc Render\n");
    Super::Render(hdc);
}

void FireBallFireOrc::UpdateAnimation()
{
    SetFlipbook(_flipbookMove[_dir]);
}

void FireBallFireOrc::HitTarget()
{
    auto* scene = (DevScene*)GET_SINGLE(SceneManager)->GetCurrentScene();
    if (!scene) return;

    // 현재 위치 기준 1칸만 판정
    Vec2Int cell = scene->WorldToCell(_pos);

    Creature* creature = scene->GetCreatureAt(cell);
    if (!creature)
        return;

    // 플레이어가 아니면 무시(플레이어만 타격)
    Player* player = dynamic_cast<Player*>(creature);
    if (player == nullptr)
        return;

    // 데미지 적용
    float attack = _owner->GetStat().attack;
    float damage = attack * 0.8f;   // 데미지 계수

    bool critical = false;
    damage = _owner->CalculatedDamage(damage, critical);
    creature->OnDamaged(_owner, damage, critical);

    scene->SpawnObject<HitEffect>(cell);

    // 한 번 맞추면 소멸
    scene->RemoveActor(this);
}

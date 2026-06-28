#include "pch.h"
#include "FireBallRedSnake.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Flipbook.h"
#include "DevScene.h"
#include "Creature.h"
#include "Player.h"
#include "HitEffect.h"


FireBallRedSnake::FireBallRedSnake()
{
    // 기존 FireBall Flipbook 재사용
    _flipbookMove[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallUp");
    _flipbookMove[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallDown");
    _flipbookMove[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallLeft");
    _flipbookMove[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallRight");
}

void FireBallRedSnake::BeginPlay()
{
    Super::BeginPlay();

    // RedSnake 전용 작은 크기
    SetScale(0.3f, 0.3f);

    UpdateAnimation();
}

void FireBallRedSnake::Tick()
{
    Super::Tick();

    float dt = GET_SINGLE(TimeManager)->GetDeltaTime();
    float speed = 400.f;   // RedSnake 전용 속도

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

void FireBallRedSnake::Render(HDC hdc)
{
    Super::Render(hdc);
}

void FireBallRedSnake::UpdateAnimation()
{
    SetFlipbook(_flipbookMove[_dir]);
}

void FireBallRedSnake::HitTarget()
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
    float damage = attack * 0.6f;   // FireBallSmall 데미지 계수

    bool critical = false;
    damage = _owner->CalculatedDamage(damage, critical);
    creature->OnDamaged(_owner, damage, critical);

    scene->SpawnObject<HitEffect>(cell);

    // 한 번 맞추면 소멸
    scene->RemoveActor(this);
}

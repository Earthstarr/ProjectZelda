#include "pch.h"
#include "FireBall.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "Flipbook.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "Creature.h"
#include "HitEffect.h"

FireBall::FireBall()
{
	_flipbookMove[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallUp");
	_flipbookMove[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallDown");
	_flipbookMove[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallLeft");
	_flipbookMove[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireBallRight");

}

FireBall::~FireBall()
{

}

void FireBall::BeginPlay()
{
	Super::BeginPlay();
	SetScale(1.5f, 1.5f);
	UpdateAnimation();
}

void FireBall::Tick()
{
	Super::Tick();

	float dt = GET_SINGLE(TimeManager)->GetDeltaTime();

	// 이동 속도
	float speed = 900.f;

	Vec2 dir;

	switch (_dir)
	{
	case DIR_UP:    dir = { 0, -1 }; break;
	case DIR_DOWN:  dir = { 0,  1 }; break;
	case DIR_LEFT:  dir = { -1, 0 }; break;
	case DIR_RIGHT: dir = { 1,  0 }; break;
	}

	// 픽셀 단위 이동
	Vec2 delta = dir * speed * dt;
	_pos += delta;

	// 누적 이동거리 증가
	_travelDistance += delta.Length();

	// 20칸 이상 이동하면 소멸
	if (_travelDistance >= _maxTravelDistance)
	{
		DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
		scene->RemoveActor(this);
		return;
	}

	// 몬스터 충돌 검사 (지형 무시)
	HitMonsters();
}

void FireBall::Render(HDC hdc)
{
	Super::Render(hdc);
}

void FireBall::TickIdle()
{
	
}

void FireBall::TickMove()
{
	
}

void FireBall::UpdateAnimation()
{
	SetFlipbook(_flipbookMove[_dir]);
}

void FireBall::HitMonsters()
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (!scene) return;

	Vec2Int cell = scene->WorldToCell(_pos);

	static Vec2Int area[9] =
	{
		{-1,-1}, {0,-1}, {1,-1},
		{-1, 0}, {0, 0}, {1, 0},
		{-1, 1}, {0, 1}, {1, 1}
	};

	for (Vec2Int offset : area)
	{
		Vec2Int check = cell + offset;

		Creature* creature = scene->GetCreatureAt(check);

		if (creature && creature != _owner)   // 주인 제외
		{
			// 중복 타격 방지
			if (_hitSet.contains(creature))
				continue;

			_hitSet.insert(creature);

			// 플레이어 공격력 비례
			float baseAtk = _owner->GetStat().attack;
			float damage = baseAtk * 0.5f;

			// 데미지 적용
			bool critical = false;
			damage = _owner->CalculatedDamage(damage, critical);
			creature->OnDamaged(_owner, damage, critical);
			scene->SpawnObject<HitEffect>(check);
		}
	}
}

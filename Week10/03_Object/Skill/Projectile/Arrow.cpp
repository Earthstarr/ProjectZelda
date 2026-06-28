#include "pch.h"
#include "Arrow.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "Flipbook.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "Creature.h"
#include "HitEffect.h"

Arrow::Arrow()
{
	_flipbookMove[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_ArrowUp");
	_flipbookMove[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_ArrowDown");
	_flipbookMove[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_ArrowLeft");
	_flipbookMove[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_ArrowRight");

}

Arrow::~Arrow()
{

}

void Arrow::BeginPlay()
{
	Super::BeginPlay();
	UpdateAnimation();
}

void Arrow::Tick()
{
	Super::Tick();

}

void Arrow::Render(HDC hdc)
{
	Super::Render(hdc);
}

void Arrow::TickIdle()
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene == nullptr)
		return;

	Vec2Int deltaXY[4] = { {0, -1}, {0, 1}, {-1, 0}, {1, 0} };

	// 현재 위치 기준 앞으로 두 칸 체크
	Vec2Int cell1 = _cellPos + deltaXY[_dir];      // 바로 앞 1칸
	Vec2Int cell2 = cell1 + deltaXY[_dir];         // 그 다음 2칸

	// 두 칸 모두 검사
	auto checkHit = [&](Vec2Int cell)
		{
			Creature* creature = scene->GetCreatureAt(cell);
			if (!creature) return false;

			// 플레이어가 아니면 (=몬스터)
			if (creature != _owner)
			{
				scene->SpawnObject<HitEffect>(cell);
				bool critical = false;
				float damage = _owner->CalculatedDamage(_owner->GetStat().attack / 2, critical);
				creature->OnDamaged(_owner, damage, critical);
			}
			return true; // 맞았음
		};

	// 1칸 체크 → 맞으면 제거
	if (checkHit(cell1))
	{
		scene->RemoveActor(this);
		return;
	}

	// 2칸 체크 → 맞으면 제거
	if (checkHit(cell2))
	{
		scene->RemoveActor(this);
		return;
	}

	// 충돌 없으면 일반 이동 로직
	if (CanGo(cell1))
	{
		SetCellPos(cell1);
		SetState(ObjectState::Move);
	}
	else
	{
		scene->RemoveActor(this);
	}
	
}

void Arrow::TickMove()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Vec2 dir = (_destPos - _pos);
	if (dir.Length() < 5.f)
	{
		SetState(ObjectState::Idle);
		_pos = _destPos;
	}
	else
	{
		switch (_dir)
		{
		case DIR_UP:
			_pos.y -= 600 * deltaTime;
			break;
		case DIR_DOWN:
			_pos.y += 600 * deltaTime;
			break;
		case DIR_LEFT:
			_pos.x -= 600 * deltaTime;
			break;
		case DIR_RIGHT:
			_pos.x += 600 * deltaTime;
			break;
		}
	}
}

void Arrow::UpdateAnimation()
{
	SetFlipbook(_flipbookMove[_dir]);
}

#include "pch.h"
#include "Snake.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "Flipbook.h"
#include "CameraComponent.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "Player.h"
#include "HitEffect.h"

Snake::Snake()
{
	_monsterType = MonsterType::Snake;

	_flipbookMove[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_SnakeUp");
	_flipbookMove[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_SnakeDown");
	_flipbookMove[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_SnakeLeft");
	_flipbookMove[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_SnakeRight");

	_nextPathFindTime = (rand() % 100) / 100.f;		// 길찾기 시간 랜덤

	// 스탯 초기화
	_stat.level = 1;
	_stat.exp = 15;
	_stat.hp = 10;
	_stat.maxHp = 10;
	_stat.mp = 0;
	_stat.maxMp = 0;
	_stat.attack = 20;
	_stat.critical = 0.1;
	_stat.criticalMultiplier = 1.5;
	_stat.defence = 0;
	_stat.speed = 140.f;

	// 스탯 한계설정
	_maxHpLimit = 80.f;
	_attackLimit = 40.f;
	_defLimit = 5.f;
	_speedLimit = 220.f;

	// 등장 스테이지 설정 (진화때문에 꼭 설정 필요)
	_appearStage = 1;

	// 어그로 범위 설정
	_aggroRange = 20;

	// 스탯 포션 등장 확률
	_statPotionProb = 0.01f;

	// 최적화
	_nextPlayerFindTime = 0.1f + (rand() % 20) / 100.f;
}

Snake::~Snake()
{

}

void Snake::BeginPlay()
{
	Super::BeginPlay();

	SetState(ObjectState::Move);
	SetState(ObjectState::Idle);

	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene)
		ApplyStageMultiplier(scene->GetStageLevel());
}

void Snake::Tick()
{
	Super::Tick();

}

void Snake::Render(HDC hdc)
{
	Super::Render(hdc);

}

void Snake::TickIdle()
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene == nullptr)
		return;

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_nextPlayerFindTime -= deltaTime;
		
	if (_nextPlayerFindTime <= 0.f)
	{
		// 일정 주기마다 플레이어 재탐색
		_nextPlayerFindTime = 0.3f + (rand() % 20) / 100.f;

		Player* newTarget = scene->FindClosestPlayer(GetCellPos());
		if (newTarget == nullptr)
		{
			_target = nullptr;
			return;
		}

		_target = newTarget;
	}

	if (_target == nullptr)
		return;


	Vec2Int dir = _target->GetCellPos() - GetCellPos();
	int32 dist = abs(dir.x) + abs(dir.y);

	if (dist > _aggroRange)
	{
		_target = nullptr; // 멀어지면 추적 해제
		return;
	}

	if (dist == 1)
	{
		// 바로 공격
		SetDir(GetLookAtDir(_target->GetCellPos()));
		SetState(ObjectState::Skill);
		_attackDelay = 1.f;
		return;
	}

	// 둘러싸기용 목표 지점 찾기
	static Vec2Int around[4] = {
		{0,-1}, {0,1}, {-1,0}, {1,0}
	};

	vector<Vec2Int> candidates;

	for (int i = 0; i < 4; i++)
	{
		Vec2Int point = _target->GetCellPos() + around[i];

		// 벽이 아니고, 몬스터가 없고, 이동 가능하면 후보 등록
		if (scene->CanGo(point) && scene->GetCreatureAt(point) == nullptr)
		{
			candidates.push_back(point);
		}
	}
		
	Vec2Int goal;

	// 후보 칸이 없으면(플레이어 주변이 다 막힘)
	if (candidates.empty())
	{
		// 간단한 fallback: 플레이어 방향으로 한 칸 이동 시도
		Vec2Int myPos = GetCellPos();
		Vec2Int targetPos = _target->GetCellPos();
		Vec2Int dir = targetPos - myPos;

		// 가장 큰 절댓값의 방향으로 이동시도
		if (abs(dir.x) > abs(dir.y))
			dir = { (dir.x > 0 ? 1 : -1), 0 };
		else
			dir = { 0, (dir.y > 0 ? 1 : -1) };

		Vec2Int forward = myPos + dir;

		// 그 칸이 이동 가능하면 그대로 목표로 설정
		if (scene->CanGo(forward) && scene->GetCreatureAt(forward) == nullptr)
		{
			goal = forward;
		}
		else
		{
			// 정면이 막혀있으면 좌우 대체 방향 탐색
			vector<Vec2Int> altDirs;
						
			if (dir.x != 0)  // 동서
			{
				altDirs.push_back({ 0, -1 });
				altDirs.push_back({ 0,  1 });
			}
			else             // 남북
			{
				altDirs.push_back({ -1, 0 });
				altDirs.push_back({ 1, 0 });
			}

			bool moved = false;
			for (auto& d : altDirs)
			{
				Vec2Int tryPos = myPos + d;
				if (scene->CanGo(tryPos) && scene->GetCreatureAt(tryPos) == nullptr)
				{
					goal = tryPos;
					moved = true;
					break;
				}
			}

			if (!moved)
			{
				// 정말 모든 방향이 막혔으면 그냥 대기
				_nextPathFindTime = 0.5f + (rand() % 100) / 100.f;
				return;
			}
		}
	}
	else
	{
		// 기존 랜덤 목표
		int idx = rand() % candidates.size();
		goal = candidates[idx];
	}

	// 길찾기 쿨타임	
	_nextPathFindTime -= deltaTime;

	if (_nextPathFindTime > 0.f)
	{		
		return;
	}

	vector<Vec2Int> path;

	if (!scene->FindPath(this, GetCellPos(), goal, OUT path, _aggroRange))
	{
		_nextPathFindTime = 0.3f + (rand() % 30) / 100.f;
		return;
	}

	// 경로가 있으나 이동할칸 없으면
	if (path.size() <= 1)
	{
		_nextPathFindTime = 0.2f + (rand() % 20) / 100.f;
		return;
	}

	// 성공 시 길찾기 간격 설정
	_nextPathFindTime = 0.15f + (rand() % 15) / 100.f;

	if (path.size() > 1)
	{
		Vec2Int nextPos = path[1];

		if (CanGo(nextPos))
		{
			SetCellPos(nextPos);
			_destPos = scene->ConvertPos(_cellPos);
			SetState(ObjectState::Move);
		}
	}
}

void Snake::TickMove()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Vec2 dir = (_destPos - _pos);
	if (dir.Length() < 0.5f)
	{
		SetState(ObjectState::Idle);
		_pos = _destPos;
	}
	else
	{
		float dx = dir.x;
		float dy = dir.y;

		if (fabs(dx) < 0.3f) dx = 0;   // 너무 작은 변화는 무시
		if (fabs(dy) < 0.3f) dy = 0;

		if (fabs(dx) > fabs(dy))
			SetDir(dx < 0 ? DIR_LEFT : DIR_RIGHT);
		else
			SetDir(dy < 0 ? DIR_UP : DIR_DOWN);

		switch (_dir)
		{
		case DIR_UP:
			_pos.y -= _stat.speed * deltaTime;
			break;
		case DIR_DOWN:
			_pos.y += _stat.speed * deltaTime;
			break;
		case DIR_LEFT:
			_pos.x -= _stat.speed * deltaTime;
			break;
		case DIR_RIGHT:
			_pos.x += _stat.speed * deltaTime;
			break;
		}
	}
}

void Snake::TickSkill()
{
	if (_attackDelay > 0)
	{
		float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
		_attackDelay = max(0, _attackDelay - deltaTime);
		return;
	}

	{
		DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
		if (scene == nullptr)
			return;

		Creature* creature = scene->GetCreatureAt(GetFrontCellPos());

		if (creature)
		{
			// 플레이어만 타격
			Player* player = dynamic_cast<Player*>(creature);
			if (player)
			{
				scene->SpawnObject<HitEffect>(GetFrontCellPos());
				bool isCritical = false;
				float damage = CalculatedDamage(_stat.attack, isCritical);
				creature->OnDamaged(this, _stat.attack, isCritical);
			}
		}

		SetState(ObjectState::Idle);
	}
}

void Snake::UpdateAnimation()
{
	SetFlipbook(_flipbookMove[_dir]);
}

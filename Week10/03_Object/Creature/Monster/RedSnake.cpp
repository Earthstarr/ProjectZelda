#include "pch.h"
#include "RedSnake.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "Flipbook.h"
#include "CameraComponent.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "Player.h"
#include "HitEffect.h"
#include "FireBallRedSnake.h"
#include "SoundManager.h"

RedSnake::RedSnake()
{
	_monsterType = MonsterType::RedSnake;

	_flipbookMove[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_RedSnakeUp");
	_flipbookMove[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_RedSnakeDown");
	_flipbookMove[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_RedSnakeLeft");
	_flipbookMove[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_RedSnakeRight");

	_nextPathFindTime = (rand() % 100) / 100.f;		// 길찾기 시간 랜덤

	// 스탯 초기화
	_stat.level = 3;
	_stat.exp = 20;
	_stat.hp = 18;
	_stat.maxHp = 18;
	_stat.mp = 0;
	_stat.maxMp = 0;
	_stat.attack = 30;
	_stat.critical = 0.15;
	_stat.criticalMultiplier = 1.5;
	_stat.defence = 1;
	_stat.speed = 120.f;

	// 스탯 한계설정
	_maxHpLimit = 200.f;
	_attackLimit = 60.f;
	_defLimit = 10.f;
	_speedLimit = 200.f;

	// 등장 스테이지 설정 (진화때문에 꼭 설정 필요)
	_appearStage = 3;

	// 어그로 범위 설정
	_aggroRange = 20;

	// 스탯 포션 등장 확률
	_statPotionProb = 0.01f;

	// 최적화
	_nextPlayerFindTime = 0.1f + (rand() % 20) / 100.f;
}

RedSnake::~RedSnake()
{

}

void RedSnake::BeginPlay()
{
	Super::BeginPlay();

	SetState(ObjectState::Move);
	SetState(ObjectState::Idle);

	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene)
		ApplyStageMultiplier(scene->GetStageLevel());
}

void RedSnake::Tick()
{
	Super::Tick();

	if (_state == ObjectState::Aim)
	{
		TickAim();
		return;
	}
}

void RedSnake::Render(HDC hdc)
{
	Super::Render(hdc);

}

void RedSnake::TickAim()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	_aimTime += deltaTime;

	// 조준 시간 이후 공격
	if (_aimTime >= _aimDuration)
	{
		SetState(ObjectState::Skill);
	}
}

void RedSnake::TickIdle()
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (!scene) return;

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	if (_projectileCooldown > 0)
		_projectileCooldown -= deltaTime;

	_nextPathFindTime -= deltaTime;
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
	{
		SetState(ObjectState::Idle);
		return;
	}

	Vec2Int myPos = GetCellPos();
	Vec2Int targetCellPos = _target->GetCellPos();
	int dx = abs(targetCellPos.x - myPos.x);
	int dy = abs(targetCellPos.y - myPos.y);
	int dist = dx + dy;
	
	// 투사체 공격 조건
	bool sameX = (targetCellPos.x == myPos.x);
	bool sameY = (targetCellPos.y == myPos.y);
	bool inRange = (dist <= _maxShootRange);

	if ((sameX || sameY) && inRange && _projectileCooldown <= 0)
	{
		SetDir(GetLookAtDir(targetCellPos));
		SetState(ObjectState::Aim);   // 조준 상태로 전환
		_aimTime = 0.f;
		_nextPathFindTime = 0.1f;
		return;
	}

	// 길찾기 쿨타임이면 return
	if (_nextPathFindTime > 0.f)
	{
		return;
	}
		
	// 길찾기	
	if (dist > _aggroRange)
		return;

	if (dist == 1)
	{
		// 가까우면 밀착 공격 대신 Idle 유지
		SetState(ObjectState::Idle);
		return;
	}

	// 플레이어 주변 4칸 중 이동 가능한 칸 찾기
	static Vec2Int around[4] = {
		{0,-1}, {0,1}, {-1,0}, {1,0}
	};

	vector<Vec2Int> candidates;

	for (int i = 0; i < 4; i++)
	{
		Vec2Int point = targetCellPos + around[i];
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

		// 가장 큰 절댓값의 방향으로 정규화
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

			// 동서 또는 남북 방향이면 좌/우 또는 상/하 후보
			if (dir.x != 0)  // 동서 이동 → 북/남 테스트
			{
				altDirs.push_back({ 0, -1 });
				altDirs.push_back({ 0,  1 });
			}
			else            // 남북 이동 → 서/동 테스트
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

	// FindPath 길찾기
	vector<Vec2Int> path;

	// 길찾기 실패시
	if (!scene->FindPath(this, myPos, goal, path, _aggroRange))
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

	// 성공시 다시 쿨타임 부여
	_nextPathFindTime = 0.15f + (rand() % 15) / 100.f;

	if (path.size() > 1)
	{
		Vec2Int nextPos = path[1];

		if (CanGo(nextPos))
		{
			SetCellPos(nextPos);
			_destPos = scene->ConvertPos(nextPos);
			SetState(ObjectState::Move);
		}
	}
	else
	{
		SetState(ObjectState::Idle);
	}
}

void RedSnake::TickMove()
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

void RedSnake::TickSkill()
{
	// 쿨타임 체크
	if (_projectileCooldown > 0)
	{
		SetState(ObjectState::Idle);
		return;
	}

	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (!scene)
	{
		SetState(ObjectState::Idle);
		return;
	}

	Player* player = scene->FindClosestPlayer(GetCellPos());
	if (!player)
	{
		SetState(ObjectState::Idle);
		return;
	}

	// 투사체 발사
	FireBallRedSnake* fb = new FireBallRedSnake();
	fb->SetOwner(this);
	fb->SetPos(GetPos());
	fb->SetDir(GetLookAtDir(player->GetCellPos()));

	scene->AddActor(fb);

	GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_FireBallWhoosh", -1500);

	// 쿨타임 시작
	_projectileCooldown = _projectileDelay;

	// Idle로 복귀
	SetState(ObjectState::Idle);
}

void RedSnake::UpdateAnimation()
{
	SetFlipbook(_flipbookMove[_dir]);
}

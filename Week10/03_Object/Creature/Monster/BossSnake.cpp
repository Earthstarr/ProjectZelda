#include "pch.h"
#include "BossSnake.h"
#include "DevScene.h"
#include "DangerZoneActor.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "Flipbook.h"
#include "TimeManager.h"
#include "Player.h"
#include "HitEffect.h"
#include "Sound.h"
#include "SoundManager.h"

BossSnake::BossSnake()
{
	_monsterType = MonsterType::Snake;

	// 스탯 초기화
	_stat.level = 20;
	_stat.exp = 2000;
	_stat.hp = 600;
	_stat.maxHp = 600;
	_stat.mp = 0;
	_stat.maxMp = 0;
	_stat.attack = 100;
	_stat.critical = 0.25;
	_stat.criticalMultiplier = 1.5;
	_stat.defence = 5;
	_stat.speed = 120.f;

	// 스탯 한계
	_maxHpLimit = 9999.f;
	_attackLimit = 9999.f;
	_defLimit = 9999.f;
	_speedLimit = 200.f;

	// 어그로 범위 / 스킬 범위
	_aggroRange = 200;

	// 보스 크기
	SetScale(3.f, 3.f);

	// 보스 스킬 데미지 초기화
	_spinDamage = _stat.attack * 0.7f;
	_chargeDamage = _stat.attack * 0.8f;
	_breathDamage = _stat.attack * 1.5f;

	// 스탯 포션 등장 확률
	_statPotionProb = 0.f;
}

void BossSnake::BeginPlay()
{
	Super::BeginPlay();

	_flipbookMove[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_SnakeUp");
	_flipbookMove[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_SnakeDown");
	_flipbookMove[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_SnakeLeft");
	_flipbookMove[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_SnakeRight");

	UpdateAnimation();

	SetState(ObjectState::Idle);

	// 스테이지 배수 적용
	/*DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene)
		ApplyStageMultiplier(scene->GetStageLevel());*/
}

void BossSnake::Tick()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	_skillCooldown -= deltaTime;  // state와 상관없이 감소

	Super::Tick(); // 기존 TickIdle(), TickMove(), TickSkill() 호출
}

void BossSnake::TickIdle()
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene == nullptr)
		return;

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();	

	// 타겟 갱신 (플레이어 찾기 + 어그로 체크)
	if (!UpdateTarget())
		return; // 타겟 없으면 가만히

	Vec2Int bossCenter = GetCellPos() + Vec2Int{ 1, 1 };
	Vec2Int targetCell = _target->GetCellPos();
	int dist = abs(bossCenter.x - targetCell.x) + abs(bossCenter.y - targetCell.y);

	Vec2Int look = targetCell - bossCenter;

	if (abs(look.x) > abs(look.y))
	{
		SetDir(look.x > 0 ? DIR_RIGHT : DIR_LEFT);
	}
	else
	{
		SetDir(look.y > 0 ? DIR_DOWN : DIR_UP);
	}

	// 각 스킬 조건
	bool canCharge = IsPlayerOnSameLine() && dist <= _chargeRange;
	bool canBreath = IsPlayerOnSameLine() && dist <= _breathRange;
	bool canSpin = dist <= _spinRange;

	// 스킬 쿨타임 끝났을 때 우선순위 방식으로 사용
	if (_skillCooldown <= 0.f)
	{
		bool usedSkill = false;

		if (canSpin)
		{
			StartSpin();
			usedSkill = true;
		}
		else if (canCharge)
		{
			StartCharge();
			usedSkill = true;
		}
		else if (canBreath)
		{
			StartBreath();
			usedSkill = true;
		}		

		// 스킬을 사용했을때만 Skill state 진입
		if (usedSkill)
		{
			_skillCooldown =
				_skillCooldownMin + ((float)rand() / RAND_MAX) * (_skillCooldownMax - _skillCooldownMin);

			SetState(ObjectState::Skill);
			return;
		}
	}

	// 둘러싸기 후보 위치 (플레이어 주변 4방향)
	static Vec2Int around[4] = {
		{0,-1}, {0,1}, {-1,0}, {1,0}
	};

	vector<Vec2Int> candidates;

	for (int i = 0; i < 4; i++)
	{
		Vec2Int point = targetCell + around[i];

		// 벽이 아니고, 몬스터가 없고, 이동 가능하면 후보 등록
		if (scene->CanGo(point) && scene->GetCreatureAt(point) == nullptr)
			candidates.push_back(point);
	}

	// 후보 칸이 없으면 기존 방식처럼 가장 가까운 1칸 사용
	Vec2Int goal;

	if (candidates.empty())
	{
		goal = scene->GetClosestSurroundTile(targetCell);
	}
	else
	{
		int idx = rand() % candidates.size();
		goal = candidates[idx];
	}

	// pathfinding
	vector<Vec2Int> path;
	if (scene->FindPath(this, GetCellPos(), goal, OUT path, _aggroRange))
	{
		if (path.size() > 1)
		{
			Vec2Int nextPos = path[1];

			if (CanGo(nextPos))
			{
				// 방향 먼저 결정
				Vec2Int diff = nextPos - GetCellPos();
				if (abs(diff.x) > abs(diff.y))
					SetDir(diff.x > 0 ? DIR_RIGHT : DIR_LEFT);
				else
					SetDir(diff.y > 0 ? DIR_DOWN : DIR_UP);

				SetCellPos(nextPos);
				_destPos = scene->ConvertPos(GetCellPos());
				SetState(ObjectState::Move);
			}
		}
	}
}

// =========================
//       MOVE (부드러운 이동)
// =========================
void BossSnake::TickMove()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Vec2 dir = (_destPos - _pos);
	if (dir.Length() < 1.f)
	{
		SetState(ObjectState::Idle);
		_pos = _destPos;
	}
	else
	{
		bool horizontal = abs(dir.x) > abs(dir.y);
		if (horizontal)
			SetDir(dir.x < 0 ? DIR_LEFT : DIR_RIGHT);
		else
			SetDir(dir.y < 0 ? DIR_UP : DIR_DOWN);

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

	UpdateAnimation();
}

// =========================
//     SKILL (보스 패턴)
// =========================
void BossSnake::TickSkill()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene == nullptr)
		return;

	// --- Charge 패턴 ---
	if (_pattern == BossSnakePattern::Charge)
	{
		_stateTime -= deltaTime;

		// 경고 표시시간동안 대기
		if (_stateTime > 0.f)
			return;

		// 스킬 시작 시 방향 보정
		Vec2Int bossCenter = GetCellPos() + Vec2Int{ 1,1 };
		Vec2Int playerCell = _target->GetCellPos();
		Vec2Int look = playerCell - bossCenter;

		if (abs(look.x) > abs(look.y))
			SetDir(look.x > 0 ? DIR_RIGHT : DIR_LEFT);
		else
			SetDir(look.y > 0 ? DIR_DOWN : DIR_UP);
		
		GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_Charge", -1000);

		ApplyChargeDamage();
		TeleportChargeEnd();

		// 패턴 종료
		_pattern = BossSnakePattern::None;
		SetState(ObjectState::Idle);
		return;
	}

	// --- Spin 패턴 ---
	if (_pattern == BossSnakePattern::Spin)
	{
		_stateTime -= deltaTime;

		// 경고 표시시간동안 대기
		if (_stateTime > 0.f)
			return;

		// 스킬 시작 시 방향 보정
		Vec2Int bossCenter = GetCellPos() + Vec2Int{ 1,1 };
		Vec2Int playerCell = _target->GetCellPos();
		Vec2Int look = playerCell - bossCenter;

		if (abs(look.x) > abs(look.y))
			SetDir(look.x > 0 ? DIR_RIGHT : DIR_LEFT);
		else
			SetDir(look.y > 0 ? DIR_DOWN : DIR_UP);
				
		GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_Spin", -1000);

		Vec2Int center = GetCellPos();

		for (int y = -_spinRange; y <= _spinRange; y++)
			for (int x = -_spinRange; x <= _spinRange; x++)
			{
				Vec2Int hitCell = center + Vec2Int{ x, y };
				Creature* creature = scene->GetCreatureAt(hitCell);
				HitPlayerWithEffect(hitCell, _spinDamage);
			}

		_pattern = BossSnakePattern::None;
		SetState(ObjectState::Idle);
		return;
	}

	// --- Breath 패턴 ---
	if (_pattern == BossSnakePattern::Breath)
	{
		_stateTime -= deltaTime;

		if (_stateTime > 0.f)
			return;

		// 스킬 시작 시 방향 보정
		Vec2Int bossCenter = GetCellPos() + Vec2Int{ 1,1 };
		Vec2Int playerCell = _target->GetCellPos();
		Vec2Int look = playerCell - bossCenter;

		if (abs(look.x) > abs(look.y))
			SetDir(look.x > 0 ? DIR_RIGHT : DIR_LEFT);
		else
			SetDir(look.y > 0 ? DIR_DOWN : DIR_UP);
				
		GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_Spin");

		Vec2Int delta[4] = { {0,-1},{0,1},{-1,0},{1,0} };
		Vec2Int forward = delta[_dir];
		Vec2Int center = GetCellPos();

		for (int i = 1; i <= _breathRange; i++)
		{
			// 폭 조절
			int halfWidth = 1 + i / 4;

			for (int w = -halfWidth; w <= halfWidth; w++)
			{
				Vec2Int offset;

				if (_dir == DIR_UP || _dir == DIR_DOWN)
					offset = { w, forward.y * i };
				else
					offset = { forward.x * i, w };

				Vec2Int hitCell = center + offset;

				Creature* creature = scene->GetCreatureAt(hitCell);
				Player* player = dynamic_cast<Player*>(creature);
				HitPlayerWithEffect(hitCell, _breathDamage);
			}
		}

		_pattern = BossSnakePattern::None;
		SetState(ObjectState::Idle);
		return;
	}
}

void BossSnake::UpdateAnimation()
{
	if (_flipbookMove[_dir])
		SetFlipbook(_flipbookMove[_dir]);
}

// 플레이어가 보스와 같은 x || y 축에 있는지 체크
bool BossSnake::IsPlayerOnSameLine() const
{
	if (_target == nullptr)
		return false;

	Vec2Int p = _target->GetCellPos();
	Vec2Int b = GetCellPos(); // 좌상단

	int bx1 = b.x;
	int bx2 = b.x + 1; // 2x2니까 x 범위 [b.x, b.x+1]
	int by1 = b.y;
	int by2 = b.y + 1; // y 범위 [b.y, b.y+1]

	// x 축 체크
	bool sameColumn = (p.x >= bx1 && p.x <= bx2);

	// y 축 체크
	bool sameRow = (p.y >= by1 && p.y <= by2);

	return sameColumn || sameRow;
}

//
// =========================
//       패턴 시작부
// =========================
void BossSnake::StartCharge()
{
	_pattern = BossSnakePattern::Charge;
	_stateTime = _chargeStartUp; // 경고 표시 시간

	SpawnDangerZoneLine(_dir, _chargeRange);
}

void BossSnake::StartSpin()
{
	_pattern = BossSnakePattern::Spin;
	_stateTime = _spinStartUp; // 경고 표시 시간

	SpawnDangerZoneSqure(_spinRange);
}

void BossSnake::StartBreath()
{
	_pattern = BossSnakePattern::Breath;
	_stateTime = _breathStartUp; // 경고 표시 시간

	SpawnDangerZoneCone(_dir, _breathRange, 1);
}

//
// =========================
//      경고 표시 함수
// =========================
void BossSnake::SpawnDangerZoneLine(Dir dir, int length)
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (!scene) return;

	Vec2Int delta[4] = { {0,-1},{0,1},{-1,0},{1,0} };
	Vec2Int step = delta[dir];

	Vec2Int sweep[3];

	if (dir == DIR_UP || dir == DIR_DOWN)
		sweep[0] = { -1, 0 }, sweep[1] = { 0, 0 }, sweep[2] = { 1, 0 };
	else
		sweep[0] = { 0, -1 }, sweep[1] = { 0, 0 }, sweep[2] = { 0, 1 };

	for (int i = 1; i <= length; i++)
	{
		Vec2Int base = GetCellPos() + step * i;

		for (Vec2Int s : sweep)
		{
			Vec2Int cell = base + s;
			Vec2 world = scene->ConvertPos(cell);

			auto* dz = new DangerZoneActor();
			dz->SetPos(world);
			scene->AddActor(dz);
		}
	}
}

void BossSnake::SpawnDangerZoneSqure(int radius)
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (!scene) return;

	for (int y = -radius; y <= radius; y++)
		for (int x = -radius; x <= radius; x++)
		{
			Vec2Int cell = GetCellPos() + Vec2Int{ x, y };
			Vec2 world = scene->ConvertPos(cell);

			auto* dz = new DangerZoneActor();
			dz->SetPos(world);
			scene->AddActor(dz);
		}
}

void BossSnake::SpawnDangerZoneCone(Dir dir, int length, int width_unused)
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (!scene) return;

	Vec2Int delta[4] = { {0,-1},{0,1},{-1,0},{1,0} };
	Vec2Int forward = delta[dir];

	for (int i = 1; i <= length; i++)
	{
		// 폭 설정
		int halfWidth = 1 + i / 4;

		for (int w = -halfWidth; w <= halfWidth; w++)
		{
			Vec2Int offset;

			if (dir == DIR_UP || dir == DIR_DOWN)
				offset = { w, forward.y * i };
			else
				offset = { forward.x * i, w };

			Vec2Int cell = GetCellPos() + offset;
			Vec2 world = scene->ConvertPos(cell);

			auto* dz = new DangerZoneActor();
			dz->SetPos(world);
			scene->AddActor(dz);
		}
	}
}

//
// =========================
//       타겟/거리 보조
// =========================
bool BossSnake::UpdateTarget()
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene == nullptr)
		return false;

	Player* newTarget = scene->FindClosestPlayer(GetCellPos());
	if (newTarget == nullptr)
	{
		_target = nullptr;
		return false;
	}

	_target = newTarget;

	Vec2Int bossCenter = GetCellPos() + Vec2Int{ 1, 1 }; // 보스는 2x2 → 중심 보정
	Vec2Int diff = _target->GetCellPos() - bossCenter;
	int dist = abs(diff.x) + abs(diff.y);

	if (dist > _aggroRange)
	{
		_target = nullptr;
		return false;
	}

	return true;
}

bool BossSnake::IsPlayerInSkillRange() const
{
	if (_target == nullptr)
		return false;

	Vec2Int diff = _target->GetCellPos() - GetCellPos();
	int dist = abs(diff.x) + abs(diff.y);
	return (dist <= _skillRange);
}


void BossSnake::HitPlayerWithEffect(Vec2Int cell, float damage)
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (!scene) return;

	Creature* creature = scene->GetCreatureAt(cell);
	Player* player = dynamic_cast<Player*>(creature);

	if (player)
	{
		// HitEffect 생성
		scene->SpawnObject<HitEffect>(cell);

		// 데미지 적용
		bool critical = false;
		damage = CalculatedDamage(damage, critical);
		player->OnDamaged(this, damage, critical);
	}
}

void BossSnake::ApplyChargeDamage()
{
	DevScene* scene = (DevScene*)GET_SINGLE(SceneManager)->GetCurrentScene();
	if (!scene) return;

	Vec2Int delta[4] = { {0,-1},{0,1},{-1,0},{1,0} };
	Vec2Int step = delta[_dir];

	// 돌진 길이만큼 미리 스캔
	for (int i = 1; i <= _chargeRange; i++)
	{
		Vec2Int cell = GetCellPos() + step * i;

		// 벽 만나면 중단
		if (!scene->CanGo(cell))
			break;

		// 폭 3칸 스캔
		Vec2Int sweep[3];
		if (_dir == DIR_UP || _dir == DIR_DOWN)
			sweep[0] = { -1,0 }, sweep[1] = { 0,0 }, sweep[2] = { 1,0 };
		else
			sweep[0] = { 0,-1 }, sweep[1] = { 0,0 }, sweep[2] = { 0,1 };

		for (Vec2Int s : sweep)
		{
			Vec2Int hitCell = cell + s;
			HitPlayerWithEffect(hitCell, _chargeDamage);
		}
	}
}

void BossSnake::TeleportChargeEnd()
{
	DevScene* scene = (DevScene*)GET_SINGLE(SceneManager)->GetCurrentScene();
	if (!scene) return;

	Vec2Int delta[4] = { {0,-1},{0,1},{-1,0},{1,0} };
	Vec2Int step = delta[_dir];

	Vec2Int finalPos = GetCellPos();

	for (int i = 1; i <= _chargeRange; i++)
	{
		Vec2Int next = finalPos + step;
		if (!scene->CanGo(next))
			break;
		finalPos = next;
	}

	SetCellPos(finalPos, true);
}

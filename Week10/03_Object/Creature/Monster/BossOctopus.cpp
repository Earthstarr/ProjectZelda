#include "pch.h"
#include "BossOctopus.h"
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

BossOctopus::BossOctopus()
{
	_monsterType = MonsterType::BossOctopus;	

	if (GET_SINGLE(SceneManager)->IsTrueEndingUnlocked)
	{
		// 2회차: 정상 난이도
		_stat.level = 50;
		_stat.exp = 0;
		_stat.hp = 25000;
		_stat.maxHp = 25000;
		_stat.mp = 0;
		_stat.maxMp = 0;
		_stat.attack = 400;
		_stat.critical = 0.25;
		_stat.criticalMultiplier = 1.5;
		_stat.defence = 15;
		_stat.speed = 400.f;
	}
	else
	{
		// 1회차: 사실상 불가능한 난이도
		_stat.level = 99;
		_stat.exp = 50000;
		_stat.hp = 99999;
		_stat.maxHp = 99999;
		_stat.mp = 0;
		_stat.maxMp = 0;
		_stat.attack = 500;
		_stat.critical = 0.25;
		_stat.criticalMultiplier = 1.5;
		_stat.defence = 1000;
		_stat.speed = 444.f;

		_skillCooldown = 0.f;
		_skillCooldownMin = 0.3f;
		_skillCooldownMax = 1.f;

		_spinStartUp = 0.5f;
		_chargeStartUp = 0.5f;
		_breathStartUp = 0.5f;
		_grabStartUp = 0.5f;
		_inkStartUp = 0.5f;
	}

	// 어그로 범위 / 스킬 범위
	_aggroRange = 200;

	// 보스 크기
	SetScale(4.f, 4.f);

	// 보스 스킬 데미지 초기화
	_spinDamage = _stat.attack * 0.8f;
	_chargeDamage = _stat.attack * 1.0f;
	_breathDamage = _stat.attack * 1.5f;
	_grabDamage = _stat.attack * 0.5f;
	_inkDamage = _stat.attack * 0.7f;

	// 스탯 포션 등장 확률
	_statPotionProb = 0.f;
}

void BossOctopus::BeginPlay()
{
	Super::BeginPlay();

	_flipbookMove[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_BossOctopusUp");
	_flipbookMove[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_BossOctopusDown");
	_flipbookMove[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_BossOctopusLeft");
	_flipbookMove[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_BossOctopusRight");

	UpdateAnimation();

	SetState(ObjectState::Idle);
}

void BossOctopus::Tick()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	_skillCooldown -= deltaTime;  // state와 상관없이 감소

	Super::Tick(); // 기존 TickIdle(), TickMove(), TickSkill() 호출
}

void BossOctopus::TickIdle()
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

	int skillRangeLimit = 15;   // 플레이어가 15칸 이내일 때만 스킬 사용
	
	// 아직 멀면 스킬 쓰지 않고 계속 이동
	if (dist > skillRangeLimit)
	{
		// 스킬 사용 스킵
		goto MOVE_TO_PLAYER;
	}

	// 스킬 랜덤 선택
	if (_skillCooldown <= 0.f)
	{
		BossOctopusPattern prob = ChooseRandomPattern();

		switch (prob)
		{
		case BossOctopusPattern::Grab:   StartGrab();   break;
		case BossOctopusPattern::Spin:   StartSpin();   break;
		case BossOctopusPattern::Charge: StartCharge(); break;
		case BossOctopusPattern::Breath: StartBreath(); break;
		case BossOctopusPattern::InkRain: StartInkRain(); break;
		}

		_skillCooldown = _skillCooldownMin + ((float)rand() / RAND_MAX) * (_skillCooldownMax - _skillCooldownMin);

		SetState(ObjectState::Skill);
		return;
	}

	MOVE_TO_PLAYER:;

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
void BossOctopus::TickMove()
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
void BossOctopus::TickSkill()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene == nullptr)
		return;

	// --- 돌진 패턴 ---
	if (_pattern == BossOctopusPattern::Charge)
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
		_pattern = BossOctopusPattern::None;
		SetState(ObjectState::Idle);
		return;
	}

	// --- 회전 패턴 ---
	if (_pattern == BossOctopusPattern::Spin)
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

		_pattern = BossOctopusPattern::None;
		SetState(ObjectState::Idle);
		return;
	}

	// --- 브레스 패턴 ---
	if (_pattern == BossOctopusPattern::Breath)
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
		
		GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_Breath");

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

		_pattern = BossOctopusPattern::None;
		SetState(ObjectState::Idle);
		return;
	}

	// --- 잡기 패턴 ---
	if (_pattern == BossOctopusPattern::Grab)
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

		DevScene* scene = (DevScene*)GET_SINGLE(SceneManager)->GetCurrentScene();
		if (!scene) return;

		Player* player = _target;
		if (!player) return;
				
		GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_Grab", -2000);

		if (IsPlayerInGrabRange(player, (int)_grabRange))
		{
			// 순간이동 위치 계산
			Vec2Int bossPos = GetCellPos();
			Vec2Int offset[4] = {
				{0, -1}, // UP
				{0,  1}, // DOWN
				{-1, 0}, // LEFT
				{1,  0}  // RIGHT
			};

			Vec2Int tpCell = bossPos + offset[_dir];

			// 이동 가능할 때만 텔레포트
			if (scene->CanGo(tpCell))
				player->SetCellPos(tpCell, true);

			// 데미지 부여
			bool critical = false;
			_grabDamage = CalculatedDamage(_grabDamage, critical);
			player->OnDamaged(this, _grabDamage, critical);
		}

		_pattern = BossOctopusPattern::None;
		SetState(ObjectState::Idle);
		return;
	}

	// --- 먹물 장판 패턴---
	if (_pattern == BossOctopusPattern::InkRain)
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
						
		GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_Ink", -2000);

		DevScene* scene = (DevScene*)GET_SINGLE(SceneManager)->GetCurrentScene();
		if (!scene) return;

		// 먹물 장판 폭발 처리
		Vec2Int center = GetCellPos();

		// 위험 표시 그려진 좌표를 가진 _inkcells 가져오기
		for (auto hitCell : _inkcells)
		{
			Player* player = dynamic_cast<Player*>(scene->GetCreatureAt(hitCell));
			if (player)
			{
				scene->SpawnObject<HitEffect>(hitCell);
				bool critical = false;
				_inkDamage = CalculatedDamage(_inkDamage, critical);
				player->OnDamaged(this, _inkDamage, critical);
			}
		}

		_pattern = BossOctopusPattern::None;
		SetState(ObjectState::Idle);
		return;
	}
}

void BossOctopus::UpdateAnimation()
{
	if (_flipbookMove[_dir])
		SetFlipbook(_flipbookMove[_dir]);
}

// 플레이어가 보스와 같은 x || y 축에 있는지 체크
bool BossOctopus::IsPlayerOnSameLine() const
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
void BossOctopus::StartCharge()
{
	// 스킬 시작 시 방향 보정
	Vec2Int bossCenter = GetCellPos() + Vec2Int{ 1,1 };
	Vec2Int playerCell = _target->GetCellPos();
	Vec2Int look = playerCell - bossCenter;

	if (abs(look.x) > abs(look.y))
		SetDir(look.x > 0 ? DIR_RIGHT : DIR_LEFT);
	else
		SetDir(look.y > 0 ? DIR_DOWN : DIR_UP);

	_pattern = BossOctopusPattern::Charge;
	_stateTime = _chargeStartUp; // 경고 표시 시간

	SpawnDangerZoneLine(_dir, _chargeRange);
}

void BossOctopus::StartSpin()
{
	// 스킬 시작 시 방향 보정
	Vec2Int bossCenter = GetCellPos() + Vec2Int{ 1,1 };
	Vec2Int playerCell = _target->GetCellPos();
	Vec2Int look = playerCell - bossCenter;

	if (abs(look.x) > abs(look.y))
		SetDir(look.x > 0 ? DIR_RIGHT : DIR_LEFT);
	else
		SetDir(look.y > 0 ? DIR_DOWN : DIR_UP);

	_pattern = BossOctopusPattern::Spin;
	_stateTime = _spinStartUp; // 경고 표시 시간

	SpawnDangerZoneSqure(_spinRange);
}

void BossOctopus::StartBreath()
{
	// 스킬 시작 시 방향 보정
	Vec2Int bossCenter = GetCellPos() + Vec2Int{ 1,1 };
	Vec2Int playerCell = _target->GetCellPos();
	Vec2Int look = playerCell - bossCenter;

	if (abs(look.x) > abs(look.y))
		SetDir(look.x > 0 ? DIR_RIGHT : DIR_LEFT);
	else
		SetDir(look.y > 0 ? DIR_DOWN : DIR_UP);

	_pattern = BossOctopusPattern::Breath;
	_stateTime = _breathStartUp; // 경고 표시 시간

	SpawnDangerZoneCone(_dir, _breathRange, 1);
}

void BossOctopus::StartGrab()
{
	// 스킬 시작 시 방향 보정
	Vec2Int bossCenter = GetCellPos() + Vec2Int{ 1,1 };
	Vec2Int playerCell = _target->GetCellPos();
	Vec2Int look = playerCell - bossCenter;

	if (abs(look.x) > abs(look.y))
		SetDir(look.x > 0 ? DIR_RIGHT : DIR_LEFT);
	else
		SetDir(look.y > 0 ? DIR_DOWN : DIR_UP);

	_pattern = BossOctopusPattern::Grab;
	_stateTime = _grabStartUp;

	// 십자형 경고 표시
	SpawnDangerZoneCross((int)_grabRange);
}

void BossOctopus::StartInkRain()
{
	_inkcells.clear();

	// 스킬 시작 시 방향 보정
	Vec2Int bossCenter = GetCellPos() + Vec2Int{ 1,1 };
	Vec2Int playerCell = _target->GetCellPos();
	Vec2Int look = playerCell - bossCenter;

	if (abs(look.x) > abs(look.y))
		SetDir(look.x > 0 ? DIR_RIGHT : DIR_LEFT);
	else
		SetDir(look.y > 0 ? DIR_DOWN : DIR_UP);

	_pattern = BossOctopusPattern::InkRain;
	_stateTime = _inkStartUp;

	DevScene* scene = (DevScene*)GET_SINGLE(SceneManager)->GetCurrentScene();
	if (!scene) return;

	Vec2Int center = GetCellPos();

	for (int i = 0; i < _inkCount; i++)
	{
		int rx = (rand() % 21) - 10; // -10 ~ +10 랜덤
		int ry = (rand() % 21) - 10;

		Vec2Int cell = center + Vec2Int{ rx, ry };
		Vec2 world = scene->ConvertPos(cell);
				
		SpawnDangerZoneSqure2(cell, 0);
		_inkcells.insert(cell);		// 이후 좌표지점에 데미지를 주기위해 좌표 저장
	}
}
//
// =========================
//      경고 표시 함수
// =========================
void BossOctopus::SpawnDangerZoneLine(Dir dir, int length)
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

void BossOctopus::SpawnDangerZoneSqure(int radius)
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

void BossOctopus::SpawnDangerZoneSqure2(Vec2Int cell, int radius)
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (!scene) return;

	for (int y = -radius; y <= radius; y++)
		for (int x = -radius; x <= radius; x++)
		{			
			Vec2Int c = cell + Vec2Int{ x, y };
			Vec2 world = scene->ConvertPos(c);

			auto* dz = new DangerZoneActor();
			dz->SetPos(world);
			scene->AddActor(dz);
		}
}

void BossOctopus::SpawnDangerZoneCone(Dir dir, int length, int width_unused)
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

void BossOctopus::SpawnDangerZoneCross(int length)
{
	DevScene* scene = (DevScene*)GET_SINGLE(SceneManager)->GetCurrentScene();
	if (!scene) return;

	Vec2Int center = GetCellPos() + Vec2Int{ 1, 1 };

	// 십자 방향 벡터
	Vec2Int dirs[4] = {
		{0, -1}, // Up
		{0,  1}, // Down
		{-1, 0}, // Left
		{1,  0}  // Right
	};

	for (auto& d : dirs)
	{
		for (int i = 1; i <= length; i++)
		{
			Vec2Int base = center + d * i;

			// 두께 3칸
			if (d.x == 0) // 세로 방향
			{
				for (int dx = -2; dx <= 2; dx++)
				{
					Vec2Int cell = base + Vec2Int{ dx, 0 };
					Vec2 world = scene->ConvertPos(cell);

					auto* dz = new DangerZoneActor();
					dz->SetPos(world);
					scene->AddActor(dz);
				}
			}
			else // 가로 방향
			{
				for (int dy = -2; dy <= 2; dy++)
				{
					Vec2Int cell = base + Vec2Int{ 0, dy };
					Vec2 world = scene->ConvertPos(cell);

					auto* dz = new DangerZoneActor();
					dz->SetPos(world);
					scene->AddActor(dz);
				}
			}
		}
	}
}


//
// =========================
//       타겟/거리 보조
// =========================
bool BossOctopus::UpdateTarget()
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

bool BossOctopus::IsPlayerInSkillRange() const
{
	if (_target == nullptr)
		return false;

	Vec2Int diff = _target->GetCellPos() - GetCellPos();
	int dist = abs(diff.x) + abs(diff.y);
	return (dist <= _skillRange);
}

bool BossOctopus::IsPlayerInGrabRange(Player* player, int range)
{
	if (!player) return false;

	Vec2Int playerCell = player->GetCellPos();
	Vec2Int center = GetCellPos() + Vec2Int{ 1, 1 }; // 보스 중심

	int dx = playerCell.x - center.x;
	int dy = playerCell.y - center.y;

	// 세로 방향(Up/Down): x는 ±1 이내, y는 range까지
	if (abs(dx) <= 2 && abs(dy) <= range)
		return true;

	// 가로 방향(Left/Right): y는 ±1 이내, x는 range까지
	if (abs(dy) <= 2 && abs(dx) <= range)
		return true;

	return false;
}

void BossOctopus::HitPlayerWithEffect(Vec2Int cell, float damage)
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

void BossOctopus::ApplyChargeDamage()
{
	DevScene* scene = (DevScene*)GET_SINGLE(SceneManager)->GetCurrentScene();
	if (!scene) return;

	Vec2Int delta[4] = { {0,-1},{0,1},{-1,0},{1,0} };
	Vec2Int step = delta[_dir];

	// 돌진 길이만큼 미리 스캔
	for (int i = 1; i <= 30; i++)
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

void BossOctopus::TeleportChargeEnd()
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

BossOctopusPattern BossOctopus::ChooseRandomPattern()
{
	float total =
		_probGrab +
		_probSpin +
		_probCharge +
		_probBreath +
		_probInk;

	float r = (float)rand() / RAND_MAX * total;

	if (r < _probGrab)
		return BossOctopusPattern::Grab;
	r -= _probGrab;

	if (r < _probSpin)
		return BossOctopusPattern::Spin;
	r -= _probSpin;

	if (r < _probCharge)
		return BossOctopusPattern::Charge;
	r -= _probCharge;

	if (r < _probBreath)
		return BossOctopusPattern::Breath;
	r -= _probBreath;

	return BossOctopusPattern::InkRain;
}
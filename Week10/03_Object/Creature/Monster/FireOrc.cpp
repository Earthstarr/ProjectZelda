#include "pch.h"
#include "FireOrc.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "Flipbook.h"
#include "CameraComponent.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "Player.h"
#include "HitEffect.h"
#include "FireBallFireOrc.h"
#include "SoundManager.h"

FireOrc::FireOrc()
{
    _monsterType = MonsterType::FireOrc;

    _flipbookMove[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireOrcUp");
    _flipbookMove[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireOrcDown");
    _flipbookMove[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireOrcLeft");
    _flipbookMove[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_FireOrcRight");

    _nextPathFindTime = (rand() % 100) / 100.f;

    // 스탯 초기화
    _stat.level = 10;
    _stat.exp = 100;
    _stat.hp = 70;
    _stat.maxHp = 70;
    _stat.mp = 0;
    _stat.maxMp = 0;
    _stat.attack = 28;
    _stat.critical = 0.2;
    _stat.criticalMultiplier = 1.5;
    _stat.defence = 6;
    _stat.speed = 180.f;

    // 스탯 한계 설정
    _maxHpLimit = 250.f;
    _attackLimit = 120.f;
    _defLimit = 10.f;
    _speedLimit = 270.f;

    // 등장 스테이지 설정
    _appearStage = 7;

    // 어그로 범위
    _aggroRange = 20;

    // 스탯 포션 등장 확률
    _statPotionProb = 0.02f;

    // 최적화
    _nextPlayerFindTime = 0.1f + (rand() % 20) / 100.f;
}

FireOrc::~FireOrc()
{

}

void FireOrc::BeginPlay()
{
    Super::BeginPlay();

    SetState(ObjectState::Move);
    SetState(ObjectState::Idle);

    DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
    if (scene)
        ApplyStageMultiplier(scene->GetStageLevel());
}

void FireOrc::Tick()
{
    Super::Tick();

    if (_state == ObjectState::Aim)
    {
        TickAim();
        return;
    }
}

void FireOrc::Render(HDC hdc)
{
    Super::Render(hdc);
}

void FireOrc::TickAim()
{
    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
    _aimTime += deltaTime;

    if (_aimTime >= _aimDuration)
    {
        SetState(ObjectState::Skill);
    }
}

void FireOrc::TickIdle()
{
    DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
    if (scene == nullptr)
        return;

    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

    if (_projectileCooldown > 0.f)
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

    Vec2Int myCellPosition = GetCellPos();
    Vec2Int targetCellPosition = _target->GetCellPos();

    int deltaX = abs(targetCellPosition.x - myCellPosition.x);
    int deltaY = abs(targetCellPosition.y - myCellPosition.y);
    int distance = deltaX + deltaY;

    bool sameColumn = (targetCellPosition.x == myCellPosition.x);
    bool sameRow = (targetCellPosition.y == myCellPosition.y);
    bool isInShootRange = (distance <= _maxShootRange);

    // 직선 사격 가능하면 조준 상태로 전환
    if ((sameColumn || sameRow) && isInShootRange && _projectileCooldown <= 0.f)
    {
        SetDir(GetLookAtDir(targetCellPosition));
        SetState(ObjectState::Aim);
        _aimTime = 0.f;

        // 방금 조준/사격을 준비했으니 잠깐 길찾기 쉬어줌
        _nextPathFindTime = 0.1f;
        return;
    }

    // 길찾기 쿨타임
    if (_nextPathFindTime > 0.f)
        return;

    if (distance > _aggroRange)
        return;

    if (distance == 1)
    {
        SetState(ObjectState::Idle);
        return;
    }

    static Vec2Int around[4] = {
        {0,-1}, {0,1}, {-1,0}, {1,0}
    };

    vector<Vec2Int> candidates;

    for (int index = 0; index < 4; index++)
    {
        Vec2Int point = targetCellPosition + around[index];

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

    vector<Vec2Int> path;

    // 길찾기 실패
    if (!scene->FindPath(this, myCellPosition, goal, path, _aggroRange))
    {
        _nextPathFindTime = 0.3f + (rand() % 30) / 100.f;
        return;
    }

    if (path.size() <= 1)
    {
        _nextPathFindTime = 0.2f + (rand() % 20) / 100.f;
        return;
    }

    _nextPathFindTime = 0.15f + (rand() % 15) / 100.f;

    Vec2Int nextCell = path[1];

    if (CanGo(nextCell))
    {
        SetCellPos(nextCell);
        _destPos = scene->ConvertPos(nextCell);
        SetState(ObjectState::Move);
    }
}

void FireOrc::TickMove()
{
    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();    

    Vec2 dir = (_destPos - _pos);
    if (dir.Length() < 0.8f)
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

void FireOrc::TickSkill()
{
    if (_projectileCooldown > 0.f)
    {
        SetState(ObjectState::Idle);
        return;
    }

    DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
    if (scene == nullptr)
    {
        SetState(ObjectState::Idle);
        return;
    }

    Player* player = scene->FindClosestPlayer(GetCellPos());
    if (player == nullptr)
    {
        SetState(ObjectState::Idle);
        return;
    }

    FireBallFireOrc* fireBall = new FireBallFireOrc();
    fireBall->SetOwner(this);
    fireBall->SetPos(GetPos());
    fireBall->SetDir(GetLookAtDir(player->GetCellPos()));

    GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_FireBallWhoosh", -1500);

    scene->AddActor(fireBall);

    _projectileCooldown = _projectileDelay;

    SetState(ObjectState::Idle);
}

void FireOrc::UpdateAnimation()
{
    SetFlipbook(_flipbookMove[_dir]);
}

#include "pch.h"
#include "ChainLightning.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "TimeManager.h"
#include "Creature.h"
#include "Utils.h"
#include "HitEffect.h"

ChainLightning::ChainLightning()
{
    SetLayer(LAYER_EFFECT);

    // 굵은 흰색 번개
    _lightningPen = CreatePen(PS_SOLID, 8, RGB(255, 255, 255));
}

ChainLightning::~ChainLightning()
{
    if (_lightningPen)
    {
        DeleteObject(_lightningPen);
        _lightningPen = nullptr;
    }
}

void ChainLightning::BeginPlay()
{
    Super::BeginPlay();

    DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
    if (scene == nullptr)
        return;

    if (_owner == nullptr)
        return;

    _targets.clear();

    Vec2Int ownerCell = _owner->GetCellPos();
    Dir ownerDir = _owner->GetDir();

    Vec2Int directionOffset[4] =
    {
        { 0, -1 },  // Up
        { 0,  1 },  // Down
        { -1, 0 },  // Left
        { 1,  0 }   // Right
    };

    Vec2Int frontCell = ownerCell + directionOffset[ownerDir];

    Vec2 startPos = scene->ConvertPos(_owner->GetFrontCellPos());

    for (int i = 0; i < _maxHits; i++)
    {
        Creature* target = FindNextTarget(startPos);
        if (target == nullptr || !IsValidTarget(target))
            break;

        _targets.push_back(target);

        LightningLine line = CreateLightningSegment(startPos, target->GetPos());
        _lines.push_back(line);
        
        startPos = target->GetPos();
    }
    _currentHitIndex = 0;
    _hitTimer = 0.f;
}

void ChainLightning::Tick()
{
    Super::Tick();

    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
    _elapsed += deltaTime;

    const float hitInterval = 0.03f;

    _hitTimer += deltaTime;

    if (_targets.empty())
    {
        GET_SINGLE(SceneManager)->GetCurrentScene()->RemoveActor(this);
        return;
    }

    if (_currentHitIndex < _targets.size() && _hitTimer >= hitInterval)
    {
        _hitTimer = 0.f;

        Creature* target = _targets[_currentHitIndex];

        if (!IsValidTarget(target) || target->IsDead())
        {
            _currentHitIndex++;
            return;
        }
        else
        {
            // 데미지 계산
            float damage = _owner->GetStat().attack * _damageScale;
            bool critical = false;
            damage = _owner->CalculatedDamage(damage, critical);

            // 한 명씩 타격
            target->OnDamaged(_owner, damage, critical);

            // 이펙트
            DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
            if (scene)
                scene->SpawnObject<HitEffect>(target->GetCellPos());

            // 다음 타격 준비
            _damageScale *= _decay;
        }        

        _currentHitIndex++;
    }

    if (_currentHitIndex >= _targets.size())
    {
        GET_SINGLE(SceneManager)->GetCurrentScene()->RemoveActor(this);
        return;
    }

    if (_elapsed >= _lifeTime)
    {
        GET_SINGLE(SceneManager)->GetCurrentScene()->RemoveActor(this);
    }
}

void ChainLightning::Render(HDC hdc)
{
    Super::Render(hdc);

    if (_lines.empty())
        return;

    Vec2 cameraPos = GET_SINGLE(SceneManager)->GetCameraPos();

    HPEN oldPen = (HPEN)SelectObject(hdc, _lightningPen);

    for (LightningLine& lightning : _lines)
    {
        if (lightning.points.size() < 2)
            continue;

        for (int i = 0; i < static_cast<int>(lightning.points.size()) - 1; i++)
        {
            Vec2 start = lightning.points[i];
            Vec2 end = lightning.points[i + 1];

            start.x -= (cameraPos.x - GWinSizeX / 2);
            start.y -= (cameraPos.y - GWinSizeY / 2);

            end.x -= (cameraPos.x - GWinSizeX / 2);
            end.y -= (cameraPos.y - GWinSizeY / 2);

            Utils::DrawLine(hdc, start, end);
        }
    }

    SelectObject(hdc, oldPen);
}

LightningLine ChainLightning::CreateLightningSegment(Vec2 start, Vec2 end)
{
    LightningLine line;

    const int segmentCount = 3;
    const float randomOffset = 40.f;

    for (int i = 0; i <= segmentCount; i++)
    {
        float t = static_cast<float>(i) / static_cast<float>(segmentCount);

        Vec2 point = start + (end - start) * t;

        float randomX = (rand() % 100 / 100.f - 0.5f) * randomOffset;
        float randomY = (rand() % 100 / 100.f - 0.5f) * randomOffset;

        if (i != 0 && i != segmentCount)
        {
            point.x += randomX;
            point.y += randomY;
        }
        line.points.push_back(point);
    }
    return line;
}

Creature* ChainLightning::FindNextTarget(Vec2 currentPos)
{
    DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
    if (scene == nullptr)
        return nullptr;

    Creature* bestTarget = nullptr;
    float bestDistanceSquared = FLT_MAX;

    for (Actor* actor : scene->_actors[LAYER_OBJECT])
    {
        Creature* creature = dynamic_cast<Creature*>(actor);
        if (creature == nullptr)
            continue;

        if (creature == _owner)
            continue;

        if (creature->IsDead())
            continue;

        bool alreadyHit = false;
        for (Creature* hitTarget : _targets)
        {
            if (creature == hitTarget)
            {
                alreadyHit = true;
                break;
            }
        }
        if (alreadyHit)
            continue;

        float distanceSquared = (creature->GetPos() - currentPos).LengthSquared();

        if (distanceSquared <= _maxDistance * _maxDistance)
        {
            if (distanceSquared < bestDistanceSquared)
            {
                bestDistanceSquared = distanceSquared;
                bestTarget = creature;
            }
        }
    }

    return bestTarget;
}

bool ChainLightning::IsValidTarget(Creature* target)
{
    if (target == nullptr)
        return false;

    DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
    if (scene == nullptr)
        return false;

    // 아직 scene에 존재하는지 확인
    for (Actor* actor : scene->_actors[LAYER_OBJECT])
    {
        if (actor == target)
            return true;
    }

    return false;
}
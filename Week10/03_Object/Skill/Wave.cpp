#include "pch.h"
#include "Wave.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "TimeManager.h"
#include "Creature.h"
#include "HitEffect.h"

Wave::Wave()
{
    SetLayer(LAYER_EFFECT);
}

Wave::~Wave()
{
}

void Wave::BeginPlay()
{
    Super::BeginPlay();

    if (_owner == nullptr)
    {
        // 주인이 없으면 바로 삭제
        GET_SINGLE(SceneManager)->GetCurrentScene()->RemoveActor(this);
        return;
    }

    // 파동 중심 = 플레이어 현재 월드 좌표
    _center = _owner->GetPos();

}

void Wave::Tick()
{
    Super::Tick();

    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
    _elapsed += deltaTime;

    // 반지름 확장
    _radius += _expandSpeed * deltaTime;

    // 몬스터 타격
    HitMonsters();

    // 수명 또는 최대 반지름 도달 시 제거
    if (_elapsed >= _lifeTime || _radius >= _maxRadius)
    {
        GET_SINGLE(SceneManager)->GetCurrentScene()->RemoveActor(this);
    }
}

void Wave::Render(HDC hdc)
{
    Super::Render(hdc);

    Vec2 camera = GET_SINGLE(SceneManager)->GetCameraPos();

    // 화면 좌표로 변환
    Vec2 screenCenter = _center;
    screenCenter.x -= (camera.x - GWinSizeX / 2);
    screenCenter.y -= (camera.y - GWinSizeY / 2);

    int left = static_cast<int>(screenCenter.x - _radius);
    int top = static_cast<int>(screenCenter.y - _radius);
    int right = static_cast<int>(screenCenter.x + _radius);
    int bottom = static_cast<int>(screenCenter.y + _radius);

    // 번개/죽음 느낌의 연한 파란+보라 계열
    HPEN pen = CreatePen(PS_SOLID, 4, RGB(180, 230, 255));
    HBRUSH brush = (HBRUSH)GetStockObject(NULL_BRUSH);

    HPEN   oldPen = (HPEN)SelectObject(hdc, pen);
    HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, brush);

    // 바깥 원만 그려서 링처럼 보이게
    Ellipse(hdc, left, top, right, bottom);

    SelectObject(hdc, oldPen);
    SelectObject(hdc, oldBrush);
    DeleteObject(pen);
}

void Wave::HitMonsters()
{
    DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
    if (scene == nullptr || _owner == nullptr)
        return;

    // 공격력 기반 데미지
    float baseAttack = _owner->GetStat().attack;
    float damage = baseAttack * _damageRatio;

    // LAYER_OBJECT 전체에서 Creature만 검사
    for (Actor* actor : scene->_actors[LAYER_OBJECT])
    {
        Creature* creature = dynamic_cast<Creature*>(actor);
        if (creature == nullptr)
            continue;

        if (creature == _owner)
            continue;

        if (creature->IsDead())
            continue;

        // 이미 맞은 몬스터는 스킵 (파동이 지나가도 1번만)
        bool alreadyHit = false;
        for (Creature* hit : _hitTargets)
        {
            if (hit == creature)
            {
                alreadyHit = true;
                break;
            }
        }
        if (alreadyHit)
            continue;

        // 거리 계산 (원 안에 들어왔는지)
        Vec2 pos = creature->GetPos();
        Vec2 diff = pos - _center;
        float distSq = diff.LengthSquared();

        if (distSq <= _radius * _radius)
        {
            // 데미지 적용
            bool critical = false;
            damage = _owner->CalculatedDamage(damage, critical);
            creature->OnDamaged(_owner, damage, critical);
            _hitTargets.push_back(creature);

            Vec2Int hitCell = scene->WorldToCell(pos);
            scene->SpawnObject<HitEffect>(hitCell);

            // 히트 이펙트 (셀 좌표로 변환해서 Spawn)
            scene->SpawnObject<HitEffect>(hitCell);
        }
    }
}

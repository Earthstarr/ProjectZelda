#include "pch.h"
#include "BlackHole.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "DevScene.h"
#include "Creature.h"
#include "HitEffect.h"
#include "TimeManager.h"
#include "Flipbook.h"
#include "Texture.h"
#include "Player.h"

BlackHole::BlackHole()
{
    SetScale(6.f, 6.f);
    _flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_BlackHole");
}

BlackHole::~BlackHole()
{
}

void BlackHole::BeginPlay()
{
    Super::BeginPlay();
}

void BlackHole::Tick()
{
    Super::Tick();

    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
    _elapsed += deltaTime;
    _tickElapsed += deltaTime;

    DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
    if (!scene)
        return;

    Player* player = scene->FindPlayer();
    if (!player)
        return;

    // 블랙홀 유지 시간 종료되면 즉시 삭제
    if (_elapsed >= _duration)
    {
        scene->RemoveActor(this);
        return;
    }

    // 블랙홀 중심 (월드 좌표)
    Vec2 centerPosition = GetPos();

    // 셀 기반 radius 를 픽셀 단위로 확장
    float suctionRange = _radius * 50.0f;   // 필요하면 80~120 등으로 조절 가능

    float currentTime = _elapsed;

    for (Actor* actor : scene->GetActors(LAYER_OBJECT))
    {
        Creature* creature = dynamic_cast<Creature*>(actor);
        if (!creature || creature->IsDead() || creature == player)
            continue;

        Vec2 creaturePosition = creature->GetPos();
        float distanceFromCenter = (centerPosition - creaturePosition).Length();
        if (distanceFromCenter > suctionRange)
            continue;

        // 끌어당김
        Vec2 direction = (centerPosition - creaturePosition);
        if (direction.Length() > 1.f)
        {
            direction.Normalize();
            float suctionPower = 150.0f;
            creaturePosition += direction * suctionPower * deltaTime;
            creature->SetPos(creaturePosition);
            creature->SetCellPos(scene->WorldToCell(creaturePosition), false);
        }
        
        // 몬스터별 개별 타이밍        
        if (_nextDamageTime.contains(creature) == false)
        {
            // 최초 등록 시 랜덤 오프셋 추가 0 ~ 0.1초
            _nextDamageTime[creature] = currentTime + (float(rand() % 100) / 1000.f);
        }

        if (currentTime >= _nextDamageTime[creature])
        {
            float attackPower = player->GetStat().attack;
            float damage = attackPower * _damagePerSecond * (_tickInterval / 1.0f);

            bool critical = false;
            damage = _owner->CalculatedDamage(damage, critical);
            creature->OnDamaged(player, damage, critical, true);

            scene->SpawnObject<HitEffect>(creature->GetCellPos());

            // 다음 데미지 시간 설정 + 랜덤 offset
            float randomOffset = float((rand() % 200) / 1000.f) - 0.1f; // -0.1 ~ 0.1초
            float next = currentTime + _tickInterval + randomOffset;
            float minGap = _tickInterval * 0.95f; // 최소 데미지 간격

            if (next < currentTime + minGap)
                next = currentTime + minGap;

            _nextDamageTime[creature] = next;
        }
    }
}

void BlackHole::Render(HDC hdc)
{
    Super::Render(hdc);
}
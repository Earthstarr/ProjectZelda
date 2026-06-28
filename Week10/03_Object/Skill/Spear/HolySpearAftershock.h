#pragma once
#include "FlipbookActor.h"
#include "Sprite.h"
#include "Creature.h"

class HolySpearAftershock : public FlipbookActor
{
    using Super = FlipbookActor;

public:
    HolySpearAftershock();
    virtual ~HolySpearAftershock() override {}

    virtual void BeginPlay() override;
    virtual void Tick() override;

    void SetOwner(Creature* owner) { _owner = owner; }
    void SetDir(Dir dir);

private:
    Creature* _owner = nullptr;
    Dir _dir = DIR_UP;

    float _life = 0.4f;
    float _elapsed = 0.f;
    float _damage = 0.f;
    Vec2 _attackOrigin = { 0,0 };     // 실제 데미지 들어가는 위치

    // 일정시간마다 데미지 적용
    unordered_map<Creature*, float> _damageTimer;
    unordered_map<Creature*, float> _damageAccum;
    float _tickInterval = 0.1f;

};

#pragma once
#include "GameObject.h"
#include "Creature.h"

class BlackHole : public GameObject
{
    using Super = GameObject;

public:
    BlackHole();
    virtual ~BlackHole();

    virtual void BeginPlay() override;
    virtual void Tick() override;
    virtual void Render(HDC hdc) override;

    void SetOwner(Creature* owner) { _owner = owner; }

private:
    Creature* _owner = nullptr;

    float _duration = 6.0f;         // 유지 시간
    float _elapsed = 0.f;

    float _damagePerSecond = 1.2f;
    float _damageStack = 0.f;
    int   _radius = 7;               // 블랙홀 범위

    float _tickInterval = 0.25f;   // DOT 계산 간격
    float _tickElapsed = 0.f;
    unordered_map<Creature*, float> _nextDamageTime; // 몬스터 개별 타이머

};
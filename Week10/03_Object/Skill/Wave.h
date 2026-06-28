#pragma once
#include "Actor.h"

class Creature;

class Wave : public Actor
{
    using Super = Actor;

public:
    Wave();
    virtual ~Wave() override;

    void SetOwner(Creature* owner) { _owner = owner; }

    virtual void BeginPlay() override;
    virtual void Tick() override;
    virtual void Render(HDC hdc) override;

private:
    void HitMonsters();

private:
    Creature* _owner = nullptr;

    Vec2  _center = {};
    float _radius = 0.f;             // 현재 파동 반지름 (픽셀)
    float _maxRadius = 200.f;        // 최대 반지름
    float _expandSpeed = 600.f;      // 초당 확장 속도 (픽셀/sec)

    float _elapsed = 0.f;
    float _lifeTime = 0.8f;          // 수명 (초)

    float _damageRatio = 0.3f;       // 공격력 비례 계수
    float _knockbackPower = 80.f;    // 넉백 파워

    // 한 몬스터를 여러 번 맞추지 않도록 체크
    std::vector<Creature*> _hitTargets;
};

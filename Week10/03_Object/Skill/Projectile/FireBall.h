#pragma once
#include "Projectile.h"
#include "Creature.h"

class FireBall : public Projectile
{
	using Super = Projectile;

public:
	FireBall();
	virtual ~FireBall() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	virtual void TickIdle() override;
	virtual void TickMove() override;

	virtual void UpdateAnimation() override;

	void SetOwner(Creature* owner) { _owner = owner; }
	Creature* GetOwner() { return _owner; }

	void HitMonsters();

protected:
	Flipbook* _flipbookMove[4] = {};
	Creature* _owner = nullptr;
	float _travelDistance = 0.f;        // 이동 누적 거리
	float _maxTravelDistance = 10 * 48; // 20칸 이동
	unordered_set<Creature*> _hitSet;	// 중복타격 방지용 셋
};


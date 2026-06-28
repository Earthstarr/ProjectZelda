#pragma once
#include "Projectile.h"
#include "Creature.h"

class FireBallRedSnake : public Projectile
{
	using Super = Projectile;

public:
	FireBallRedSnake();
	virtual ~FireBallRedSnake() override {}

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	virtual void TickIdle() override {}
	virtual void TickMove() override {}

	virtual void UpdateAnimation() override;

	void SetOwner(Creature* owner) { _owner = owner; }

	void HitTarget();   // 직선 1칸 충돌

private:
	Flipbook* _flipbookMove[4] = {};
	Creature* _owner = nullptr;

	float _travelDistance = 0.f;
	float _maxTravelDistance = 10 * 48; // 12칸 이동 가능

};

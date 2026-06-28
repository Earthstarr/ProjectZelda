#pragma once

#include "Monster.h"

class Flipbook;
class Collider;
class BoxCollider;
class Player;

class RedSnake : public Monster
{
	using Super = Monster;

public:
	RedSnake();
	virtual ~RedSnake() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	void TickAim();

private:
	virtual void TickIdle() override;
	virtual void TickMove() override;
	virtual void TickSkill() override;

	virtual void UpdateAnimation() override;

private:
	Flipbook* _flipbookMove[4] = {};
	float _attackDelay = 1.f;

	Player* _target = nullptr; // TEMP

	float _minShootRange = 4.f;			// 발사 최소거리 (칸 단위)
	float _maxShootRange = 11.f;		// 발사 최대거리 (칸 단위)
	float _projectileCooldown = 0.f;
	float _projectileDelay = 2.f;		// 발사 쿨타임

	float _aimTime = 0.f;          // 조준 경과시간
	float _aimDuration = 0.6f;     // 0.6초 조준 후 발사
};

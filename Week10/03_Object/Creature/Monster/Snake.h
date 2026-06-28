#pragma once

#include "Monster.h"

class Flipbook;
class Collider;
class BoxCollider;
class Player;

class Snake : public Monster
{
	using Super = Monster;

public:
	Snake();
	virtual ~Snake() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

private:
	virtual void TickIdle() override;
	virtual void TickMove() override;
	virtual void TickSkill() override;

	virtual void UpdateAnimation() override;

private:
	Flipbook* _flipbookMove[4] = {};
	float _attackDelay = 1.f;

	Player* _target = nullptr; // TEMP
};

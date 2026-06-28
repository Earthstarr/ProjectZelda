#pragma once
#include "Projectile.h"
#include "Creature.h"

class Arrow : public Projectile
{
	using Super = Projectile;

public:
	Arrow();
	virtual ~Arrow() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	virtual void TickIdle() override;
	virtual void TickMove() override;

	virtual void UpdateAnimation() override;

	void SetOwner(Creature* owner) { _owner = owner; }
	Creature* GetOwner() { return _owner; }

protected:
	Flipbook* _flipbookMove[4] = {};
	Creature* _owner = nullptr;
};


#pragma once
#include "Actor.h"
#include "Sprite.h"
#include "Creature.h"

class HolySpearCutscene : public Actor
{
	using Super = Actor;

public:
	HolySpearCutscene();
	virtual ~HolySpearCutscene() override {}

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	void SetOwner(Creature* owner) { _owner = owner; }

private:
	Creature* _owner = nullptr;
	Sprite* _sprite = nullptr;

	float _alpha = 255.f;
};

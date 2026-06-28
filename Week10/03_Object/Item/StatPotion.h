#pragma once
#include "GameObject.h"

enum class PotionType
{
	MaxHp,
	MaxMp,
	Attack,
	Defence,
	Critical,
};


class StatPotion : public GameObject
{
	using Super = GameObject;

public:
	StatPotion();
	virtual ~StatPotion() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	virtual void TickIdle() override {}
	virtual void TickMove() override {}
	virtual void TickSkill() override {}
	virtual void UpdateAnimation() override;

	PotionType GetPotionType() const { return _type; }
	void SetPotionType(PotionType type) { _type = type; }
	int GetValue() const { return _value; }
	void SetValue(int value) { _value = value; }

	// 스테이지 기반으로 증가치 설정
	void SetupPotion(int stageLevel);

protected:
	Flipbook* _flipbook = {};
	
	PotionType _type;
	int _value = 0;
};


#pragma once

#include "Creature.h"

class Flipbook;
class Collider;
class BoxCollider;
class Player;

enum class MonsterType
{
	Snake,
	Orc,
	RedSnake,
	FireOrc,
	BossSnake,
	BossOctopus
};

class Monster : public Creature
{
	using Super = Creature;

public:
	Monster();
	virtual ~Monster() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	MonsterType GetMonsterType() const { return _monsterType; }
	int _aggroRange = 15;
	float _statPotionProb = 0.01f;

protected:
	virtual void TickIdle() override;
	virtual void TickMove() override;
	virtual void TickSkill() override;

	virtual void UpdateAnimation() override;
		
	virtual void ApplyStageMultiplier(int stage);

	MonsterType _monsterType = MonsterType::Snake;


	// 자식별 스폰마리수 제어
	virtual int GetDesiredSpawnCount(int stage) { return 0; }

	// 스탯 최대 성장 한계치 설정
	float _maxHpLimit = 9999.f;
	float _attackLimit = 9999.f;	
	float _defLimit = 9999.f;
	float _speedLimit = 9999.f;
	float _expLimit = 9999.f;

	int _appearStage = 1;	// 첫 등장스테이지 설정	

private:
	Flipbook* _flipbookMove[4] = {};
	float _attackDelay = 1.f;

	Player* _target = nullptr; // TEMP
};


#pragma once

#include "GameObject.h"

class Flipbook;
class Collider;
class BoxCollider;

struct Stat
{
	int32 level = 1;
	float RemainExp = 100;
	float exp = 0;
	float hp = 100;
	float maxHp = 100;
	float mp = 100;
	float maxMp = 100;
	float hpRegenRate = 0.01f;
	float mpRegenRate = 0.01f;
	float attack = 10;
	float critical = 10;
	float criticalMultiplier = 1.5f;
	float defence = 0;
	float speed = 0;
};

class Creature : public GameObject
{
	using Super = GameObject;

public:
	Creature();
	virtual ~Creature() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	virtual bool CanGo(Vec2Int cellPos) override;
	virtual int GetWidth()  const { return 1; }   // 기본 몬스터 = 1x1
	virtual int GetHeight() const { return 1; }

	virtual void TickIdle() override {}
	virtual void TickMove() override {}
	virtual void TickSkill() override {}
	virtual void UpdateAnimation() override {}

	virtual void OnDamaged(Creature* attacker, float Attackerdamage,bool isCritical, bool ignoreDef = false);

	// 크리티컬시 데미지 계산
	virtual float CalculatedDamage(float baseDamage, bool& isCritical);

	bool IsDead() { return _isDead; }

	void SetStat(Stat stat) { _stat = stat; }
	Stat& GetStat() { return _stat; }

	bool GetPendingDestory() { return _pendingDestroy; }

protected:
	
	Stat _stat;
	bool _isDead = false;
	bool _pendingDestroy = false;

	// 머리위 hp바
	bool _showHpBar = true;
	int _hpBarWidth = 40;
	int _hpBarHeight = 6;

	float _nextPathFindTime = 0.f;      // 다음 길찾기까지 남은 시간
	float _pathFindInterval = 0.2f;     // 최소 0.2초 간격으로만 길찾기 허용
	float _pathFindFailDelay = 0.5f;    // 실패 시 0.5초 뒤에 재시도
	float _nextPlayerFindTime;	// 플레이어 탐색 쿨타임
	
};


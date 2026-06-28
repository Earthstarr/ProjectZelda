#pragma once

#include "Monster.h"

class Flipbook;
class Player;
class DangerZoneActor;

// 보스 내부 패턴 상태
enum class BossSnakePattern
{
	None,
	Charge,
	Spin,
	Breath,
};

class BossSnake : public Monster
{
	using Super = Monster;

public:
	BossSnake();
	virtual ~BossSnake() override {}

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void TickIdle() override;
	virtual void TickMove() override;
	virtual void TickSkill() override;
	virtual void UpdateAnimation() override;

	virtual int GetWidth()  const override { return 2; }
	virtual int GetHeight() const override { return 2; }

private:
	// 이동/애니메이션
	Flipbook* _flipbookMove[4] = {};

	// 타겟 & 패턴
	Player* _target = nullptr;
	BossSnakePattern _pattern = BossSnakePattern::None;
	bool IsPlayerOnSameLine() const;

	// 플레이어 타격 이펙트 및 데미지
	void HitPlayerWithEffect(Vec2Int cell, float damage);

	// 패턴용 타이머
	float _stateTime = 0.f;

	// 스킬 발동 조건 거리
	int _skillRange = 15;	

	// 경고 표시 & 패턴 시작
	void StartCharge();
	void StartSpin();
	void StartBreath();

	// 경고지대 표시
	void SpawnDangerZoneLine(Dir dir, int length);
	void SpawnDangerZoneSqure(int radius);
	void SpawnDangerZoneCone(Dir dir, int length, int width);

	// 보조 함수
	bool UpdateTarget();                 // 플레이어 추적 + 어그로 체크
	bool IsPlayerInSkillRange() const;   // 스킬 사용 가능 거리인지

	// 돌진패턴
	void ApplyChargeDamage();  // 범위 데미지
	void TeleportChargeEnd();  // 순간이동

	// 스킬난사를 막기위한 쿨타임
	float _skillCooldown = 0.f;
	float _skillCooldownMin = 1.f;
	float _skillCooldownMax = 5.f;

	// 스킬별 발동 사거리 조건
	int _spinRange = 4;
	int _chargeRange = 10;
	int _breathRange = 20;

	// 스킬별 선딜
	float _spinStartUp = 0.4f;
	float _chargeStartUp = 0.5f;
	float _breathStartUp = 0.8f;

	// 스킬별 데미지
	float _spinDamage;
	float _chargeDamage;
	float _breathDamage;
};

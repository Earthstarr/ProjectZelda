#pragma once

#include "Monster.h"

class Flipbook;
class Player;
class DangerZoneActor;

// 보스 내부 패턴 상태
enum class BossOctopusPattern
{
	None,
	Spin,
	Charge,
	Breath,
	Grab,
	InkRain
};

class BossOctopus : public Monster
{
	using Super = Monster;

public:
	BossOctopus();
	virtual ~BossOctopus() override {}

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
	BossOctopusPattern _pattern = BossOctopusPattern::None;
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
	void StartGrab();
	void StartInkRain();

	// 경고지대 표시
	void SpawnDangerZoneLine(Dir dir, int length);
	void SpawnDangerZoneSqure(int radius);
	void SpawnDangerZoneSqure2(Vec2Int world, int radius);
	void SpawnDangerZoneCone(Dir dir, int length, int width);
	void SpawnDangerZoneCross(int length);

	// 보조 함수
	bool UpdateTarget();							     // 플레이어 추적 + 어그로 체크
	bool IsPlayerInSkillRange() const;					 // 스킬 사용 가능 거리인지
	bool IsPlayerInGrabRange(Player* player, int range);
	BossOctopusPattern ChooseRandomPattern();			 // 랜덤 패턴 선택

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
	float _breathStartUp = 0.7f;
	float _grabStartUp = 0.3f;
	float _inkStartUp = 0.7f;

	// 스킬별 데미지
	float _spinDamage;
	float _chargeDamage;
	float _breathDamage;
	float _grabDamage;
	float _inkDamage;

	// 잡기 공격 범위
	float _grabRange = 20.f;	

	// 먹물 장판 공격	
	int _inkCount = 180;       // 랜덤 장판 개수
	set<Vec2Int> _inkcells;

	// 각 스킬 사용확률
	float _probGrab = 0.20f;
	float _probSpin = 0.20f;
	float _probCharge = 0.20f;
	float _probBreath = 0.20f;
	float _probInk = 0.20f;
	
};

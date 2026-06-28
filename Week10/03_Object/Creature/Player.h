#pragma once

#include "FlipbookActor.h"
#include "Creature.h"
#include "PlayerSkillData.h"

enum SkillType
{
	SKILL_WAVE,
	SKILL_FIREBALL,
	SKILL_CHAINLIGHTNING,
	SKILL_BLACKHOLE,
	SKILL_ULTIMATE,
	SKILL_MANA_RESONANCE,
	SKILL_VITAL_RESONANCE,
	SKILL_MAX,
};

extern int _skillUnlockLevel[SKILL_MAX];

class Flipbook;
class Collider;
class BoxCollider;
class Sound;

class Player : public Creature
{
	using Super = Creature;
public:
	Player();
	virtual ~Player() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;
	

	// 스킬
	bool _skillUnlocked[SKILL_MAX] = {};
	void checkSkillUnlock();
	void ShowUnlockMessage(SkillType skill);
	void UnlockUltimate();

	void ShowLevelUpMessage(int newLevel);

	float GetTeleportCooldown() const { return _teleportCooldown; }

	// 맵 디버프
	float GetBaseSpeed() { return _baseSpeed; }
	float GetBaseMaxMp() { return _baseMaxMp; }
	float GetBaseHpRegenRate() { return _basePlayerHpRegenRate; }
	void ResetMapDebuff();
	void IncreaseMaxMp(float amount);

	virtual void OnDamaged(Creature* attacker, float Attackerdamage, bool IsCritical, bool ignoreDef = false) override;

	void Immortal(float time);
	bool IsImmortal() const { return _isImmortal; }

	// 사운드
	void SetFootstepSound(Sound* footstepSound) { _footstepSound = footstepSound; }
	void PlayFootstepSound();
	void StopFootstepSound(bool reset = true);
	Sound* _footstepSound = nullptr;
	bool _isFootstepPlaying = false;
	float _footstepTimer = 0.f;

	LPDIRECTSOUNDBUFFER _footstepBuffer = nullptr;

private:
	virtual void TickIdle() override;
	virtual void TickMove() override;
	virtual void TickSkill() override;

	virtual void UpdateAnimation() override;
	void Teleport();

	void checkLevelUp();

	void SetWeaponType(WeaponType weaponType) { _weaponType = weaponType; }
	WeaponType GetWeaponType() { return _weaponType; }
		

private:
	Flipbook* _flipbookIdle[4] = {};
	Flipbook* _flipbookMove[4] = {};
	Flipbook* _flipbookAttack[4] = {};
	Flipbook* _flipbookBow[4] = {};
	Flipbook* _flipbookStaff[4] = {};

	int _currentMagic = 0;

	bool _keyPressed = false;
	WeaponType _weaponType = WeaponType::Sword;
	float _sumTime = 0.f;

	float _baseSpeed;		// 디버프 적용 전 기본 스탯 저장
	float _baseMaxMp;
	float _basePlayerHpRegenRate;

	// 무적
	float _immortalTime = 0.f;
	bool _isImmortal = false;

	void DevSetLevel(int newLevel);

	// 텔레포트
	float _teleportCooldown = 0.f;
	float _teleportCooldownDuration = 5.f;

	// 이동중 스킬 사용
	bool DashForUseSkill();

	// 대시 이후 스킬사용을 위한 버퍼
	bool _queuedSkill = false;
	WeaponType _queuedWeapon;
	int _queuedMagic = 0;

	
};


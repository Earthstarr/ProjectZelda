#include "pch.h"
#include "Player.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "SoundManager.h"
#include "Flipbook.h"
#include "CameraComponent.h"
#include "DevScene.h"
#include "Arrow.h"
#include "FireBall.h"
#include "HitEffect.h"
#include "BlackHole.h"
#include "ChainLightning.h"
#include "Wave.h"
#include "HolySpear.h"
#include "HolySpearAftershock.h"
#include "HolySpearCutscene.h"
#include "PlayerSkillData.h"
#include "Sound.h"
#include "TeleportEffect.h"


int _skillUnlockLevel[SKILL_MAX] = { 4, 8, 12, 18, 999, 999, 999 }; // 스킬 해금 레벨

SkillInfo g_skillInfos[SKILL_MAX] =
{
	{ SKILL_WAVE, SkillRarity::Common,
		L"[파동] - Q (MP 10)",
		L"주변 공간의 장(場) 압력을 순간적으로 역전시켜—\n"
		L"등방성(等方性) 충격면을 외부로 방사하는 초단위 위상 충격식.\n"
		L"파면은 플레이어 공격력의 0.3배수로 단일 구조 파괴를 가함",
		10 },

	{ SKILL_FIREBALL, SkillRarity::Rare,
		L"[파이어볼] - W (MP 20)",
		L"열(熱) 위상과 마력장을 연성하여 ‘연소핵(燃燒核)’을 형성하고,\n"
		L"핵 주위에 생성된 열층의 유동 흐름을 직선으로 가속하여 발사하는 화염 연산식.\n"
		L"불안정한 열막이 대상을 관통하며 플레이어 공격력의 0.5배수 단타를 부여",
		20 },

	{ SKILL_CHAINLIGHTNING, SkillRarity::Epic,
		L"[체인 라이트닝] - E (MP 30)",
		L"대상 주변의 전기적 퍼텐셜 차이를 강제 증폭시켜,\n"
		L"가장 낮은 저항 경로를 따라 연속적으로 도약하는 전격(電擊) 연산식.\n"
		L"첫 타격은 플레이어 공격력의 1.2배수로 작동하고,\n"
		L"연속 방전마다 0.05배수씩 감쇠하며 최대 14명의 적에게 연쇄 타격",
		30 },

	{ SKILL_BLACKHOLE, SkillRarity::Legendary,
		L"[공간연산식 - 중첩 균열장] - R (MP 150) [방어무시]",
		L"차원막의 위상(位相)을 공진 주파수에 맞춰 변조함으로써 균열장을 생성하고,\n"
		L"그 안에서 발생하는 중첩 압력선을 이용해 대상을 중심점으로 향하게 끌어당기며,\n"
		L"균열장 내부의 불안정한 위상 진동이 지속적인 구조 손상을 가하는 고등 차원술식\n"
		L"위상 진동이 초당 플레이어 공격력의 1.2배에 해당하는 구조 손상을6초 동안 지속적으로 유발\n",
		60 },

	{ SKILL_ULTIMATE, SkillRarity::Ultimate,
		L"《원로기사단식 - 공적(空斫)창격》 - V (MP 500) [방어무시]",
		L"잊혀진 창술가가 남긴 전승(傳承) 궤도식을 참조해,마력장 주파수를\n"
		L"창식(槍式) 궤도 함수로 변환하고 차원계(次元界)에 의식적으로 존재하는\n"
		L"‘개념적 창(槍)’을 현실좌표로 강제로 고정시키는 사상병기(思像兵器) 형태로\n"
		L"재현하여 공간연속체를 단층으로 절단하도록 구성된 고등 사상현구식\n"
		L"현구(現構)된 ‘개념적 창(槍)’이 일차 단층 절단으로 플레이어 공격력의 20.0배 충격을 가하며,\n"
		L"이어지는 잔류 궤도면이 광역으로 10.0배 규모의 2차 공간 절단을 발생",
		150 },

	{ SKILL_MANA_RESONANCE, SkillRarity::Passive,
		L"[깨달음] 마나 공명",
		L"내재한 마력의 흐름과 공명하여, 마나 회복 효율이 대폭 증폭됩니다.",
		0 },

	{ SKILL_VITAL_RESONANCE, SkillRarity::Passive,
		L"[깨달음] 활력 공명",
		L"생체 에너지의 리듬과 공명하여, 자연 회복 능력이 대폭 증폭됩니다.",
		0 },
};

Player::Player()
{
	_flipbookIdle[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_IdleUp");
	_flipbookIdle[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_IdleDown");
	_flipbookIdle[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_IdleLeft");
	_flipbookIdle[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_IdleRight");

	_flipbookMove[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_MoveUp");
	_flipbookMove[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_MoveDown");
	_flipbookMove[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_MoveLeft");
	_flipbookMove[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_MoveRight");

	_flipbookAttack[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_AttackUp");
	_flipbookAttack[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_AttackDown");
	_flipbookAttack[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_AttackLeft");
	_flipbookAttack[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_AttackRight");

	_flipbookBow[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_BowUp");
	_flipbookBow[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_BowDown");
	_flipbookBow[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_BowLeft");
	_flipbookBow[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_BowRight");

	_flipbookStaff[DIR_UP] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_StaffUp");
	_flipbookStaff[DIR_DOWN] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_StaffDown");
	_flipbookStaff[DIR_LEFT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_StaffLeft");
	_flipbookStaff[DIR_RIGHT] = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_StaffRight");

	CameraComponent* camera = new CameraComponent();
	AddComponent(camera);
	
	_stat.level = 1;
	_stat.exp = 0;
	_stat.hp = 100;
	_stat.maxHp = 100;
	_stat.mp = 100;
	_stat.maxMp = 100;
	_stat.hpRegenRate = 0.01f; // 초당 체력 1% 회복
	_stat.mpRegenRate = 0.025f; // 초당 마나 2.5% 회복
	_stat.attack = 10;
	_stat.critical = 0.1f;
	_stat.criticalMultiplier = 1.5;
	_stat.defence = 5;
	_stat.speed = 300.f;

	_showHpBar = true;

	// 생성시 베이스 스탯 저장
	_baseSpeed = _stat.speed;
	_baseMaxMp = _stat.maxMp;
	_basePlayerHpRegenRate = _stat.hpRegenRate;
		
	bool Test = false;

	if (Test)
	{
		_stat.level = 100;
		_stat.exp = 0;
		_stat.hp = 5000;
		_stat.maxHp = 5000;
		_stat.mp = 5000;
		_stat.maxMp = 5000;
		_stat.hpRegenRate = 0.1f; // 초당 체력 1% 회복
		_stat.mpRegenRate = 1.f; // 초당 마나 1.5% 회복
		_stat.attack = 40;
		_stat.defence = 10;
		_stat.speed = 500.f;

		_skillUnlocked[SKILL_WAVE] = true;
		_skillUnlocked[SKILL_FIREBALL] = true;
		_skillUnlocked[SKILL_CHAINLIGHTNING] = true;
		_skillUnlocked[SKILL_BLACKHOLE] = true;
		_skillUnlocked[SKILL_ULTIMATE] = true;
		_skillUnlocked[SKILL_MANA_RESONANCE] = true;
		_skillUnlocked[SKILL_VITAL_RESONANCE] = true;

		_showHpBar = true;

		// 생성시 베이스 스탯 저장
		_baseSpeed = _stat.speed;
		_baseMaxMp = _stat.maxMp;
		_basePlayerHpRegenRate = _stat.hpRegenRate;

		//UnlockUltimate();
	}
}

Player::~Player()
{

}

void Player::BeginPlay()
{
	Super::BeginPlay();	

	SetState(ObjectState::Move);
	SetState(ObjectState::Idle);

}

void Player::Tick()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	DevScene* dev = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());	
	
	// 메시지 중에는 이동/입력 정지 & 이동 상태 초기화
	if (dev && dev->IsMessageActive())
	{
		StopFootstepSound(true);
		_footstepTimer = 0.f;

		SetState(ObjectState::Idle);
		_destPos = _pos;
		_keyPressed = false;

		return; // 이동, 입력, 스킬, 발소리 정지
	}

	Super::Tick();

	
	_sumTime += deltaTime;

	if (_isImmortal)
	{
		_immortalTime -= deltaTime;
		if (_immortalTime <= 0.f)
		{
			_isImmortal = false;
			_immortalTime = 0.f;
		}
	}

	{
		// 플레이어 체력 회복. 레벨 비례
		float regenAmount = _stat.maxHp * _stat.hpRegenRate * deltaTime;
		_stat.hp += regenAmount;

		if (_stat.hp > _stat.maxHp)
			_stat.hp = _stat.maxHp;
	}
	{
		// 플레이어 마나 회복. 레벨 비례
		float regenAmount = _stat.maxMp * _stat.mpRegenRate * deltaTime;
		_stat.mp += regenAmount;

		if (_stat.mp > _stat.maxMp)
			_stat.mp = _stat.maxMp;
	}

	if (_teleportCooldown > 0.f)
	{
		_teleportCooldown -= deltaTime;
		if (_teleportCooldown < 0.f)
			_teleportCooldown = 0.f;
	}

	checkLevelUp();
	checkSkillUnlock();

	// ========== 스킬 ==========

	// 근접 공격 (A)
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::A))
	{
		if (_state == ObjectState::Idle || _state == ObjectState::Move)
		{
			_queuedSkill = true;
			_queuedWeapon = WeaponType::Sword;
			_queuedMagic = 0;
						
			GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_SwordAttack", -2000);

			// 이동중인데 목표지점까지 멀면 빠르게 대시
			if (!DashForUseSkill())
				return;
		}
	}

	// 텔레포트
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::SpaceBar))
	{
		if (_teleportCooldown <= 0.f)
		{
			Teleport();
			_teleportCooldown = _teleportCooldownDuration; // 쿨 시작
		}
	}

	// 활 공격 (S)
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::S))
	{
		if (_state == ObjectState::Idle || _state == ObjectState::Move)
		{
			_queuedSkill = true;
			_queuedWeapon = WeaponType::Bow;
			_queuedMagic = 0;

			GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_ArrowWhoosh", -2000);

			// 이동중인데 목표지점까지 멀면 빠르게 대시
			if (!DashForUseSkill())
				return;
		}
	}

	// 마법 1~4
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::Q) && _skillUnlocked[SKILL_WAVE]) // 파동
	{
		if (_state == ObjectState::Idle || _state == ObjectState::Move)
		{
			if (_stat.mp < 10)
				return;

			_queuedSkill = true;
			_queuedWeapon = WeaponType::Staff;
			_queuedMagic = 1;
						
			GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_Wave", -2500);

			// 이동중인데 목표지점까지 멀면 빠르게 대시
			if (!DashForUseSkill())
				return;
		}
	}
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::W) && _skillUnlocked[SKILL_FIREBALL]) // 파이어볼
	{
		if (_state == ObjectState::Idle || _state == ObjectState::Move)
		{
			if (_stat.mp < 20)
				return;

			_queuedSkill = true;
			_queuedWeapon = WeaponType::Staff;
			_queuedMagic = 2;
			
			GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_FireBallWhoosh", -1500);

			// 이동중인데 목표지점까지 멀면 빠르게 대시
			if (!DashForUseSkill())
				return;
		}
	}
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::E) && _skillUnlocked[SKILL_CHAINLIGHTNING]) // 체인 라이트닝
	{
		if (_state == ObjectState::Idle || _state == ObjectState::Move)
		{
			if (_stat.mp < 30)
				return;

			_queuedSkill = true;
			_queuedWeapon = WeaponType::Staff;
			_queuedMagic = 3;
			
			GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_ChainLightning", -2000);

			// 이동중인데 목표지점까지 멀면 빠르게 대시
			if (!DashForUseSkill())
				return;
		}
	}
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::R) && _skillUnlocked[SKILL_BLACKHOLE]) // 차원균열
	{
		if (_state == ObjectState::Idle || _state == ObjectState::Move)
		{
			if (_stat.mp < 150)
				return;

			_queuedSkill = true;
			_queuedWeapon = WeaponType::Staff;
			_queuedMagic = 4;
			
			GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_BlackHole", -2000);

			// 이동중인데 목표지점까지 멀면 빠르게 대시
			if (!DashForUseSkill())
				return;
		}
	}
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::V) && _skillUnlocked[SKILL_ULTIMATE]) // 궁극기
	{
		if (_state == ObjectState::Idle || _state == ObjectState::Move)
		{
			if (_stat.mp < 500)
				return;

			_queuedSkill = true;
			_queuedWeapon = WeaponType::Staff;
			_queuedMagic = 5;

			// 이동중인데 목표지점까지 멀면 빠르게 대시
			if (!DashForUseSkill())
				return;
		}
	}

	// 개발자 키 설정
	/*if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::F1))
	{
		DevSetLevel(10);
		_stat.RemainExp = 0;
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::F2))
	{
		DevSetLevel(19);
		_stat.RemainExp = 0;
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::F3))
	{
		_stat.exp += 5000;
		checkLevelUp();
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::F7))
	{
		UnlockUltimate();
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::F8))
	{
		_stat.attack += 9999;
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::F11))
	{
		DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
		if (scene == nullptr)
			return;

		int stageLevel = scene->GetStageLevel();
		scene->_killsThisStage = scene->_killsRequired;
	}*/

	if (_queuedSkill)
	{
		if (DashForUseSkill()) // 대시 완료되면
		{
			// 스킬사용
			SetWeaponType(_queuedWeapon);
			SetState(ObjectState::Skill);
			_queuedSkill = false; // 버퍼 제거
		}
		return;
	}
}

void Player::Render(HDC hdc)
{
	Super::Render(hdc);

}

bool Player::DashForUseSkill()
{	
	if (_state != ObjectState::Move)
		return true; 

	Vec2 diff = _destPos - _pos;
	float remain = diff.Length();

	// 남은 거리가 충분히 가까우면 그냥 도착 처리
	if (remain <= 5.f)
	{
		_pos = _destPos;
		return true;
	}

	// 남은 거리에 비례해 빠르게 대시
	float dashSpeed = remain * 10.f;
	float dt = GET_SINGLE(TimeManager)->GetDeltaTime();

	diff.Normalize();
	_pos += diff * dashSpeed * dt;

	// 아직 도착하지 않았다면 false
	if ((_destPos - _pos).Length() > 5.f)
		return false;

	// 거의 도착했으면 위치를 고정
	_pos = _destPos;
	return true;
}

void Player::PlayFootstepSound()
{
	if (_footstepBuffer == nullptr)
	{
		_footstepBuffer = GET_SINGLE(SoundManager)
			->PlayDuplicate(L"SND_Footstep_grass", -1500, true);
	}
}

void Player::StopFootstepSound(bool reset)
{
	if (_footstepBuffer)
	{
		_footstepBuffer->Stop();
		_footstepBuffer->SetCurrentPosition(0); // reset 여부와 상관없이 0

		_footstepBuffer->Release();
		_footstepBuffer = nullptr;
	}
}

void Player::checkSkillUnlock()
{
	for (int i = 0; i < SKILL_MAX; i++)
	{
		if (_skillUnlocked[i] == false &&
			_stat.level >= _skillUnlockLevel[i])
		{
			_skillUnlocked[i] = true;

			if (i == SKILL_MANA_RESONANCE)
			{
				_stat.mpRegenRate *= 3.f;   // 마나 공명 : Mp 회복률 3배
			}
			else if (i == SKILL_VITAL_RESONANCE)
			{
				_stat.hpRegenRate *= 3.f;   // 활력 공명 : Hp 회복률 3배
			}

			// UI 메시지 출력
			ShowUnlockMessage((SkillType)i);
		}
	}
}

void Player::ShowUnlockMessage(SkillType skill)
{
	wstring text;
	vector<wstring> messages;

	switch (skill)
	{
	case SKILL_WAVE:				text = L"새로운 스킬 해금 / Q : [파동]"; break;
	case SKILL_FIREBALL:			text = L"새로운 스킬 해금 / W : [파이어볼]"; break;
	case SKILL_CHAINLIGHTNING:      text = L"새로운 스킬 해금 / E : [체인 라이트닝]"; break;
	case SKILL_BLACKHOLE:			text = L"새로운 스킬 해금 / R : [공간연산식 - 중첩 균열장]"; break;
	case SKILL_ULTIMATE:			text = L"잊혀진 비전 개방 / V : 《원로기사단식 - 공적(空斫)창격》"; break;
	case SKILL_MANA_RESONANCE:		text = L"패시브 해금 / [마나 공명] 마나회복량이 대폭 증가합니다."; break;
	case SKILL_VITAL_RESONANCE:		text = L"패시브 해금 / [활력 공명] 체력회복량이 대폭 증가합니다."; break;
	}

	messages.push_back(text);

	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene == nullptr)
		return;

	scene->ShowMessage(messages);
}

void Player::UnlockUltimate()
{
	if (!_skillUnlocked[SKILL_ULTIMATE])
	{
		_skillUnlocked[SKILL_ULTIMATE] = true;
		//ShowUnlockMessage(SKILL_ULTIMATE);
	}
}

void Player::ShowLevelUpMessage(int newLevel)
{
	vector<wstring> messages;

	wstring msg = std::format(L"레벨 업! Lv.{}", newLevel);
	messages.push_back(msg);

	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene)
		scene->ShowMessage(messages);
}

void Player::ResetMapDebuff()
{
	_stat.speed = _baseSpeed;
	_stat.maxMp = _baseMaxMp;
	_stat.hpRegenRate = _basePlayerHpRegenRate;

	// maxMp 변경 시 mp도 보정
	if (_stat.mp > _stat.maxMp)
		_stat.mp = _stat.maxMp;
}

void Player::IncreaseMaxMp(float amount)
{
	_baseMaxMp += amount;    // 디버프 이전의 기본 MP 증가
	//_stat.maxMp += amount;   // 현재 MP 최대치도 증가

	// 현재 MP가 넘치지 않게 클램프
	if (_stat.mp > _stat.maxMp)
		_stat.mp = _stat.maxMp;
}

void Player::TickIdle()
{
	DevScene* dev = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (dev && dev->IsMessageActive())
	{
		StopFootstepSound(true);
		_footstepTimer = 0.f;
		return;
	}

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_footstepTimer -= deltaTime;
	if (_footstepTimer <= 0.f)
	{
		StopFootstepSound();
	}
	
	_keyPressed = true;
	Vec2Int deltaXY[4] = { {0, -1}, {0, 1}, {-1, 0}, {1, 0} };

	if (GET_SINGLE(InputManager)->GetButton(KeyType::Up))
	{
		SetDir(DIR_UP);

		Vec2Int nextPos = _cellPos + deltaXY[_dir];
		if (CanGo(nextPos))
		{
			SetCellPos(nextPos);
			SetState(ObjectState::Move);
		}
	}
	else if (GET_SINGLE(InputManager)->GetButton(KeyType::Down))
	{
		SetDir(DIR_DOWN);

		Vec2Int nextPos = _cellPos + deltaXY[_dir];
		if (CanGo(nextPos))
		{
			SetCellPos(nextPos);
			SetState(ObjectState::Move);
		}
	}
	else if (GET_SINGLE(InputManager)->GetButton(KeyType::Left))
	{
		SetDir(DIR_LEFT);
		Vec2Int nextPos = _cellPos + deltaXY[_dir];
		if (CanGo(nextPos))
		{
			SetCellPos(nextPos);
			SetState(ObjectState::Move);
		}
	}
	else if (GET_SINGLE(InputManager)->GetButton(KeyType::Right))
	{
		SetDir(DIR_RIGHT);
		Vec2Int nextPos = _cellPos + deltaXY[_dir];
		if (CanGo(nextPos))
		{
			SetCellPos(nextPos);
			SetState(ObjectState::Move);
		}
	}	
	else
	{
		_keyPressed = false;
		if (_state == ObjectState::Idle)
			UpdateAnimation();
	}

}

void Player::TickMove()
{	
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	
	// 메세지가 뜰 경우 Idle로 변경
	DevScene* dev = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (dev && dev->IsMessageActive())
	{
		StopFootstepSound(true);
		SetState(ObjectState::Idle);
		return;
	}

	_footstepTimer = 0.15f;

	if (!dev->IsMessageActive() && _footstepBuffer == nullptr)
	{
		_footstepBuffer = GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_Footstep_grass", -1500, true);
	}

	// Player가 데미지 등으로 Idle이 된 경우 즉시 이동 종료
	if (_state != ObjectState::Move)
	{
		_destPos = _pos;
		return;
	}	

	// 이동중 방향전환
	if (GET_SINGLE(InputManager)->GetButton(KeyType::Up))
		SetDir(DIR_UP);
	else if (GET_SINGLE(InputManager)->GetButton(KeyType::Down))
		SetDir(DIR_DOWN);
	else if (GET_SINGLE(InputManager)->GetButton(KeyType::Left))
		SetDir(DIR_LEFT);
	else if (GET_SINGLE(InputManager)->GetButton(KeyType::Right))
		SetDir(DIR_RIGHT);

	Vec2 dir = (_destPos - _pos);
	float dist = dir.Length();

	// 이번 프레임에 이동할 거리
	float moveDist = _stat.speed * deltaTime;

	if (dist <= moveDist)
	{
		// 목적지를 지나치지 않게하기
		_pos = _destPos;		
		SetState(ObjectState::Idle);
	}
	else
	{
		dir.Normalize();
		_pos += dir * moveDist;
	}
}

void Player::TickSkill()
{
	StopFootstepSound();

	if (_flipbook == nullptr)
		return;
		
	if (IsAnimationEnded())
	{
		DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
		if (scene == nullptr)
			return;

		if (_weaponType == WeaponType::Sword)
		{
			Creature* creature = scene->GetCreatureAt(GetFrontCellPos());
			if (creature)
			{
				scene->SpawnObject<HitEffect>(GetFrontCellPos());

				bool critical = false;
				float damage = CalculatedDamage(_stat.attack, critical);
				creature->OnDamaged(this, damage, critical); // 플레이어 공격력만큼 데미지
			}
		}
		else if (_weaponType == WeaponType::Bow)
		{
			Arrow* arrow = scene->SpawnObject<Arrow>(_cellPos);
			arrow->SetOwner(this);
			arrow->SetDir(_dir);			
		}
		else if (_weaponType == WeaponType::Staff)
		{
			switch (_queuedMagic)
			{
			case 1: // 파동
			{
				const float cost = 10.f;

				// 1) 마나가 충분한지 다시 확인
				if (_stat.mp < cost)
				{
					// 마나가 부족하면 스킬 발동 불가 : Idle로 종료
					SetState(ObjectState::Idle);
					return;
				}

				// 2) 마나 차감
				_stat.mp -= cost;
				if (_stat.mp < 0)
					_stat.mp = 0;   // 안전장치

				Wave* wave = new Wave();
				wave->SetOwner(this);
				wave->BeginPlay();    // 중심 설정

				GET_SINGLE(SceneManager)->GetCurrentScene()->AddActor(wave);
				break;
			}
			case 2: // 파이어볼
			{
				const float cost = 20.f;

				// 1) 마나가 충분한지 다시 확인
				if (_stat.mp < cost)
				{
					// 마나가 부족하면 스킬 발동 불가 : Idle로 종료
					SetState(ObjectState::Idle);
					return;
				}

				// 2) 마나 차감
				_stat.mp -= cost;
				if (_stat.mp < 0)
					_stat.mp = 0;   // 안전장치
				FireBall* fireBall = scene->SpawnObject<FireBall>(_cellPos);
				fireBall->SetOwner(this);
				fireBall->SetDir(_dir);
				break;
			}

			case 3: // 체인 라이트닝
			{
				const float cost = 30.f;

				// 1) 마나가 충분한지 다시 확인
				if (_stat.mp < cost)
				{
					// 마나가 부족하면 스킬 발동 불가 : Idle로 종료
					SetState(ObjectState::Idle);
					return;
				}

				// 2) 마나 차감
				_stat.mp -= cost;
				if (_stat.mp < 0)
					_stat.mp = 0;   // 안전장치

				ChainLightning* lightning = new ChainLightning();
				lightning->SetOwner(this);				
				lightning->BeginPlay();

				GET_SINGLE(SceneManager)->GetCurrentScene()->AddActor(lightning);
				break;
			}
			case 4: // 차원균열
			{
				const float cost = 150.f;

				// 1) 마나가 충분한지 다시 확인
				if (_stat.mp < cost)
				{
					// 마나가 부족하면 스킬 발동 불가 : Idle로 종료
					SetState(ObjectState::Idle);
					return;
				}

				// 2) 마나 차감
				_stat.mp -= cost;
				if (_stat.mp < 0)
					_stat.mp = 0;   // 안전장치

				Vec2Int forward;
				switch (_dir)
				{
				case DIR_UP:    forward = Vec2Int(0, -1); break;
				case DIR_DOWN:  forward = Vec2Int(0, 1); break;
				case DIR_LEFT:  forward = Vec2Int(-1, 0); break;
				case DIR_RIGHT: forward = Vec2Int(1, 0); break;
				}

				// 정면 4칸 앞에 차원균열 생성
				Vec2Int spawnCell = GetCellPos() + forward * 4;

				BlackHole* blackHole = scene->SpawnObject<BlackHole>(spawnCell);
				blackHole->SetCellPos(spawnCell, true);
				blackHole->SetDir(_dir);
				blackHole->SetOwner(this);

				break;
			}
			case 5: // 결전기
			{
				const float cost = 500.f;

				// 1) 마나가 충분한지 다시 확인
				if (_stat.mp < cost)
				{
					// 마나가 부족하면 스킬 발동 불가 : Idle로 종료
					SetState(ObjectState::Idle);
					return;
				}

				// 2) 마나 차감
				_stat.mp -= cost;
				if (_stat.mp < 0)
					_stat.mp = 0;   // 안전장치

				Immortal(2.0f);

				DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
				if (scene == nullptr)
					return;

				// 포스트 이펙트 활성화
				scene->EnablePostEffect(true);

				Vec2Int cell = GetCellPos();
				Vec2 world = GetPos();

				// 컷씬
				auto* cut = new HolySpearCutscene();
				cut->SetOwner(this);
				cut->SetPos(world);
				cut->BeginPlay();
				scene->AddActor(cut);

				// 창
				auto* spear = new HolySpear();
				spear->SetOwner(this);
				spear->SetDir(_dir);

				// 창 시작 지점 = 플레이어 앞 1칸
				Vec2Int frontCell = GetFrontCellPos();
				Vec2 frontWorld = scene->ConvertPos(frontCell);
				spear->SetPos(frontWorld);

				spear->BeginPlay();
				scene->AddActor(spear);

				break;
			}
			}
		}
		SetState(ObjectState::Idle);
	}
}

void Player::UpdateAnimation()
{
	switch (_state)
	{
	case ObjectState::Idle:
		if (_keyPressed)
			SetFlipbook(_flipbookMove[_dir]);
		else
			SetFlipbook(_flipbookIdle[_dir]);
		break;
	case ObjectState::Move:
		SetFlipbook(_flipbookMove[_dir]);
		break;
	case ObjectState::Skill:
		if (_weaponType == WeaponType::Sword)
			SetFlipbook(_flipbookAttack[_dir]);
		else if (_weaponType == WeaponType::Bow)
			SetFlipbook(_flipbookBow[_dir]);
		else
			SetFlipbook(_flipbookStaff[_dir]);
		break;
	}
}

void Player::Teleport()
{
	for (int i = 10; i > 0; i--)
	{
		Vec2Int destPos;
		switch(GetDir())
		{
		case 0:
			destPos = GetCellPos() + Vec2Int(0, -1 * i);
			break;
		case 1:
			destPos = GetCellPos() + Vec2Int(0, 1 * i);
			break;
		case 2:
			destPos = GetCellPos() + Vec2Int(-1 * i, 0);
			break;
		case 3:
			destPos = GetCellPos() + Vec2Int(1 * i, 0);
			break;
		}
		
		if (!CanGo(destPos))
			continue;		

		GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_Teleport", -2000);

		SetCellPos(destPos, true);
		DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
		if (scene)
		{
			scene->SpawnObject<TeleportEffect>(destPos);
		}

		return;
	}
}

void Player::OnDamaged(Creature* attacker, float Attackerdamage, bool IsCritical, bool ignoreDef)
{
	if (_isImmortal)
		return;

	Creature::OnDamaged(attacker, Attackerdamage, IsCritical, ignoreDef);

	// 공격 중이면 Idle 강제 변경 금지
	if (_state == ObjectState::Skill)
		return;

	// 이동 중일 때만 멈춤
	if (_state == ObjectState::Move)
	{
		SetState(ObjectState::Idle);
		_destPos = _pos;
	}

	_keyPressed = false;
}

//float Player::CalculatedDamage(float baseDamage, bool& isCritical)
//{
//	isCritical = false;
//
//	// 크리티컬 확률 = Creature::_criticalChance 사용
//	float roll = (float)(rand() % 10000) / 10000.f;
//
//	if (roll < _criticalChance)
//	{
//		isCritical = true;
//		return baseDamage * _criticalMultiplier;
//	}
//
//	return baseDamage;
//}

void Player::Immortal(float time)
{
	_immortalTime = time;
	_isImmortal = true;
}

void Player::checkLevelUp()
{
	ResetMapDebuff();

	// 레벨 제한 걸려있는지 체크
	if (!GET_SINGLE(SceneManager)->IsLevelLimitUnlocked)
	{
		if (_stat.level >= 20)
		{
			_stat.level = 20;
			_stat.exp = 0; // 더 이상 경험치 축적 불가

			// 메시지 1회 출력			
			if (!GET_SINGLE(SceneManager)->HasShownLevel20LimitMessage)
			{
				GET_SINGLE(SceneManager)->HasShownLevel20LimitMessage = true;

				DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
				if (scene)
				{
					scene->ShowMessage({ L"최대 레벨에 도달했습니다." });
				}
			}
			return;
		}
	}

	// 이번 레벨에 필요한 경험치
	float needed = _stat.RemainExp;

	// 경험치가 충분하면 레벨업
	while (_stat.exp >= needed)
	{
		_stat.exp -= needed;  // 초과 경험치는 다음 레벨에 사용
		_stat.level++;

		ShowLevelUpMessage(_stat.level);

		// 레벨업 전 스탯 저장
		float oldHp = _stat.maxHp;
		float oldMp = _stat.maxMp;
		float oldAttack = _stat.attack;
		float oldDef = _stat.defence;
		float oldSpeed = _stat.speed;

		// 구간별 경험치 요구량 설정
		if (_stat.level <= 7)
		{
			_stat.RemainExp = 60 + (float)((_stat.level - 1) * 55);
		}
		else if (_stat.level <= 14)
		{
			_stat.RemainExp = 480 + (float)((_stat.level - 7) * 120);
		}
		else if (_stat.level <= 20)
		{
			_stat.RemainExp = 1600 + (float)((_stat.level - 14) * 640);
		}
		else
		{			
			_stat.RemainExp = 10000 + (float)((_stat.level - 20) * 1000);
		}

		// 새 스탯 증가
		if (_stat.level <= 7)
		{
			_stat.maxHp += 55;
			_stat.maxMp += 30;
			_stat.attack += 3.5f;
			_stat.speed += 7.5f;
			_stat.defence = 5 + (_stat.level * 0.75f);
		}
		else if (_stat.level <= 14)
		{
			_stat.maxHp += 45;
			_stat.maxMp += 22;
			_stat.attack += 2.2f;
			_stat.speed += 7.5f;
			_stat.defence = 5 + (_stat.level * 0.75f);
		}
		else if (_stat.level <= 20)
		{
			_stat.maxHp += 35;
			_stat.maxMp += 15;
			_stat.attack += 1.5f;
			_stat.speed += 7.5f;
			_stat.defence = 5 + (_stat.level * 0.75f);
		}
		else
		{			
			_stat.maxHp += 150;
			_stat.maxMp += 80;
			_stat.attack += 4.5f;
			_stat.speed += 2.0f;
			_stat.defence = 5 + (_stat.level * 0.75f);
		}
		 
		// 레벨업시 base 스탯값들 초기화
		_baseMaxMp = _stat.maxMp;
		_basePlayerHpRegenRate = _stat.hpRegenRate;
		_baseSpeed = _stat.speed;

		// 레벨업 시 풀 회복
		_stat.hp = _stat.maxHp;
		_stat.mp = _stat.maxMp;

		// 메세지 추가 부분
		vector<wstring> statMsg;

		auto add = [&](const wstring& label, float before, float after)
			{
				float diff = after - before;
				if (diff > 0)
				{
					float rounded = round(diff * 100.0f) / 100.0f;

					statMsg.push_back(std::format(L"{} +{}", label, rounded));
				}
			};

		add(L"최대 HP", oldHp, _stat.maxHp);
		add(L"최대 MP", oldMp, _stat.maxMp);
		add(L"공격력", oldAttack, _stat.attack);
		add(L"방어력", oldDef, _stat.defence);
		add(L"이동 속도", oldSpeed, _stat.speed);

		if (!statMsg.empty())
		{
			wstring combined;
			for (size_t i = 0; i < statMsg.size(); i++)
			{
				combined += statMsg[i];
				if (i + 1 < statMsg.size())
					combined += L" / ";
			}

			// 최종 메시지 구성
			vector<wstring> finalMsg;
			finalMsg.push_back(L"[스탯 상승]  " + combined);

			DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
			if (scene)
				scene->ShowMessage(finalMsg, 0.02f);
		}

		// 다음 레벨 요구량 갱신
		needed = _stat.RemainExp;
	}
}

// 개발자 키 설정
void Player::DevSetLevel(int newLevel)
{
	// 메시지 큐 즉시 삭제
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene)
		scene->ClearAllMessages();

	if (newLevel < 1)
		newLevel = 1;

	// ===== 레벨 1 기준 스탯 초기화 =====
	_stat.level = 1;

	_stat.maxHp = 100;
	_stat.maxMp = 100;
	_stat.attack = 10;
	_stat.defence = 5;
	_stat.speed = 300.f;

	// ===== 레벨업 시뮬레이션 =====
	for (int lv = 2; lv <= newLevel; lv++)
	{
		// HP 증가
		if (lv <= 7)           _stat.maxHp += 55;
		else if (lv <= 14)     _stat.maxHp += 45;
		else if (lv <= 20)     _stat.maxHp += 35;
		else                   _stat.maxHp += 105;     // 21+

		// MP 증가
		if (lv <= 7)           _stat.maxMp += 30;
		else if (lv <= 14)     _stat.maxMp += 22;
		else if (lv <= 20)     _stat.maxMp += 15;
		else                   _stat.maxMp += 45;      // 21+

		// 공격력 증가
		if (lv <= 7)           _stat.attack += 3.5f;
		else if (lv <= 14)     _stat.attack += 2.2f;
		else if (lv <= 20)     _stat.attack += 1.5f;
		else                   _stat.attack += 4.5f;   // 21+

		// 속도 증가
		if (lv <= 20)          _stat.speed += 7.5f;
		else                   _stat.speed += 2.0f;    // 21+

		// 방어력 증가 (모든 구간 동일)
		_stat.defence = 5 + (lv * 0.75f);
	}

	// 레벨 확정
	_stat.level = newLevel;

	// 체력/마나 풀 회복
	_stat.hp = _stat.maxHp;
	_stat.mp = _stat.maxMp;

	// 스킬 자동 해금
	for (int i = 0; i < SKILL_MAX; i++)
	{
		_skillUnlocked[i] = (newLevel >= _skillUnlockLevel[i]);
	}

	// checkLevelUp()에서 다시 덮어쓰지 않도록
	_stat.exp = 0;
	_stat.RemainExp = FLT_MAX;
	
	// 베이스값 갱신
	_baseMaxMp = _stat.maxMp;
	_baseSpeed = _stat.speed;
	_basePlayerHpRegenRate = _stat.hpRegenRate;
}
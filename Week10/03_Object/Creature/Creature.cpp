#include "pch.h"
#include "Creature.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "SoundManager.h"
#include "Flipbook.h"
#include "CameraComponent.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "Player.h"
#include "DamageText.h"
#include "StatPotion.h"
#include "BossSnake.h"
#include "BossOctopus.h"
#include "Sound.h"

Creature::Creature()
{

}

Creature::~Creature()
{

}

void Creature::BeginPlay()
{
	Super::BeginPlay();
}

void Creature::Tick()
{
	DevScene* dev = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (dev && dev->IsMessageActive())
		return;

	Super::Tick();	
}

void Creature::Render(HDC hdc)
{
	Super::Render(hdc);

	// 체력바 안 보이면 종료
	if (_showHpBar == false)
		return;

	Stat& stat = _stat;
	if (stat.maxHp <= 0)
		return;

	// 카메라 기준 위치 보정
	Vec2 camera = GET_SINGLE(SceneManager)->GetCameraPos();
	int headX = (int)(_pos.x - (camera.x - GWinSizeX / 2));
	int headY = (int)(_pos.y - (camera.y - GWinSizeY / 2)) - 50;

	bool isPlayer = (dynamic_cast<Player*>(this) != nullptr);

	if (!isPlayer)
	{
		
		//  몬스터 : HP바만 출력		
		float hpRatio = (float)stat.hp / stat.maxHp;

		int barW = _hpBarWidth;
		int barH = _hpBarHeight;

		int x = headX - barW / 2;
		int y = headY;

		// 배경
		HBRUSH bg = CreateSolidBrush(RGB(50, 50, 50));
		RECT bgRc = { x, y, x + barW, y + barH };
		FillRect(hdc, &bgRc, bg);
		DeleteObject(bg);

		// HP 채우기
		HBRUSH hpBrush = CreateSolidBrush(RGB(255, 80, 80));
		RECT hpRc = { x, y, x + (int)(barW * hpRatio), y + barH };
		FillRect(hdc, &hpRc, hpBrush);
		DeleteObject(hpBrush);

		// 테두리
		HPEN pen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
		HPEN oldPen = (HPEN)SelectObject(hdc, pen);
		HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
		Rectangle(hdc, x, y, x + barW, y + barH);
		SelectObject(hdc, oldBrush);
		SelectObject(hdc, oldPen);
		DeleteObject(pen);

		return;
	}

	// 플레이어
	int fullWidth = _hpBarWidth + 10;	// 50
	int hpHeight = _hpBarHeight + 2;	// 8
	int mpHeight = 5;
	int expHeight = 5;

	int hpY = headY;
	int mpY = hpY + hpHeight + 2;
	int expY = mpY + mpHeight + 2;

	float hpRatio = (float)stat.hp / stat.maxHp;
	float mpRatio = (float)stat.mp / stat.maxMp;
	float expRatio = (float)stat.exp / stat.RemainExp;

	// 공통 테두리 펜
	HPEN borderPen = CreatePen(PS_SOLID, 1, RGB(0, 0, 0));
	HPEN oldPen = (HPEN)SelectObject(hdc, borderPen);
	HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));


	// ---------- HP 바 ----------
	{
		int x = headX - fullWidth / 2;
		int y1 = hpY;
		int y2 = hpY + hpHeight;

		// 배경
		HBRUSH bg = CreateSolidBrush(RGB(40, 40, 40));
		RECT rc = { x, y1, x + fullWidth, y2 };
		FillRect(hdc, &rc, bg);
		DeleteObject(bg);

		// HP 채우기
		HBRUSH fill = CreateSolidBrush(RGB(80, 255, 80));
		RECT rcFill = { x, y1, x + (int)(fullWidth * hpRatio), y2 };
		FillRect(hdc, &rcFill, fill);
		DeleteObject(fill);

		// 테두리
		Rectangle(hdc, x, y1, x + fullWidth, y2);
	}


	// ---------- MP 바 ----------
	{
		int x = headX - fullWidth / 2;
		int y1 = mpY;
		int y2 = mpY + mpHeight;

		HBRUSH bg = CreateSolidBrush(RGB(40, 40, 40));
		RECT rc = { x, y1, x + fullWidth, y2 };
		FillRect(hdc, &rc, bg);
		DeleteObject(bg);

		HBRUSH fill = CreateSolidBrush(RGB(120, 170, 255));
		RECT rcFill = { x, y1, x + (int)(fullWidth * mpRatio), y2 };
		FillRect(hdc, &rcFill, fill);
		DeleteObject(fill);

		// 테두리
		Rectangle(hdc, x, y1, x + fullWidth, y2);
	}


	// ---------- EXP 바 ----------
	{
		int x = headX - fullWidth / 2;
		int y1 = expY;
		int y2 = expY + expHeight;

		HBRUSH bg = CreateSolidBrush(RGB(40, 40, 40));
		RECT rc = { x, y1, x + fullWidth, y2 };
		FillRect(hdc, &rc, bg);
		DeleteObject(bg);

		HBRUSH fill = CreateSolidBrush(RGB(255, 220, 40));
		RECT rcFill = { x, y1, x + (int)(fullWidth * expRatio), y2 };
		FillRect(hdc, &rcFill, fill);
		DeleteObject(fill);

		// 테두리
		Rectangle(hdc, x, y1, x + fullWidth, y2);
	}

	// 텔레포트 쿨타임 표시
	Player* player = dynamic_cast<Player*>(this);
	if (player)
	{
		float cooldown = player->GetTeleportCooldown();
		if (cooldown > 0.f)
		{
			// 소수점 1자리 표시
			wstring txt = std::format(L"{:.1f}", cooldown);

			// 텍스트 위치
			int textX = headX - 10;
			int textY = hpY - 20;

			// ===== 굵은 폰트 =====
			HFONT hFont = CreateFontW(
				20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
				HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
				CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS,
				L"맑은 고딕");

			HFONT oldFont = (HFONT)SelectObject(hdc, hFont);

			SetBkMode(hdc, TRANSPARENT);

			// ===== 아웃라인 효과 =====
			SetTextColor(hdc, RGB(0, 0, 0));
			TextOutW(hdc, textX - 1, textY, txt.c_str(), (int)txt.length());
			TextOutW(hdc, textX + 1, textY, txt.c_str(), (int)txt.length());
			TextOutW(hdc, textX, textY - 1, txt.c_str(), (int)txt.length());
			TextOutW(hdc, textX, textY + 1, txt.c_str(), (int)txt.length());

			// ===== 본문 =====
			SetTextColor(hdc, RGB(80, 120, 255));
			TextOutW(hdc, textX, textY, txt.c_str(), (int)txt.length());

			SelectObject(hdc, oldFont);
			DeleteObject(hFont);
		}
	}

	// 펜, 브러시 복귀
	SelectObject(hdc, oldBrush);
	SelectObject(hdc, oldPen);
	DeleteObject(borderPen);

}

bool Creature::CanGo(Vec2Int cellPos)
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (!scene)
		return false;

	int w = GetWidth();
	int h = GetHeight();

	// Creature 크기만큼 모두 검사
	for (int y = 0; y < h; y++)
		for (int x = 0; x < w; x++)
		{
			Vec2Int check = cellPos + Vec2Int{ x, y };

			// 1) 벽 검사
			if (!scene->CanGo(check))
				return false;

			// 2) 생명체 충돌 검사
			Creature* c = scene->GetCreatureAt(check);
			if (c != nullptr && c != this)
				return false;
		}

	return true;
}

void Creature::OnDamaged(Creature* attacker, float Attackerdamage, bool IsCritical, bool ignoreDef)
{
	// 몬스터들끼리는 데미지 무시	
	if (dynamic_cast<Player*>(attacker) == nullptr && dynamic_cast<Player*>(this) == nullptr)	
		return;

	// 플레이어가 무적이면 무시
	Player* player = dynamic_cast<Player*>(this);
	if (player && player->IsImmortal())
		return;

	if (attacker == nullptr)
		return;

	if (_isDead)
		return;

	Stat& attackerStat = attacker->GetStat();
	Stat& stat = GetStat();

	float damage = Attackerdamage;

	if (!ignoreDef)
		damage -= stat.defence;

	if (damage <= 0)
		damage = 1.f;
	
	//Sound* Hit_sound = GET_SINGLE(ResourceManager)->GetSound(L"SND_Hit");
	//Hit_sound->SetVolume(-2000);
	//Hit_sound->Play();

	GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_Hit", -2500);

	// 데미지 머리위 표시
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	if (scene)
	{
		// 보스에게 맞으면 슬로우 모션
		if (dynamic_cast<Player*>(this) &&  (dynamic_cast<BossSnake*>(attacker) || dynamic_cast<BossOctopus*>(attacker)))
			scene->SlowMotion(0.2f, 0.5f);

		Vec2 pos = _pos;
		pos.y -= 50;	// 머리 위

		// 소수점 한자리까지 표시되도록 변경
		wstring dmgText = std::format(L"{:.1f}", damage);

		DamageText* txt = new DamageText(dmgText);

		if (IsCritical)
		{
			txt->SetColor(RGB(0, 170, 170));	// 크리티컬시
			txt->SetShrinkFont(70, 36);
		}
		else
		{
			txt->SetColor(RGB(255, 50, 50));   // 일반 데미지(빨강)
		}

		// 플레이어면
		if (dynamic_cast<Player*>(this))
		{
			if (IsCritical)
			{
				txt->SetColor(RGB(255, 80, 255));
				txt->SetShrinkFont(70, 36);
			}
			else
			{
				txt->SetColor(RGB(180, 0, 255));
			}
		}

		txt->SetLayer(LAYER_EFFECT);
		txt->SetPos(pos);
		
		scene->AddActor(txt);
		txt->BeginPlay();
	}	

	stat.hp = max(0, stat.hp - damage);

	if (stat.hp == 0)
	{
		_isDead = true;

		Player* player = dynamic_cast<Player*>(this);
		Monster* monster = dynamic_cast<Monster*>(this);

		if (player != nullptr)
		{
			// 플레이어 사망
			//MessageBox(nullptr, L"사망했습니다.", L"GAME OVER", MB_OK);

			//GET_SINGLE(SceneManager)->RequestSceneChange(SceneType::MainMenu);
		}
		else
		{
			DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());

			//몬스터의 경험치 플레이어에게 추가
			attacker->GetStat().exp += this->GetStat().exp;
			
			// 몬스터 사망시 _statPotionProb 확률로 스탯 포션 등장
			if (monster->_statPotionProb > (float)rand() / RAND_MAX)
			{
				scene->SpawnObject<StatPotion>(monster->GetCellPos());
			}
			
			// 몬스터 제거신호를 devscene으로 보냄
			if (scene)
				scene->OnMonsterKilled(this);

			// 몬스터 제거			
			if (scene)			
				scene->RemoveActor(this);
		}
	}
}

float Creature::CalculatedDamage(float baseDamage, bool& isCritical)
{
	isCritical = false;

	// 크리티컬 판정
	float roll = (float)(rand() % 10000) / 10000.f; // 0.0000 ~ 0.9999

	if (roll < _stat.critical)
	{
		isCritical = true;
		return baseDamage * _stat.criticalMultiplier;
	}

	return baseDamage;
}

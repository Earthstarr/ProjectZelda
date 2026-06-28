#include "pch.h"
#include "DevScene.h"
#include "Utils.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "SceneManager.h"
#include "Texture.h"
#include "Sprite.h"
#include "Actor.h"
#include "SpriteActor.h"
#include "Player.h"
#include "Flipbook.h"
#include "CollisionManager.h"
#include "UI.h"
#include "Button.h"
#include "TestPanel.h"
#include "TilemapActor.h"
#include "Tilemap.h"
#include "SoundManager.h"
#include "Sound.h"

#include "Monster.h"
#include "Snake.h"
#include "Orc.h"
#include "RedSnake.h"
#include "FireOrc.h"
#include "BossSnake.h"
#include "BossOctopus.h"

#include "StatusUI.h"
#include "StatPotion.h"
#include "MessageUI.h"
#include "HolySpear.h"
#include "HolySpearAftershock.h"
#include "InfoUI.h"
#include "PlayerSkillData.h"

#include <fstream>

DevScene::DevScene()
{
	_messageActive = false;
	_waitFirstFrameMessage = false;

	_waitMessageBeforeEnd = false;
	_pendingGameEnd = false;

	_waitOneFrameMap = false;

	_pendingBossMessage = false;
	_waitOneFrameBoss = false;

	_pendingClearMonsters = false;
	_infoOpen = false;
	_postEffectActive = false;
}

DevScene::~DevScene()
{
	for (int i = 0; i < LAYER_MAXCOUNT; i++)
	{
		for (Actor* actor : _actors[i])
			delete actor;
		_actors[i].clear();
	}
}

void DevScene::Init()
{
	// 맵
	GET_SINGLE(ResourceManager)->LoadTexture(L"Stage01", L"Sprite\\Map\\Stage01.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Stage02", L"Sprite\\Map\\BasicMap.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"StageFire", L"Sprite\\Map\\MapFire.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"StageIce", L"Sprite\\Map\\MapIce.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"StagePoison", L"Sprite\\Map\\MapPoison.bmp");

	GET_SINGLE(ResourceManager)->LoadTexture(L"Tile", L"Sprite\\Map\\Tile.bmp", RGB(128, 128, 128));

	// 아이템
	GET_SINGLE(ResourceManager)->LoadTexture(L"Sword", L"Sprite\\Item\\Sword.bmp");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Arrow", L"Sprite\\Item\\Arrow.bmp", RGB(128, 128, 128));

	// 플레이어
	GET_SINGLE(ResourceManager)->LoadTexture(L"PlayerDown", L"Sprite\\Player\\PlayerDown.bmp", RGB(128, 128, 128));
	GET_SINGLE(ResourceManager)->LoadTexture(L"PlayerUp", L"Sprite\\Player\\PlayerUp.bmp", RGB(128, 128, 128));
	GET_SINGLE(ResourceManager)->LoadTexture(L"PlayerLeft", L"Sprite\\Player\\PlayerLeft.bmp", RGB(128, 128, 128));
	GET_SINGLE(ResourceManager)->LoadTexture(L"PlayerRight", L"Sprite\\Player\\PlayerRight.bmp", RGB(128, 128, 128));

	//몬스터
	GET_SINGLE(ResourceManager)->LoadTexture(L"Snake", L"Sprite\\Monster\\Snake.bmp", RGB(128, 128, 128));
	GET_SINGLE(ResourceManager)->LoadTexture(L"Orc", L"Sprite\\Monster\\Orc.bmp", RGB(128, 128, 128));
	GET_SINGLE(ResourceManager)->LoadTexture(L"BossSnake", L"Sprite\\Monster\\BossSnake.bmp", RGB(128, 128, 128));
	GET_SINGLE(ResourceManager)->LoadTexture(L"BossOctopus", L"Sprite\\Monster\\BossOctopus.bmp", RGB(128, 128, 128));

	// 이펙트
	GET_SINGLE(ResourceManager)->LoadTexture(L"Hit", L"Sprite\\Effect\\Hit.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"BlackHole", L"Sprite\\Effect\\BlackHole.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"Spell", L"Sprite\\Effect\\Spell.bmp", RGB(0, 0, 0));
	
	// 스킬
	GET_SINGLE(ResourceManager)->LoadTexture(L"FireBallRight", L"Sprite\\Projectile\\FireBallRight.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"FireBallDown", L"Sprite\\Projectile\\FireBallDown.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"FireBallUp", L"Sprite\\Projectile\\FireBallUp.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"FireBallLeft", L"Sprite\\Projectile\\FireBallLeft.bmp", RGB(0, 0, 0));

	GET_SINGLE(ResourceManager)->LoadTexture(L"FireBallBlueRight", L"Sprite\\Projectile\\FireBallBlueRight.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"FireBallBlueDown", L"Sprite\\Projectile\\FireBallBlueDown.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"FireBallBlueUp", L"Sprite\\Projectile\\FireBallBlueUp.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"FireBallBlueLeft", L"Sprite\\Projectile\\FireBallBlueLeft.bmp", RGB(0, 0, 0));

	GET_SINGLE(ResourceManager)->LoadTexture(L"HolySpearRight", L"Sprite\\Projectile\\HolySpearRight.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"HolySpearDown", L"Sprite\\Projectile\\HolySpearDown.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"HolySpearLeft", L"Sprite\\Projectile\\HolySpearLeft.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"HolySpearUp", L"Sprite\\Projectile\\HolySpearUp.bmp", RGB(0, 0, 0));

	GET_SINGLE(ResourceManager)->LoadTexture(L"Potions", L"Sprite\\Item\\Potions.bmp", RGB(255, 255, 255));


	GET_SINGLE(ResourceManager)->CreateSprite(L"Stage01", GET_SINGLE(ResourceManager)->GetTexture(L"Stage01"));
	GET_SINGLE(ResourceManager)->CreateSprite(L"Stage02", GET_SINGLE(ResourceManager)->GetTexture(L"Stage02"));
	GET_SINGLE(ResourceManager)->CreateSprite(L"StageFire", GET_SINGLE(ResourceManager)->GetTexture(L"StageFire"));
	GET_SINGLE(ResourceManager)->CreateSprite(L"StageIce", GET_SINGLE(ResourceManager)->GetTexture(L"StageIce"));
	GET_SINGLE(ResourceManager)->CreateSprite(L"StagePoison", GET_SINGLE(ResourceManager)->GetTexture(L"StagePoison"));

	GET_SINGLE(ResourceManager)->CreateSprite(L"TileO", GET_SINGLE(ResourceManager)->GetTexture(L"Tile"), 0, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"TileX", GET_SINGLE(ResourceManager)->GetTexture(L"Tile"), 48, 0, 48, 48);
		
	GET_SINGLE(ResourceManager)->CreateSprite(L"HolySpearRight", GET_SINGLE(ResourceManager)->GetTexture(L"HolySpearRight"));
	GET_SINGLE(ResourceManager)->CreateSprite(L"HolySpearDown", GET_SINGLE(ResourceManager)->GetTexture(L"HolySpearDown"));
	GET_SINGLE(ResourceManager)->CreateSprite(L"HolySpearLeft", GET_SINGLE(ResourceManager)->GetTexture(L"HolySpearLeft"));
	GET_SINGLE(ResourceManager)->CreateSprite(L"HolySpearUp", GET_SINGLE(ResourceManager)->GetTexture(L"HolySpearUp"));

	GET_SINGLE(ResourceManager)->LoadTexture(L"HolyAfterRight", L"Sprite\\Effect\\HolyAfterRight.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"HolyAfterDown", L"Sprite\\Effect\\HolyAfterDown.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"HolyAfterLeft", L"Sprite\\Effect\\HolyAfterLeft.bmp", RGB(0, 0, 0));
	GET_SINGLE(ResourceManager)->LoadTexture(L"HolyAfterUp", L"Sprite\\Effect\\HolyAfterUp.bmp", RGB(0, 0, 0));

	LoadMap();
	LoadTilemap();
	LoadPlayer();
	LoadMonster();
	LoadProjectiles();
	LoadEffect();
	LoadItem();
		
	Player* player = SpawnObject<Player>(Vec2Int{ 33, 36 });
	GET_SINGLE(SceneManager)->SetCameraPos(player->GetPos());

	//GET_SINGLE(SceneManager)->StartNewRun(); // 다회차 체크
	
	StatusUI* ui = new StatusUI();
	ui->SetFixed(true);
	ui->SetPlayer(player);
	ui->SetPos(Vec2(0, 0));
	ui->SetLayer(LAYER_UI);

	AddActor(ui);

	Super::Init();

	// 시작 스테이지 결정
	InitStage(1);
	InitMonsterSpawns();

	if (GET_SINGLE(SceneManager)->IsTrueEndingUnlocked)
	{
		_firstMessages = {
			L"전승된 궤도가... 미세하게 흔들립니다.",
			L"당신의 내면에서 오래된 기록이 되살아납니다.",	
			L"오래전 떨어진 별의 궤도가 당신의 내면에 잠든 전승 궤도식과 공명하기 시작합니다..."
		};
	}
	else
	{
		_firstMessages = {
			L"당신은 중요한 임무를 맡게 되었습니다.",
			L"던전을 진행하여 강력한 몬스터를 처치해야합니다...",
			L"행운을 빕니다...!",
			L"A : 칼 휘두르기 / S : 활 사용 / Space : 텔레포트 / I : 능력 계보를 열람합니다."
			};
	}
	_waitFirstFrameMessage = true;		
}

void DevScene::Update()
{
	// 엔딩 대기 상태였다가, 이제 메시지도 다 닫힌 경우 메인 메뉴로
	if (_pendingGameEnd && !_messageActive)
	{
		_pendingGameEnd = false;
		GET_SINGLE(SceneManager)->RequestSceneChange(SceneType::MainMenu);
		return;
	}

	// 메시지 중에는 UI만 동작 + 게임 정지
	if (_messageActive)
	{
		// 메세지 중 플레이어 발소리 끄기
		Player* player = FindPlayer();
		player->StopFootstepSound();

		// 메세지 tick이 느려서 메세지 출력 속도가 느린 것을 해결하기 위해 tick을 2번 호출
		for (Actor* actor : _actors[LAYER_UI])
			actor->Tick();   // MessageUI는 여기서만 Tick됨

		for (Actor* actor : _actors[LAYER_UI])
			actor->Tick();

		return;  // 게임 전체 일시정지
	}
	
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	// 슬로우 모션
	if (_slowTime > 0.f)
	{
		_slowTime -= deltaTime;
		deltaTime *= _slowFactor;
	}

	// TimeManager에 deltaTime을 다시 반영
	GET_SINGLE(TimeManager)->OverrideDeltaTime(deltaTime);

	Super::Update();

	for (Actor* actor : _actors[LAYER_OBJECT])
	{
		Creature* creature = dynamic_cast<Creature*>(actor);
		if (creature && creature->GetPendingDestory())
		{
			RemoveActor(creature);
			break; // 순회 중 삭제 문제 방지
		}
	}

	Player* player = nullptr;

	// 플레이어 찾기
	for (Actor* actor : _actors[LAYER_OBJECT])
	{
		player = dynamic_cast<Player*>(actor);
		if (player)
			break;
	}

	if (player)
	{
		Stat& playerStat = player->GetStat();
		Vec2Int playerCell = player->GetCellPos();

		// 아이템 레이어에서 StatPotion 탐색
		for (Actor* actor : _actors[LAYER_ITEM])
		{
			StatPotion* potion = dynamic_cast<StatPotion*>(actor);
			if (potion)
			{
				if (potion->GetCellPos() == playerCell)
				{
					PotionType type = potion->GetPotionType();
					int value = potion->GetValue();

					switch (type)
					{
					case PotionType::MaxHp:
						playerStat.maxHp += (float)value;
						ShowMessage({ L"몸에 활기가 도는 느낌이다...",
									  std::format(L"최대 HP가 {} 증가했습니다.", value)
							});
						break;

					case PotionType::MaxMp:
						player->IncreaseMaxMp((float)value);	// 맵 디버프때문에 private으로 보호
						ShowMessage({ L"정신이 맑아지는 느낌이다...",
									  std::format(L"최대 MP가 {} 증가했습니다.", value)
							});
						break;

					case PotionType::Attack:
						playerStat.attack += (float)value;
						ShowMessage({ L"전신으로 퍼지는 힘의 흐름이 느껴진다...",
									  std::format(L"공격력이 {} 증가했습니다.", value)
							});
						break;

					case PotionType::Defence:
						playerStat.defence += (float)value;
						ShowMessage({ L"몸이 단단해진 느낌이다...",
									  std::format(L"방어력이 {} 증가했습니다.", value)
							});
						break;
					case PotionType::Critical:
						playerStat.critical += (float)value / 100;
						ShowMessage({ L"몸의 감각이 한층 예리해진다...",
									  std::format(L"크리티컬확률이 {} 증가했습니다.", value)
							});
						break;
					}
										
					GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_StatPotion", -2000);

					RemoveActor(potion);
					break;
				}				
			}
		}

		Tilemap* tm = _tilemapActor->GetTilemap();
		Vec2Int cell = player->GetCellPos();

		Tile* t = tm->GetTileAt(cell);
		bool onPortal = (t && t->value == 2);

		// 포탈 위에 있고 이전프레임에는 없었을때 (포탈을 처음 밟을때만)
		if (onPortal && !_wasOnPortal)
		{
			// 포탈 활성화 체크
			if (_portalActive)
			{
				MapType next = GetNextMapType();

				// 다음 스테이지 진행
				ChangeMap(next);
				InitStage(_stageLevel + 1);

				// 맵 교체 메시지	
				switch (next)
				{
				case MapType::Basic:
					_pendingMapMessage = {
						L"은은한 풀내음이 감돈다...",
						L"이곳에서는 디버프가 적용되지 않습니다."
					};
					break;

				case MapType::Fire:
					_pendingMapMessage = {
						L"뜨거운 열기가 피부를 훑고 지나간다...",
						L"이 지역에서는 HP 자동 회복량이 절반으로 감소합니다."
					};
					break;

				case MapType::Ice:
					_pendingMapMessage = {
						L"냉기가 뼛속까지 스며든다...",
						L"이 지역에서는 이동 속도가 15% 감소합니다."
					};
					break;

				case MapType::Poison:
					_pendingMapMessage = {
						L"희미한 독기가 주변을 메운다...",
						L"이 지역에서는 최대 마나가 15% 감소합니다."
					};
					break;
				}
				_pendingMessage = true;				
			}
			else
			{
				ShowMessage({ L"아직 스테이지를 클리어하지 않았습니다." });
			}
		}

		_wasOnPortal = onPortal;

	}

	// 맵 에디터

	/*if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::Q))
	{
		GET_SINGLE(ResourceManager)->SaveTilemap(L"Tilemap_02", L"Tilemap\\Tilemap_02.txt");
		wprintf(L"[DevScene] Tilemap_02 저장 완료!\n");
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::E))
	{
		GET_SINGLE(ResourceManager)->LoadTilemap(L"Tilemap_02", L"Tilemap\\Tilemap_02.txt");
		wprintf(L"[DevScene] Tilemap_02 로드 완료!\n");
	}*/

	TickMonsterSpawn();

	if (_pendingMessage && !_messageActive)
	{
		if (_waitOneFrameMap == false)
		{
			// 첫 프레임: 메시지 출력 연기
			_waitOneFrameMap = true;
		}
		else
		{
			// 두 번째 프레임: 메시지 출력
			ShowMessage(_pendingMapMessage);
			_pendingMessage = false;
			_waitOneFrameMap = false;
		}
	}

	if (_pendingBossMessage && !_messageActive)
	{
		if (_waitOneFrameBoss == false)
		{
			// 첫 프레임: 메시지 출력 연기
			_waitOneFrameBoss = true;
		}		
		else
		{
			// 두 번째 프레임: 메시지 출력
			ShowMessage(_pendingBossMessages);
			_pendingBossMessage = false;
			_waitOneFrameBoss = false;
		}
	}

	if (_waitFirstFrameMessage && !_messageActive)
	{
		ShowMessage(_firstMessages, 0.08);
		_waitFirstFrameMessage = false;
	}

	if (_pendingClearMonsters && !_messageActive)
	{
		RemoveAllMonsters();
		_pendingClearMonsters = false;
	}

	// 메시지가 없고, 큐에 대기 메시지가 있다면 다음 메시지 출력
	if (!_messageActive && !_messageQueue.empty())
	{
		vector<wstring> next = _messageQueue.front();
		_messageQueue.erase(_messageQueue.begin());
		ShowMessage(next);
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::I))
	{
		if (_infoOpen == false)
			OpenInfoUI();
	}

	ApplyMapDebuff();

	// 플레이어가 사망했는데
	if (player && player->IsDead())
	{
		if (_stageLevel == 12 &&									// 12스테이지이고
			!GET_SINGLE(SceneManager)->IsLevelLimitUnlocked &&		// 1회차이며	
			!GET_SINGLE(SceneManager)->HasShownDeathTrueMessage)	// 아래 메세지를 본적이 없으면
		{
			ShowMessage({
				L"압도적인 힘 앞에서 쓰러진다...",
				L"그러나 죽음의 순간—",
				L"실체 없는 목소리가 속삭인다.",
				L"숨겨진 진실에 접근했습니다...",
				L"[진엔딩 조건 해금]"
				});

			// 중복 출력 방지
			GET_SINGLE(SceneManager)->HasShownDeathTrueMessage = true;
			GET_SINGLE(SceneManager)->IsTrueEndingUnlocked = true;

			_waitMessageBeforeEnd = true;
			return;
		}

		// 일반 사망 메시지
		ShowMessage({
			L"당신의 이야기는 여기서 끝났습니다...",
			L"[GAME OVER]"
			});

		_waitMessageBeforeEnd = true;		
		return;
	}
}

void DevScene::Render(HDC hdc)
{
	Super::Render(hdc);

	// 포스트 이펙트 활성화
	if (_postEffectActive)
	{
		RenderGrayDistortion(hdc);
	}
}

void DevScene::AddActor(Actor* actor)
{
	Super::AddActor(actor);

	if (Monster* monster = dynamic_cast<Monster*>(actor))
	{
		_monsterCountByType[monster->GetMonsterType()]++;
		_monsterCount++;
	}
}

void DevScene::RemoveActor(Actor* actor)
{
	Super::RemoveActor(actor);

	if (Monster* monster = dynamic_cast<Monster*>(actor))
	{
		auto it = _monsterCountByType.find(monster->GetMonsterType());
		if (it != _monsterCountByType.end())
		{
			it->second = max(0, it->second - 1);
		}
		_monsterCount = max(0, _monsterCount - 1);
	}
}

void DevScene::LoadMap()
{
	Sprite* sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Stage02");

	_background = new SpriteActor();
	_background->SetSprite(sprite);
	_background->SetLayer(LAYER_BACKGROUND);
	const Vec2Int size = sprite->GetSize();
	_background->SetPos(Vec2((float)(size.x / 2), (float)(size.y / 2)));

	AddActor(_background);
}

void DevScene::LoadPlayer()
{
	// IDLE
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerUp");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_IdleUp");
		fb->SetInfo({ texture, L"FB_MoveUp", {200, 200}, 0, 9, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerDown");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_IdleDown");
		fb->SetInfo({ texture, L"FB_MoveDown", {200, 200}, 0, 9, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerLeft");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_IdleLeft");
		fb->SetInfo({ texture, L"FB_MoveLeft", {200, 200}, 0, 9, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerRight");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_IdleRight");
		fb->SetInfo({ texture, L"FB_MoveRight", {200, 200}, 0, 9, 0, 0.5f });
	}
	// MOVE
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerUp");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_MoveUp");
		fb->SetInfo({ texture, L"FB_MoveUp", {200, 200}, 0, 9, 1, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerDown");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_MoveDown");
		fb->SetInfo({ texture, L"FB_MoveDown", {200, 200}, 0, 9, 1, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerLeft");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_MoveLeft");
		fb->SetInfo({ texture, L"FB_MoveLeft", {200, 200}, 0, 9, 1, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerRight");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_MoveRight");
		fb->SetInfo({ texture, L"FB_MoveRight", {200, 200}, 0, 9, 1, 0.5f });
	}
	// SKILL
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerUp");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_AttackUp");
		fb->SetInfo({ texture, L"FB_MoveUp", {200, 200}, 0, 7, 3, 0.5f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerDown");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_AttackDown");
		fb->SetInfo({ texture, L"FB_MoveDown", {200, 200}, 0, 7, 3, 0.5f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerLeft");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_AttackLeft");
		fb->SetInfo({ texture, L"FB_MoveLeft", {200, 200}, 0, 7, 3, 0.5f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerRight");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_AttackRight");
		fb->SetInfo({ texture, L"FB_MoveRight", {200, 200}, 0, 7, 3, 0.5f, false });
	}
	// BOW
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerUp");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BowUp");
		fb->SetInfo({ texture, L"FB_BowUp", {200, 200}, 0, 7, 5, 0.5f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerDown");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BowDown");
		fb->SetInfo({ texture, L"FB_BowDown", {200, 200}, 0, 7, 5, 0.5f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerLeft");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BowLeft");
		fb->SetInfo({ texture, L"FB_BowLeft", {200, 200}, 0, 7, 5, 0.5f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerRight");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BowRight");
		fb->SetInfo({ texture, L"FB_BowRight", {200, 200}, 0, 7, 5, 0.5f, false });
	}
	// STAFF
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerUp");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_StaffUp");
		fb->SetInfo({ texture, L"FB_StaffUp", {200, 200}, 0, 10, 6, 0.5f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerDown");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_StaffDown");
		fb->SetInfo({ texture, L"FB_StaffDown", {200, 200}, 0, 10, 6, 0.5f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerLeft");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_StaffLeft");
		fb->SetInfo({ texture, L"FB_StaffLeft", {200, 200}, 0, 10, 6, 0.5f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"PlayerRight");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_StaffRight");
		fb->SetInfo({ texture, L"FB_StaffRight", {200, 200}, 0, 10, 6, 0.5f, false });
	}

}

void DevScene::LoadMonster()
{
	// Snake
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Snake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_SnakeUp");
		fb->SetInfo({ texture, L"FB_SnakeUp", {100, 100}, 0, 3, 3, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Snake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_SnakeDown");
		fb->SetInfo({ texture, L"FB_SnakeDown", {100, 100}, 0, 3, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Snake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_SnakeLeft");
		fb->SetInfo({ texture, L"FB_SnakeLeft", {100, 100}, 0, 3, 2, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Snake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_SnakeRight");
		fb->SetInfo({ texture, L"FB_SnakeRight", {100, 100}, 0, 3, 1, 0.5f });
	}
	// RedSnake
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Snake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_RedSnakeUp");
		fb->SetInfo({ texture, L"FB_RedSnakeUp", {100, 100}, 0, 0, 5, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Snake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_RedSnakeDown");
		fb->SetInfo({ texture, L"FB_RedSnakeDown", {100, 100}, 3, 3, 5, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Snake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_RedSnakeLeft");
		fb->SetInfo({ texture, L"FB_RedSnakeLeft", {100, 100}, 1, 1, 5, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Snake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_RedSnakeRight");
		fb->SetInfo({ texture, L"FB_RedSnakeRight", {100, 100}, 2, 2, 5, 0.5f });
	}
	// Orc
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Orc");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_OrcUp");
		fb->SetInfo({ texture, L"FB_OrcUp", {300, 300}, 0, 3, 6, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Orc");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_OrcDown");
		fb->SetInfo({ texture, L"FB_OrcDown", {300, 300}, 0, 3, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Orc");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_OrcLeft");
		fb->SetInfo({ texture, L"FB_OrcLeft", {300, 300}, 0, 3, 2, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Orc");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_OrcRight");
		fb->SetInfo({ texture, L"FB_OrcRight", {300, 300}, 0, 3, 4, 0.5f });
	}
	// FireOrc
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Orc");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireOrcUp");
		fb->SetInfo({ texture, L"FB_FireOrcUp", {300, 300}, 0, 0, 10, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Orc");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireOrcDown");
		fb->SetInfo({ texture, L"FB_FireOrcDown", {300, 300}, 0, 0, 7, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Orc");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireOrcLeft");
		fb->SetInfo({ texture, L"FB_FireOrcLeft", {300, 300}, 0, 0, 8, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Orc");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireOrcRight");
		fb->SetInfo({ texture, L"FB_FireOrcRight", {300, 300}, 0, 0, 9, 0.5f });
	}
	// BossOctopus
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"BossOctopus");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BossOctopusUp");
		fb->SetInfo({ texture, L"FB_BossOctopusUp", {100, 100}, 0, 1, 6, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"BossOctopus");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BossOctopusDown");
		fb->SetInfo({ texture, L"FB_BossOctopusDown", {100, 100}, 0, 1, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"BossOctopus");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BossOctopusLeft");
		fb->SetInfo({ texture, L"FB_BossOctopusLeft", {100, 100}, 0, 1, 2, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"BossOctopus");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BossOctopusRight");
		fb->SetInfo({ texture, L"FB_BossOctopusRight", {100, 100}, 0, 1, 4, 0.5f });
	}
	// BossSnake
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"BossSnake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BossSnakeUp");
		fb->SetInfo({ texture, L"FB_BossSnakeUp", {300, 300}, 0, 3, 3, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"BossSnake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BossSnakeDown");
		fb->SetInfo({ texture, L"FB_BossSnakeDown", {300, 300}, 0, 3, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"BossSnake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BossSnakeLeft");
		fb->SetInfo({ texture, L"FB_BossSnakeLeft", {300, 300}, 0, 3, 2, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"BossSnake");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BossSnakeRight");
		fb->SetInfo({ texture, L"FB_BossSnakeRight", {300, 300}, 0, 3, 1, 0.5f });
	}	
}

void DevScene::LoadProjectiles()
{
	// Arrow
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Arrow");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_ArrowUp");
		fb->SetInfo({ texture, L"FB_ArrowUp", {100, 100}, 0, 0, 3, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Arrow");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_ArrowDown");
		fb->SetInfo({ texture, L"FB_ArrowDown", {100, 100}, 0, 0, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Arrow");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_ArrowLeft");
		fb->SetInfo({ texture, L"FB_ArrowLeft", {100, 100}, 0, 0, 1, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Arrow");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_ArrowRight");
		fb->SetInfo({ texture, L"FB_ArrowRight", {100, 100}, 0, 0, 2, 0.5f });
	}
	// FireBall
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"FireBallRight");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireBallRight");
		fb->SetInfo({ texture, L"FB_FireBallRight", {192, 144}, 0, 4, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"FireBallDown");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireBallDown");
		fb->SetInfo({ texture, L"FB_FireBallDown", {144, 192}, 0, 6, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"FireBallLeft");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireBallLeft");
		fb->SetInfo({ texture, L"FB_FireBallLeft", {192, 144}, 0, 4, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"FireBallUp");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireBallUp");
		fb->SetInfo({ texture, L"FB_FireBallUp", {144, 192}, 0, 6, 0, 0.5f });
	}
	// FireBallBlue
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"FireBallBlueRight");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireBallBlueRight");
		fb->SetInfo({ texture, L"FB_FireBallBlueRight", {192, 144}, 0, 4, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"FireBallBlueDown");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireBallBlueDown");
		fb->SetInfo({ texture, L"FB_FireBallBlueDown", {144, 192}, 0, 6, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"FireBallBlueLeft");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireBallBlueLeft");
		fb->SetInfo({ texture, L"FB_FireBallBlueLeft", {192, 144}, 0, 4, 0, 0.5f });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"FireBallBlueUp");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_FireBallBlueUp");
		fb->SetInfo({ texture, L"FB_FireBallBlueUp", {144, 192}, 0, 6, 0, 0.5f });
	}
}

void DevScene::LoadEffect()
{
	// Hit Effect
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Hit");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_Hit");
		fb->SetInfo({ texture, L"FB_Hit", {50, 47}, 0, 5, 0, 0.5f, false });
	}
	// BlackHole
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"BlackHole");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_BlackHole");
		fb->SetInfo({ texture, L"FB_BlackHole", {64, 64}, 0, 5, 3, 1.f, true });
	}
	// HolyAfter
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"HolyAfterRight");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_HolyAfterRight");
		fb->SetInfo({ texture, L"FB_HolyAfterRight", {318, 145}, 0, 11, 0, 1.f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"HolyAfterDown");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_HolyAfterDown");
		fb->SetInfo({ texture, L"FB_HolyAfterDown", {145, 318}, 0, 11, 0, 1.f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"HolyAfterLeft");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_HolyAfterLeft");
		fb->SetInfo({ texture, L"FB_HolyAfterLeft", {318, 145}, 0, 11, 0, 1.f, false });
	}
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"HolyAfterUp");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_HolyAfterUp");
		fb->SetInfo({ texture, L"FB_HolyAfterUp", {145, 318}, 0, 11, 0, 1.f, false });
	}
	// Teleport Effect
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Spell");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_TeleportEffect");
		fb->SetInfo({ texture, L"FB_TeleportEffect", {64, 64}, 0, 16, 0, 0.5f, false });
	}
}

void DevScene::LoadItem()
{
	{
		Texture* texture = GET_SINGLE(ResourceManager)->GetTexture(L"Potions");
		Flipbook* fb = GET_SINGLE(ResourceManager)->CreateFlipbook(L"FB_HealPotion");
		fb->SetInfo({ texture, L"FB_HealPotion", {32, 32}, 3, 3, 4, 1.f, false });
	}
}

void DevScene::LoadTilemap()
{
	//TilemapActor* actor = new TilemapActor();
	//AddActor(actor);

	//_tilemapActor = actor;

	//{
	//	//에디터
	//	//auto* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Tilemap_02");
	//	//tm->SetMapSize({ 62, 40 });
	//	//tm->SetTileSize(48);

	//	Tilemap* tm = nullptr;
	//	std::ifstream check("Tilemap\\Tilemap_02.txt");


	//	/*std::ifstream check("Tilemap\\Tilemap_02.txt");
	//	if (check.is_open())
	//	{
	//		Tilemap* tm = GET_SINGLE(ResourceManager)->LoadTilemap(L"Tilemap_02", L"Tilemap\\Tilemap_02.txt");
	//	}*/

	//	if (check.is_open())
	//	{
	//		// 파일이 존재하면 로드
	//		tm = GET_SINGLE(ResourceManager)->LoadTilemap(
	//			L"Tilemap_02",
	//			L"Tilemap\\Tilemap_02.txt"
	//		);
	//	}
	//	else
	//	{
	//		// 없으면 새로 생성
	//		tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Tilemap_02");
	//		tm->SetMapSize({ 62,40 });
	//		tm->SetTileSize(48);
	//	}

	//	_tilemapActor->SetTilemap(tm);

	//	// 에디터
	//	_tilemapActor->SetShowDebug(false);
	//}

	TilemapActor* actor = new TilemapActor();
	AddActor(actor);

	_tilemapActor = actor;
	{
		auto* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Tilemap_02");
		tm->SetMapSize({ 62, 40 });
		tm->SetTileSize(48);

		GET_SINGLE(ResourceManager)->LoadTilemap(L"Tilemap_02", L"Tilemap\\Tilemap_02.txt");

		_tilemapActor->SetTilemap(tm);
		_tilemapActor->SetShowDebug(false);
	}
}

Player* DevScene::FindClosestPlayer(Vec2Int pos)
{
	float best = FLT_MAX;
	Player* ret = nullptr;

	for (Actor* actor : _actors[LAYER_OBJECT])
	{
		Player* player = dynamic_cast<Player*>(actor);
		if (player)
		{
			Vec2Int dir = pos - player->GetCellPos();
			float dist = (float)dir.LengthSquared();
			if (dist < best)
			{
				best = dist;
				ret = player;
			}
		}
	}

	return ret;
}

Player* DevScene::FindPlayer()
{
	for (Actor* actor : _actors[LAYER_OBJECT])
	{
		Player* player = dynamic_cast<Player*>(actor);
		if (player)
			return player;
	}
	return nullptr;
}

// A* -> Dijikstra -> BFS -> Graph
// PQ

bool DevScene::FindPath(Creature* creature, Vec2Int src, Vec2Int dest, vector<Vec2Int>& path, int32 maxDepth)
{
	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
	// F = G + H
	// F = 최종 점수(작을 수록 좋음)
	// G = 시작점에서 해당 좌표까지 이동하는데 드는 비용
	// H = 목적지에서 해당 좌표까지 이동하는데 드는 비용
	int32 depth = abs(src.y - dest.y) + abs(src.x - dest.x);
	if (depth >= maxDepth)
		return false;

	priority_queue<PQNode, vector<PQNode>, greater<PQNode>> pq;
	map<Vec2Int, int32> best;
	map<Vec2Int, Vec2Int> parent;

	// 초기값
	{
		int32 cost = abs(dest.y - src.y) + abs(dest.x - src.x);

		pq.push(PQNode(cost, src));
		best[src] = cost;
		parent[src] = src;
	}

	Vec2Int front[4] =
	{
		{0, -1},
		{0, 1},
		{-1, 0},
		{1, 0},
	};

	bool found = false;

	while (pq.empty() == false)
	{
		// 제일 좋은 후보를 찾는다
		PQNode node = pq.top();
		pq.pop();

		// 더 짧은 경로를 뒤늦게 찾았다면 스킵
		if (best[node.pos] < node.cost)
			continue;

		// 목적지에 도착했으면 바로 종료
		if (node.pos == dest)
		{
			found = true;
			break;
		}

		// 방문
		for (int32 dir = 0; dir < 4; dir++)
		{
			Vec2Int nextPos = node.pos + front[dir];

			if (!creature->CanGo(nextPos))
				continue;

			/*if (scene->CanGo(nextPos) == false)
				continue;*/

			int32 depth = abs(src.y - nextPos.y) + abs(src.x - nextPos.x);
			if (depth >= maxDepth)
				continue;

			int32 cost = abs(dest.y - nextPos.y) + abs(dest.x - nextPos.x);
			int32 bestValue = best[nextPos];
			if (bestValue != 0)
			{
				// 다른 경로에서 더 빠른 길을 찾았으면 스킵
				if (bestValue <= cost)
					continue;
			}

			// 예약 진행
			best[nextPos] = cost;
			pq.push(PQNode(cost, nextPos));
			parent[nextPos] = node.pos;
		}
	}

	if (found == false)
	{
		float bestScore = FLT_MAX;

		for (auto& item : best)
		{
			Vec2Int pos = item.first;
			int32 score = item.second;

			// 동점이라면, 최초 위치에서 가장 덜 이동하는 쪽으로
			if (bestScore == (float)score)
			{
				int32 dist1 = abs(dest.x - src.x) + abs(dest.y - src.y);
				int32 dist2 = abs(pos.x - src.x) + abs(pos.y - src.y);
				if (dist1 > dist2)
					dest = pos;
			}
			else if (bestScore > (float)score)
			{
				dest = pos;
				bestScore = (float)score;
			}
		}
	}

	path.clear();
	Vec2Int pos = dest;

	while (true)
	{
		path.push_back(pos);

		// 시작점
		if (pos == parent[pos])
			break;
		
		pos = parent[pos];
	}

	std::reverse(path.begin(), path.end());
	return true;
}

bool DevScene::CanGo(Vec2Int cellPos)
{
	//if (_tilemapActor == nullptr)
	//	return false;

	//Tilemap* tm = _tilemapActor->GetTilemap();
	//if (tm == nullptr)
	//	return false;

	//Tile* tile = tm->GetTileAt(cellPos);
	//if (tile == nullptr)
	//	return false;

	//// 몬스터 충돌
	//if (GetCreatureAt(cellPos) != nullptr)
	//	return false;

	if (_tilemapActor == nullptr)
		return false;

	Tilemap* tm = _tilemapActor->GetTilemap();
	if (tm == nullptr)
		return false;

	Tile* tile = tm->GetTileAt(cellPos);
	if (tile == nullptr)
		return false;

	return tile->value != 1;   // 1은 벽
}


Vec2 DevScene::ConvertPos(Vec2Int cellPos)
{
	Vec2 ret = {};

	if (_tilemapActor == nullptr)
		return ret;

	Tilemap* tm = _tilemapActor->GetTilemap();
	if (tm == nullptr)
		return ret;

	int32 size = tm->GetTileSize();
	Vec2 pos = _tilemapActor->GetPos();

	ret.x = pos.x + cellPos.x * size + (size / 2);
	ret.y = pos.y + cellPos.y * size + (size / 2);

	return ret;
}

bool DevScene::IsInsideSafeZone(Vec2Int pos)
{
	int dx = pos.x - _playerStartPos.x;
	int dy = pos.y - _playerStartPos.y;
	return (dx * dx + dy * dy) <= (_safeRadius * _safeRadius);
}

Vec2Int DevScene::GetRandomEmptyCellPos()
{
	Vec2Int ret = { -1, -1 };

	if (_tilemapActor == nullptr)
		return ret;

	Tilemap* tm = _tilemapActor->GetTilemap();
	if (tm == nullptr)
		return ret;

	Vec2Int size = tm->GetMapSize();

	// 몇 번 시도?
	while (true)
	{
		int32 x = rand() % size.x;
		int32 y = rand() % size.y;
		Vec2Int cellPos{ x, y };

		if (IsInsideSafeZone(cellPos))
			continue;

		if (CanGo(cellPos))
			return cellPos;
	}
}

void DevScene::RenderGrayDistortion(HDC hdc)
{
	HWND hwnd = GET_SINGLE(SceneManager)->GetHwnd();
	RECT rc;
	GetClientRect(hwnd, &rc);

	int W = rc.right;
	int H = rc.bottom;
	if (W <= 0 || H <= 0)
		return;

	// 1. 화면 캡쳐용 메모리 DC
	HDC memDC = CreateCompatibleDC(hdc);
	HBITMAP memBmp = CreateCompatibleBitmap(hdc, W, H);
	HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, memBmp);

	// 현재 화면을 memDC로 복사
	BitBlt(memDC, 0, 0, W, H, hdc, 0, 0, SRCCOPY);

	// 2. 픽셀 데이터 가져오기
	BITMAPINFO bmi = {};
	bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
	bmi.bmiHeader.biWidth = W;
	bmi.bmiHeader.biHeight = -H; // 상하 반전 방지
	bmi.bmiHeader.biPlanes = 1;
	bmi.bmiHeader.biBitCount = 32;
	bmi.bmiHeader.biCompression = BI_RGB;

	int pixelCount = W * H;
	DWORD* srcPixels = new DWORD[pixelCount];
	GetDIBits(memDC, memBmp, 0, H, srcPixels, &bmi, DIB_RGB_COLORS);

	DWORD* dstPixels = new DWORD[pixelCount];

	// 3. 중심점 및 왜곡 강도 설정
	float cx = W * 0.5f;
	float cy = H * 0.5f;
	float maxDist = sqrtf(cx * cx + cy * cy);
	float distortionStrength = 0.f; // 값이 클수록 휘어짐 강해짐

	for (int y = 0; y < H; y++)
	{
		for (int x = 0; x < W; x++)
		{
			int dstIdx = x + y * W;

			float dx = x - cx;
			float dy = y - cy;
			float dist = sqrtf(dx * dx + dy * dy);
			float r = dist / maxDist; // 0 ~ 1

			// 중심에서 멀어질수록 더 당기는 형태
			float factor = 1.0f - distortionStrength * r * r;
			if (factor < 0.7f) factor = 0.7f; // 너무 찌그러지는 것 방지

			float sx = cx + dx * factor;
			float sy = cy + dy * factor;

			int sx_i = (int)sx;
			int sy_i = (int)sy;

			if (sx_i < 0 || sx_i >= W || sy_i < 0 || sy_i >= H)
			{
				// 범위 밖이면 원래 좌표 사용
				sx_i = x;
				sy_i = y;
			}

			int srcIdx = sx_i + sy_i * W;
			DWORD c = srcPixels[srcIdx];

			BYTE b = (BYTE)(c & 0xFF);
			BYTE g = (BYTE)((c >> 8) & 0xFF);
			BYTE rC = (BYTE)((c >> 16) & 0xFF);

			// 그레이스케일 변환
			BYTE gray = (BYTE)(0.299f * rC + 0.587f * g + 0.114f * b);

			DWORD grayColor = (gray) | (gray << 8) | (gray << 16);
			dstPixels[dstIdx] = grayColor;
		}
	}

	// 4. 결과 이미지를 다시 화면에 출력
	SetDIBitsToDevice(
		hdc,
		0, 0, W, H,
		0, 0,
		0, H,
		dstPixels,
		&bmi,
		DIB_RGB_COLORS
	);

	// 5. 정리
	delete[] srcPixels;
	delete[] dstPixels;

	SelectObject(memDC, oldBmp);
	DeleteObject(memBmp);
	DeleteDC(memDC);
}

void DevScene::InitMonsterSpawns()
{
	_monsterSpawns.clear();

	// ========== 스테이지별 최대 유지 수 ==========
	auto GetStageTotalDesired = [](int stage)
		{
			switch (stage)
			{
			case 1: return 10;
			case 2: return 20;
			case 3: return 40;
			case 4: return 50;
			case 5: return 60;
			case 6: return 0;    // BossSnake만 등장
			case 7: return 50;
			case 8: return 50;
			case 9: return 50;
			case 10: return 50;
			case 11: return 60;
			case 12: return 0;   // 진보스 전용
			}
			return 0;
		};

	// 각 몬스터 비율(스테이지별  몬스터 구성 규칙)
	auto GetSnakeRatio = [](int stage)
		{
			if (stage == 1) return 1.0f;
			if (stage == 2) return 0.9f;
			if (stage == 3) return 0.7f;
			if (stage == 4) return 0.6f;
			if (stage == 5) return 0.5f;
			if (stage >= 7 && stage <= 11) return 0.02f;

			return 0.0f;
		};

	auto GetRedSnakeRatio = [](int stage)
		{
			if (stage < 3) return 0.0f;
			if (stage == 3) return 0.3f;
			if (stage == 4) return 0.4f;
			if (stage == 5) return 0.5f;
			if (stage >= 7 && stage <= 11) return 0.02f;

			return 0.0f;
		};

	auto GetOrcRatio = [](int stage)
		{
			if (stage < 7) return 0.0f;

			if (stage == 7) return 0.70f;
			if (stage == 8) return 0.70f;
			if (stage == 9) return 0.70f;
			if (stage == 10) return 0.72f;
			if (stage == 11) return 0.6f;

			return 0.0f;
		};

	auto GetFireOrcRatio = [](int stage)
		{
			if (stage < 7) return 0.0f;

			if (stage == 7) return 0.20f;
			if (stage == 8) return 0.25f;
			if (stage == 9) return 0.3f;
			if (stage == 10) return 0.35f;
			if (stage == 11) return 0.4f;

			return 0.0f;
		};


	// ========== Snake ==========
	{
		MonsterSpawnRule rule;
		rule.type = MonsterType::Snake;
		rule.spawnDelay = 0.2f;

		rule.GetDesired = [=](int stage)
			{
				int total = GetStageTotalDesired(stage);
				return (int)(total * GetSnakeRatio(stage));
			};

		rule.GetMaxDesired = rule.GetDesired;

		rule.GetCurrent = [this]()
			{
				auto it = _monsterCountByType.find(MonsterType::Snake);
				return (it == _monsterCountByType.end()) ? 0 : it->second;
			};

		rule.SpawnOne = [this]()
			{
				SpawnObjectAtFarPos<Snake>(7, 15);
			};

		_monsterSpawns.push_back(rule);
	}

	// ========== RedSnake ==========
	{
		MonsterSpawnRule rule;
		rule.type = MonsterType::RedSnake;
		rule.spawnDelay = 0.25f;

		rule.GetDesired = [=](int stage)
			{
				int total = GetStageTotalDesired(stage);
				return (int)(total * GetRedSnakeRatio(stage));
			};

		rule.GetMaxDesired = rule.GetDesired;

		rule.GetCurrent = [this]()
			{
				auto it = _monsterCountByType.find(MonsterType::RedSnake);
				return (it == _monsterCountByType.end()) ? 0 : it->second;
			};

		rule.SpawnOne = [this]()
			{
				SpawnObjectAtFarPos<RedSnake>(7, 15);
			};

		_monsterSpawns.push_back(rule);
	}

	// ========== Orc ==========
	{
		MonsterSpawnRule rule;
		rule.type = MonsterType::Orc;
		rule.spawnDelay = 0.3f;

		rule.GetDesired = [=](int stage)
			{
				int total = GetStageTotalDesired(stage);
				return (int)(total * GetOrcRatio(stage));
			};

		rule.GetMaxDesired = rule.GetDesired;

		rule.GetCurrent = [this]()
			{
				auto it = _monsterCountByType.find(MonsterType::Orc);
				return (it == _monsterCountByType.end()) ? 0 : it->second;
			};

		rule.SpawnOne = [this]()
			{
				SpawnObjectAtFarPos<Orc>(7, 15);
			};

		_monsterSpawns.push_back(rule);
	}

	// ========== FireOrc ==========
	{
		MonsterSpawnRule rule;
		rule.type = MonsterType::FireOrc;
		rule.spawnDelay = 0.35f;

		rule.GetDesired = [=](int stage)
			{
				int total = GetStageTotalDesired(stage);
				return (int)(total * GetFireOrcRatio(stage));
			};

		rule.GetMaxDesired = rule.GetDesired;

		rule.GetCurrent = [this]()
			{
				auto it = _monsterCountByType.find(MonsterType::FireOrc);
				return (it == _monsterCountByType.end()) ? 0 : it->second;
			};

		rule.SpawnOne = [this]()
			{
				SpawnObjectAtFarPos<FireOrc>(7, 15);
			};

		_monsterSpawns.push_back(rule);
	}
}


void DevScene::TickMonsterSpawn()
{
	if (_stageLevel == 6 || _stageLevel == 12)
		return;

	if (_stageCleared)
		return;

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	// _monsterSpawns을 순회하며 부족한 몬스터 소환
	for (MonsterSpawnRule& rule : _monsterSpawns)
	{
		int desired = rule.GetDesired(_stageLevel);
		int current = rule.GetCurrent();

		// 최대치 넘어가면 최대치로 제한
		int maxCap = rule.maxDesired;

		if (rule.GetMaxDesired)
			maxCap = rule.GetMaxDesired(_stageLevel);

		// 스테이지 기반 최대치 적용
		desired = min(desired, maxCap);

		// 목표보다 많으면 타이머 초기화하고 넘어가기
		if (current >= desired)
		{
			rule.spawnTimer = 0.f;
			continue;
		}

		// 타이머 증가
		rule.spawnTimer += deltaTime;

		// 쿨타임이 찼다면 1마리 
		if (rule.spawnTimer >= rule.spawnDelay)
		{
			rule.spawnTimer = 0.f; // 리셋
			rule.SpawnOne();       // 1마리 소환
		}
	}
}

void DevScene::RemoveAllMonsters()
{
	vector<Actor*> keep;
	vector<Actor*> remove;

	for (Actor* actor : _actors[LAYER_OBJECT])
	{
		// GameObject 이면서 Player가 아닌 경우 = 몬스터/투사체/아이템
		if (dynamic_cast<GameObject*>(actor) != nullptr &&
			dynamic_cast<Player*>(actor) == nullptr)
		{
			remove.push_back(actor);
		}
		else
		{
			keep.push_back(actor);
		}
	}

	_actors[LAYER_OBJECT] = keep;

	// 삭제
	for (Actor* actor : remove)
		delete actor;

	// 몬스터 카운트 리셋
	_monsterCountByType.clear();
	_monsterCount = 0;
}

void DevScene::ClearAllMessages()
{
	_messageQueue.clear();
	_messageActive = false;
}

void DevScene::SlowMotion(float duration, float factor)
{
	_slowTime = duration;   // 예: 0.3초
	_slowFactor = factor;   // 예: 0.3배 속도
}

void DevScene::ShowMessage(const vector<wstring>& msgs, float speed)
{
	// 메세지가 이미 떠있으면 메세지 큐에 넣음
	if (_messageActive)
	{
		_messageQueue.push_back(msgs);
		return;
	}

	auto* msg = new MessageUI();
	msg->SetMessages(msgs);
	msg->SetTypingSpeed(speed);
	AddActor(msg);
	
	_messageActive = true;
}

void DevScene::OnMessageClosed()
{
	_messageActive = false;
	
	if (_waitMessageBeforeEnd)
	{
		_pendingGameEnd = true;   // 메시지 닫을 때만 게임 종료 예정
		_waitMessageBeforeEnd = false;
	}
}

void DevScene::OpenInfoUI()
{
	_infoOpen = true;
	_messageActive = true;	// 게임 일시정지

	Player* player = nullptr;

	for (Actor* actor : _actors[LAYER_OBJECT])
	{
		player = dynamic_cast<Player*>(actor);
		if (player) break;
	}

	if (player == nullptr)
		return;
	
	// 사용할 수 있는 스킬 목록 만들기
	vector<SkillInfo> unlockedSkills;

	for (int i = 0; i < SKILL_MAX; i++)
	{
		if (player->_skillUnlocked[i])
			unlockedSkills.push_back(g_skillInfos[i]);
	}

	// UI 생성
	InfoUI* infoUi = new InfoUI();
	infoUi->SetPlayer(player);
	infoUi->SetSkills(unlockedSkills);
	AddActor(infoUi);
}

void DevScene::EnablePostEffect(bool on)
{
	_postEffectActive = on;
}

void DevScene::NotifySpearResume()
{
	for (Actor* actor : _actors[LAYER_EFFECT])
	{
		HolySpear* holySpear = dynamic_cast<HolySpear*>(actor);
		if (holySpear)
			holySpear->OnMessageFinished();
	}
	// 포스트 이펙트 비활성화
	EnablePostEffect(false);
}

void DevScene::ChangeMap(MapType type)
{	
	_portalActive = false;
	_wasOnPortal = false;

	_currentMap = type;

	ClearMapObjects();
		
	// 배경 맵 스프라이트 교체	
	if (_background)
	{
		switch (type)
		{
		case MapType::Basic:
			_background->SetSprite(GET_SINGLE(ResourceManager)->GetSprite(L"Stage02"));
			break;

		case MapType::Fire:
			_background->SetSprite(GET_SINGLE(ResourceManager)->GetSprite(L"StageFire"));
			break;

		case MapType::Ice:
			_background->SetSprite(GET_SINGLE(ResourceManager)->GetSprite(L"StageIce"));
			break;

		case MapType::Poison:
			_background->SetSprite(GET_SINGLE(ResourceManager)->GetSprite(L"StagePoison"));
			break;
		}
	}
	
	// 타일맵 그대로 공유	
	Tilemap* tm = GET_SINGLE(ResourceManager)->LoadTilemap(
		L"Tilemap_02",
		L"Tilemap\\Tilemap_02.txt"
	);

	_tilemapActor->SetTilemap(tm);
	
	// 플레이어 위치 이동	
	Player* player = FindPlayer();
	if (player)
		player->SetCellPos(GetMapStartPos(type), true);

	// 플레이어 맵 디버프 리셋
	player->ResetMapDebuff();
		
	_monsterCountByType.clear();
	_monsterCount = 0;

	// 다시 몬스터 소환
	TickMonsterSpawn();

	_stageCleared = false;

	_waitFirstFrameMessage = false;
}

Vec2Int DevScene::GetMapStartPos(MapType type)
{
	switch (type)
	{
	case MapType::Basic:  return _playerStartPos;
	case MapType::Fire:   return _playerStartPos;
	case MapType::Ice:    return _playerStartPos;
	case MapType::Poison: return _playerStartPos;
	}
	return _playerStartPos;
}

MapType DevScene::GetNextMapType()
{
	// 4개 맵 중 하나 랜덤 선택
	int r = rand() % 4;

	wstring mapName;

	switch (r)
	{
	case 0: return MapType::Fire;
	case 1: return MapType::Ice;
	case 2: return MapType::Poison;
	case 3: return MapType::Basic;
	}
}

void DevScene::ClearMapObjects()
{
	vector<Actor*> keep;
	vector<Actor*> remove;

	for (Actor* actor : _actors[LAYER_OBJECT])
	{
		// GameObject 계열만 삭제
		if (dynamic_cast<GameObject*>(actor) != nullptr &&
			dynamic_cast<Player*>(actor) == nullptr)
		{
			// 몬스터, 아이템, 투사체는 삭제
			remove.push_back(actor);
		}
		else
		{
			// Player, UI, SpriteActor 등은 유지
			keep.push_back(actor);
		}
	}

	for (Actor* actor : remove)
		delete actor;

	_actors[LAYER_OBJECT] = keep;

	// ITEM 레이어 삭제
	for (Actor* actor : _actors[LAYER_ITEM])
		delete actor;
	_actors[LAYER_ITEM].clear();

	_monsterCountByType.clear();
	_monsterCount = 0;
	_messageActive = false;
}

void DevScene::ApplyMapDebuff()
{
	Player* player = FindPlayer();
	if (player == nullptr) return;

	Stat& playerStat = player->GetStat();

	// 기본값 복원
	player->ResetMapDebuff();

	switch (_currentMap)
	{
		// 기본 맵 : 아무 디버프 없음
	case MapType::Basic:
		break;

		// Fire : 체력 자동 회복량 절반
	case MapType::Fire:
		playerStat.hpRegenRate *= 0.5f;
		break;

		// Ice : 이동속도 15% 감소
	case MapType::Ice:
		playerStat.speed = player->GetBaseSpeed() * 0.85f;
		break;

		// Poison : 최대 마나 15% 감소
	case MapType::Poison:
		playerStat.maxMp = player->GetBaseMaxMp() * 0.85f;
		if (playerStat.mp > playerStat.maxMp)
			playerStat.mp = playerStat.maxMp;

		break;
	}
}

void DevScene::InitStage(int level)
{		
	GET_SINGLE(SoundManager)->PlayBGM(L"SND_BGM_Field", -2000);

	Player* player = FindPlayer();
	Stat& playerStat = player->GetStat();

	playerStat.speed = player->GetBaseSpeed();
	playerStat.maxMp = player->GetBaseMaxMp();
	playerStat.hpRegenRate = player->GetBaseHpRegenRate();

	_stageLevel = level;
	_killsThisStage = 0;
	_stageCleared = false;

	_portalActive = false;
	_wasOnPortal = false;

	// 6스테이지 중간보스
	if (level == 6)
	{		
		GET_SINGLE(SoundManager)->PlayBGM(L"SND_BossSnake", -3000);
		_killsRequired = 1;
		SpawnObjectAtFarPos<BossSnake>(7, 15);

		if (!GET_SINGLE(SceneManager)->IsTrueEndingUnlocked)
		{
			_pendingBossMessages = {
				L"거대한 존재감이 느껴집니다..."
			};
		}
		else
		{
			_pendingBossMessages = {
				L"거대한 존재감이 느껴집니다...",
				L"이 상황을 언젠가 겪은 듯한 느낌이 듭니다..."
			};
		}

		_pendingBossMessage = true;  // 다음 프레임에 출력
		return;
	}

	// 12스테이지 진보스
	if (level == 12)
	{
		GET_SINGLE(SoundManager)->PlayBGM(L"SND_BossOctopus", -2700);

		_killsRequired = 1;
		SpawnObjectAtFarPos<BossOctopus>(7, 15);

		if (!GET_SINGLE(SceneManager)->IsTrueEndingUnlocked)
		{
			_pendingBossMessages = {
				L"압도적인 악의 존재감이 느껴집니다..."
			};
		}
		else
		{
			_pendingBossMessages = {
				L"거대한 악의 존재감이 느껴집니다...",
				L"누군가 당신과 함께하는 느낌이 듭니다..."
			};
		}

		_pendingBossMessage = true;
		return;
	}


	if (level <= 10)
	{
		// 초반 1~10 스테이지 : 빠르게 증가
		_killsRequired = 10 + (level - 1) * 20;
		//_killsRequired = 1;
	}
	else
	{
		// 11스테이지부터 : 선형 완만하게 증가
		_killsRequired = 200 + (level - 10) * 5;
		//_killsRequired = 1;
	}
	
	//ShowMessage({ L"스테이지 " + to_wstring(level) });
}

void DevScene::OnMonsterKilled(Creature* creature)
{
	// 노말보스 클리어 체크
	if (_stageLevel == 6)
	{
		GET_SINGLE(SceneManager)->IsNormalBossCleared = true;

		// 1회차
		if (GET_SINGLE(SceneManager)->IsTrueEndingUnlocked == false)
		{
			// 보스 잡으면 다시 원래 bgm
			GET_SINGLE(SoundManager)->PlayBGM(L"SND_BGM_Field", -2000);

			Player* player = FindPlayer();
			Stat& playerStat = player->GetStat();

			_messageQueue.push_back({
				L"거대한 뱀이 쓰러진다...",
				L"그러나 가슴 깊은 곳에서 작은 위화감이 스며든다.",
				L"이것은 단순한 적이 아니었던 것 같다.",
				L"보스의 힘이 흡수되는 것이 느껴진다..."
				});

			playerStat.maxHp += 100;
			_messageQueue.push_back({ L"최대체력이 100 증가합니다." });

			playerStat.maxMp += 50;
			_messageQueue.push_back({ L"최대마나가 50 증가합니다." });

			playerStat.attack += 10;
			_messageQueue.push_back({ L"공격력이 10 증가합니다." });

			playerStat.defence += 3;
			_messageQueue.push_back({ L"방어력이 3 증가합니다." });

			playerStat.hp = playerStat.maxHp;
			playerStat.mp = playerStat.maxMp;
		}
		else
		{
			// 보스 잡으면 다시 원래 bgm
			GET_SINGLE(SoundManager)->PlayBGM(L"SND_BGM_Field", -2000);

			// 2회차 이상
			Player* player = FindPlayer();
			Stat& playerStat = player->GetStat();
			
			_messageQueue.push_back({
				L"거대한 뱀이 쓰러진다...",
				L"무언가 이전에도 이 장면을 본 듯한 기시감이 스칠 때쯤—",
				L"쓰러져가던 거대한 뱀이 마지막 힘으로 고개를 들고, 당신과 눈을 맞춘다.",
				L"수호자의 힘이 당신과 공명합니다." });

			playerStat.maxHp += 1000;
			_messageQueue.push_back({L"최대체력이 1000 증가합니다." });

			player->IncreaseMaxMp(500);
			_messageQueue.push_back({ L"최대마나가 500 증가합니다." });

			playerStat.attack += 50;
			_messageQueue.push_back({ L"공격력이 50 증가합니다." });

			playerStat.defence += 20;
			_messageQueue.push_back({ L"방어력이 20 증가합니다." });

			if (player)
			{
				// 궁극기 언락
				player->UnlockUltimate();
				_messageQueue.push_back({ L"잊혀진 비전 개방 / V : 《원로기사단식 - 공적(空斫)창격》" });

				// 패시브 2개 언락
				player->_skillUnlocked[SKILL_MANA_RESONANCE] = true;
				player->_skillUnlocked[SKILL_VITAL_RESONANCE] = true;

				player->ShowUnlockMessage(SKILL_MANA_RESONANCE);
				player->ShowUnlockMessage(SKILL_VITAL_RESONANCE);
			}			

			if (!GET_SINGLE(SceneManager)->IsLevelLimitUnlocked)
			{
				GET_SINGLE(SceneManager)->IsLevelLimitUnlocked = true;

				_messageQueue.push_back({
				L"영혼의 격이 상승합니다.",
				L"[최대 레벨 제한 해금]"
					});
			}

			_messageQueue.push_back({
				L"그 순간, 던전 깊은 곳에서 낮게 울리는 분노의 진동이 감지된다...",
				L"무언가 고통에 몸부림치는 기척이 느껴진다."
				});
		}
	}

	if (_stageLevel == 12)
	{
		// 보스 잡으면 다시 원래 bgm
		GET_SINGLE(SoundManager)->PlayBGM(L"SND_BGM_Field", -2000);
		GET_SINGLE(SceneManager)->IsTrueBossDead = true;
		// 진엔딩
		if (GET_SINGLE(SceneManager)->IsTrueEndingUnlocked)
		{
			_messageQueue.push_back({
				L"마지막 어둠이 스러지고, 하이랄은 드디어 한숨을 돌린다...",
				L"언덕 위에서 마주한 평야엔 다시 바람이 흐르고, 잃어버린 빛이 세상을 물들인다.",
				L"고요속에— 당신은 새로운 길이 열리고 있음을 느낀다."
				});

			_pendingGameEnd = true;   // 엔딩 플래그 ON
			return;
		}
	}

	if (_stageCleared)
		return;  // 이미 클리어 상태라면 무시

	_killsThisStage++;

	if (_killsThisStage >= _killsRequired)
	{
		_stageCleared = true;
		ShowMessage({ L"스테이지 클리어!" });

		Player* player = FindPlayer();
		if (player)
		{
			Stat& st = player->GetStat();
			st.hp = st.maxHp;
			st.mp = st.maxMp;
		}

		// 포탈 활성화
		ActivateStagePortal();
		_pendingClearMonsters = true;
		//RemoveAllMonsters();
	}
	
}

void DevScene::ActivateStagePortal()
{
	_portalActive = true;
}

Vec2Int DevScene::GetClosestSurroundTile(Vec2Int center)
{
	static Vec2Int around[4] =
	{
		{0,-1}, {0,1}, {-1,0}, {1,0}
	};

	Vec2Int bestPos = center;
	float bestDist = FLT_MAX;

	// 1) 빈 칸 중에서 가장 가까운 것 찾기
	for (int i = 0; i < 4; i++)
	{
		Vec2Int p = center + around[i];

		// 이 칸이 Creature 없는 칸이면 후보
		if (CanGo(p) && GetCreatureAt(p) == nullptr)
		{
			float dist = (p - center).LengthSquared();
			if (dist < bestDist)
			{
				bestDist = dist;
				bestPos = p;
			}
		}
	}

	return bestPos; // 가장 가까운 빈 칸
}

Vec2Int DevScene::WorldToCell(Vec2 pos)
{
	Tilemap* tm = _tilemapActor->GetTilemap();
	int tile = tm->GetTileSize();

	Vec2 mapPos = _tilemapActor->GetPos(); // 타일맵 좌표 (중심)

	// 셀 좌표 계산
	int x = (int)((pos.x - mapPos.x) / tile);
	int y = (int)((pos.y - mapPos.y) / tile);

	return Vec2Int(x, y);
}
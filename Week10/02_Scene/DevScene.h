#pragma once
#include "Scene.h"
#include <type_traits>
#include "Monster.h"
#include "Player.h"

class Actor;
class Creature;
class Player;
class GameObject;
class UI;
class SpriteActor;
class TilemapActor;

enum class MapType
{
	Basic,
	Fire,
	Ice,
	Poison
};

struct PQNode
{
	PQNode(int32 cost, Vec2Int pos) : cost(cost), pos(pos) {}

	bool operator<(const PQNode& other) const { return cost < other.cost; }
	bool operator>(const PQNode& other) const { return cost > other.cost; }

	int32 cost;
	Vec2Int pos;
};

struct MonsterSpawnRule
{
	MonsterType type;									// 어떤 몬스터인지
	std::function<int(int)> GetDesired;					// (stage) -> 원하는 마리 수
	std::function<int()> GetCurrent;					// 현재 씬에 몇 마리 있는지
	std::function<void()> SpawnOne;						// 몬스터 1마리 스폰하는 함수
	std::function<int(int)> GetMaxDesired = nullptr;	// 스테이지별로 최대 몬스터수 제한 함수

	float spawnDelay = 0.5f;   // 몇 초마다 한 마리 생성할지
	float spawnTimer = 0.f;    // 다음 스폰까지 남은 시간
	int maxDesired = 999999;
};

class DevScene : public Scene
{
	using Super = Scene;
public:
	DevScene();
	virtual ~DevScene() override;

	virtual void Init() override;
	virtual void Update() override;
	virtual void Render(HDC hdc) override;

	virtual void AddActor(Actor* actor) override;
	virtual void RemoveActor(Actor* actor) override;

	void LoadMap();
	void LoadPlayer();
	void LoadMonster();
	void LoadProjectiles();
	void LoadEffect();
	void LoadItem();
	void LoadTilemap();

	template<typename T>
	T* SpawnObject(Vec2Int pos)
	{
		auto isGameObject = std::is_convertible_v<T*, GameObject*>;
		assert(isGameObject);

		T* ret = new T();
		ret->SetCellPos(pos, true);
		AddActor(ret);

		ret->BeginPlay();

		return ret;
	}

	template<typename T>
	T* SpawnObjectAtRandomPos()
	{
		Vec2Int randPos = GetRandomEmptyCellPos();
		return SpawnObject<T>(randPos);
	}

	// 플레이어 주변을 제외한 곳에 소환
	template<typename T>
	T* SpawnObjectAtFarPos(int avoidRadius = 8, int maxRadius = 20)
	{
		Player* player = FindPlayer();
		if (!player)
			return nullptr;

		Vec2Int playerPos = player->GetCellPos();

		while (true)
		{
			Vec2Int randPos = GetRandomEmptyCellPos();

			int dx = randPos.x - playerPos.x;
			int dy = randPos.y - playerPos.y;

			int distSquared = dx * dx + dy * dy;

			// 최소 거리 미만이면 다시 뽑기
			if (distSquared < avoidRadius * avoidRadius)
				continue;

			// 최대 거리 초과하면 다시 뽑기
			if (distSquared > maxRadius * maxRadius)
				continue;

			return SpawnObject<T>(randPos);
		}
	}

	Player* FindClosestPlayer(Vec2Int pos);
	Player* FindPlayer();

	// 콜리전 및 길찾기
	bool FindPath(Creature* creature, Vec2Int src, Vec2Int dest, vector<Vec2Int>& path, int32 maxDepth = 7);
	bool CanGo(Vec2Int cellPos);
	Vec2 ConvertPos(Vec2Int cellPos);
	bool IsInsideSafeZone(Vec2Int pos);
	Vec2Int GetRandomEmptyCellPos();

	// 메세지
	bool _messageActive = false;
	bool _waitMessageBeforeEnd = false;
	bool IsMessageActive() const { return _messageActive; }
	void SetMessageActive(bool b) { _messageActive = b; }
	void ShowMessage(const vector<wstring>& msgs, float speed = 0.03f);
	void OnMessageClosed();

	// 인벤토리
	bool _infoOpen = false;
	void OpenInfoUI();
	bool IsInfoOpen() const { return _infoOpen; }
	void SetInfoOpen(bool open) { _infoOpen = open; }

	// 궁극기
	void EnablePostEffect(bool on);
	void NotifySpearResume();

	// 맵
	void ChangeMap(MapType type);
	Vec2Int GetMapStartPos(MapType type);
	MapType GetNextMapType();
	void ClearMapObjects();
	void ApplyMapDebuff();
	float _mapDebuffTimer = 0.f;		// 맵 디버프

	// 몬스터
	void InitStage(int level);
	void OnMonsterKilled(Creature* creature);
	void ActivateStagePortal();
	int GetStageLevel() const { return _stageLevel; }
	int GetKillsThisStage() const { return _killsThisStage; }
	int GetKillsRequired() const { return _killsRequired; }

	Vec2Int WorldToCell(Vec2 pos);

	TilemapActor* GetTilemapActor() { return _tilemapActor; }
	Vec2Int GetClosestSurroundTile(Vec2Int center);

	vector<Actor*>& GetActors(int layer) { return _actors[layer]; }
	void ClearAllMessages();

	// 슬로우 모션
	void SlowMotion(float duration, float factor);
	bool IsSlowMotion() const { return _slowTime > 0.f; }
	float GetSlowFactor() const { return _slowFactor; }
	float _slowTime = 0.f;
	float _slowFactor = 1.f;

	int _killsRequired = 15;         // 스테이지 클리어 필요 처치 몬스터 수
	int _killsThisStage = 0;         // 이번 스테이지에서 잡은 몬스터 수


private:
	bool _pendingGameEnd = false;	// 게임 종료

	class TilemapActor* _tilemapActor = nullptr;
	
	SpriteActor* _background = nullptr;
	MapType _currentMap = MapType::Basic;

	// 흑백 + 왜곡
	void RenderGrayDistortion(HDC hdc);
	bool _postEffectActive = false;

	// 몬스터
	void TickMonsterSpawn();         // 몬스터 소환
	void InitMonsterSpawns();		 // 몬스터 소환 초기화

	std::map<MonsterType, int32> _monsterCountByType;	// 몬스터 종류별 카운터 맵
	int32 _monsterCount = 0;

	std::vector<MonsterSpawnRule> _monsterSpawns;


	int _stageLevel = 1;             // 현재 스테이지
	
	
	bool _stageCleared = false;      // 스테이지가 클리어 여부
	bool _portalActive = false;		 // 포탈 활성화
	bool _wasOnPortal = false;		 // 포탈위에 있을때 반복메세지 출력 방지
	bool _pendingClearMonsters = false;
	void RemoveAllMonsters();

	Vec2Int _playerStartPos = { 33, 36 };
	int _safeRadius = 5;

	vector<wstring> _pendingMapMessage;
	vector<wstring> _pendingBossMessages;
	bool _pendingMessage = false;
	bool _pendingBossMessage = false;
	bool _waitOneFrameMap = false;			// 메세지 출력 지연
	bool _waitOneFrameBoss = false;
	vector<vector<wstring>> _messageQueue;  // 메세지 대기 큐
		
	bool _waitFirstFrameMessage = false;
	vector<wstring> _firstMessages;

};
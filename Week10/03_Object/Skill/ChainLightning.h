#pragma once
#include "Actor.h"
#include "Creature.h"

struct LightningLine
{
	vector<Vec2> points;   // 지그재그 형태의 라인
};

class ChainLightning : public Actor
{
	using Super = Actor;

public:
	ChainLightning();
	virtual ~ChainLightning() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	void SetOwner(Creature* owner) { _owner = owner; }
	void SetMaxHits(int count) { _maxHits = count; }
	void SetMaxDistance(float dist) { _maxDistance = dist; }
	bool IsValidTarget(Creature* target);

private:
	
	LightningLine CreateLightningSegment(Vec2 start, Vec2 end);
	Creature* FindNextTarget(Vec2 currentPos);

	Creature* _owner = nullptr;
	vector<Creature*> _targets;
	vector<LightningLine> _lines;

	int _maxHits = 14;				// 최대 타격 몬스터 수
	float _maxDistance = 300.f;		// 체인 범위

	float _lifeTime = 0.3f;
	float _elapsed = 0.f;

	float _damageScale = 1.2f;     // 첫 타격 100%
	float _decay = 0.95f;           // 타격마다 5퍼 감소

	HPEN _lightningPen = nullptr;
	int _currentHitIndex = 0;
	float _hitTimer = 0.f;
		
};
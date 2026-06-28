#pragma once
#include "FlipbookActor.h"

class GameObject : public FlipbookActor
{
	using Super = FlipbookActor;

public:
	GameObject();
	virtual ~GameObject() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	virtual void TickIdle() {}
	virtual void TickMove() {}
	virtual void TickSkill() {}

	void SetState(ObjectState state);
	void SetDir(Dir dir);

	virtual void UpdateAnimation() {}

	bool HasReachedDest();
	
	Dir GetLookAtDir(Vec2Int cellPos);

	void SetCellPos(Vec2Int cellPos, bool teleport = false);
	Vec2Int GetCellPos() const { return _cellPos; }
	Vec2Int GetFrontCellPos();

	int64 GetObjectID() { return _objectID; }
	void SetObjectID(int64 id) { _objectID = id; }

	Dir GetDir() const { return _dir; }

protected:
	virtual bool CanGo(Vec2Int cellPos);

	int64 _objectID = 0;
	Vec2Int _cellPos = {};
	Vec2 _speed = {};
	Dir _dir = DIR_DOWN;
	ObjectState _state = ObjectState::Idle;
};


#pragma once
#include "Actor.h"
#include "Sprite.h"
#include "Creature.h"

enum class SpearState
{
	WaitingMessage,   // 메시지 출력 중
	Flying,           // 날아가는 중
	AfterDelay		  // 후폭풍 대기
};

class HolySpear : public Actor
{
	using Super = Actor;

public:
	HolySpear();
	virtual ~HolySpear() override {}

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	void SetOwner(Creature* owner) { _owner = owner; }
	void SetDir(Dir dir) { _dir = dir; }

	void OnMessageFinished();

	void RenderLightBeam(HDC hdc);

private:
	Creature* _owner = nullptr;
	Sprite* _sprite = nullptr;

	Dir _dir = DIR_UP;
	float _speed = 10000.f;
	float _life = 0.5f;
	float _elapsed = 0.f;

	// 창 데미지
	float _damage = 0.f;

	SpearState _state = SpearState::WaitingMessage;
	Vec2 _impactPos = { 0, 0 }; // 후폭풍 생성 위치

	vector<Vec2> _trail;			// 잔상
	Vec2 _trailOffset = { 0, 0 };	// 잔상 위치 조정

	float _flashAlpha = 0.f;
	std::unordered_set<Creature*> _hitTargets;
	
};

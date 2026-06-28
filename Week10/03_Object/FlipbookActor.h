#pragma once
#include "Actor.h"

class Flipbook;

class FlipbookActor : public Actor
{
	using Super = Actor;
public:
	FlipbookActor();
	virtual ~FlipbookActor() override;

	virtual void BeginPlay() override;
	virtual void Tick() override;
	virtual void Render(HDC hdc) override;

	void SetFlipbook(Flipbook* flipbook);
	void Reset();

	bool IsAnimationEnded();

	void SetScale(float scaleX, float scaleY)
	{
		_scaleX = scaleX;
		_scaleY = scaleY;
	}

	void SetScaleSize(float a, float b)
	{
		_scaleX *= a;
		_scaleY *= b;
	}

	float GetScaleX() const { return _scaleX; }
	float GetScaleY() const { return _scaleY; }

	

protected:
	Flipbook* _flipbook = nullptr;
	float _sumTime = 0.f;
	int32 _idx = 0;

	float _scaleX = 1.f;
	float _scaleY = 1.f;
};


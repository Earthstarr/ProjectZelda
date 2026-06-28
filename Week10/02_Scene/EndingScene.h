#pragma once
#include "Scene.h"

class EndingScene : public Scene
{
public:
    EndingScene() {}
    virtual ~EndingScene() override {}

    virtual void Init() override;
    virtual void Update() override;
    virtual void Render(HDC hdc) override;

private:
    bool _blink = false;
    float _timer = 0.f;

    float _enterLockTimer = 5.f;
    bool _enterEnabled = false;

};
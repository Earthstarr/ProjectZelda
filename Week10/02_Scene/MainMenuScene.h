#pragma once
#include "Scene.h"

class MainMenuScene : public Scene
{
public:
    MainMenuScene() {}
    virtual ~MainMenuScene() override {}

    virtual void Init() override;
    virtual void Update() override;
    virtual void Render(HDC hdc) override;

private:
    bool _blink = false;
    float _timer = 0.f;
};
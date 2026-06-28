#pragma once
#include "Actor.h"

class DangerZoneActor : public Actor
{
public:
    DangerZoneActor();

    void SetSize(Vec2Int size) { _size = size; }
    void SetColor(COLORREF col) { _color = col; }

    virtual void Tick() override;
    virtual void Render(HDC hdc) override;

private:
    float _life = 0.5f;
    COLORREF _color = RGB(255, 0, 0);
    Vec2Int _size = { 48, 48 };
};

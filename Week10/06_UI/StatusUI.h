#pragma once
#include "Actor.h"
#include "Player.h"

class StatusUI : public Actor
{
    using Super = Actor;

public:
    StatusUI();
    virtual ~StatusUI() override {}

    virtual void Tick() override;
    virtual void Render(HDC hdc) override;

    void SetPlayer(Player* player) { _player = player; }

    void DrawOutlinedText(HDC hdc, int x, int y, const wchar_t* text, COLORREF textColor);
    void DrawOutlinedText2(HDC hdc, int x, int y, const wstring& text, COLORREF fillColor);

private:
    Player* _player = nullptr;

    int _barWidth = 200;    // HP MP bar width
    int _barHeight = 20;    // bar height
};

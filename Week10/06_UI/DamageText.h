#pragma once
#include "Actor.h"

class DamageText : public Actor
{
    using Super = Actor;

public:
    
    virtual ~DamageText() override {}

    virtual void BeginPlay() override;
    virtual void Tick() override;
    virtual void Render(HDC hdc) override;

    DamageText(int dmg) : _damage(dmg) {}
    DamageText(const std::wstring& text) : _text(text) {}

    void SetColor(COLORREF color) { _color = color; }
    void SetFontSize(int size) { _fontSize = size; }
    void SetShrinkFont(int startSize, int endSize)
    {
        _fontSize = (float)startSize;
        _fontSizeEnd = (float)endSize;
        _useShrink = true;
    }

private:
    std::wstring _text = L"";
    int _damage = 0;
    float _lifeTime = 0.8f;   // 0.8초 후 사라짐
    float _elapsed = 0.f;
    float _riseSpeed = 60.f;  // 위로 떠오르는 속도
    COLORREF _color = RGB(255, 50, 50); // 텍스트 색
    float _fontSize = 32.f;      // 기본 글자 크기
    float _fontSizeEnd = 32.f;   // 줄어들 목표 크기
    bool _useShrink = false;     // 축소 애니메이션 여부
};

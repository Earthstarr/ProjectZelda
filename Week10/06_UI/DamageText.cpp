#include "pch.h"
#include "DamageText.h"
#include "TimeManager.h"
#include "SceneManager.h"
#include "Scene.h"

void DamageText::BeginPlay()
{
    Super::BeginPlay();
}

void DamageText::Tick()
{
    Super::Tick();

    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

    // 폰트 축소 애니메이션
    if (_useShrink)
    {
        float shrinkSpeed = 70.f;

        if (_fontSize > _fontSizeEnd)
        {
            _fontSize -= shrinkSpeed * deltaTime;
            if (_fontSize < _fontSizeEnd)
                _fontSize = _fontSizeEnd;
        }
    }

    // 위로 조금씩 떠오르기
    _pos.y -= _riseSpeed * deltaTime;

    // 시간 지나면 삭제
    _elapsed += deltaTime;
    if (_elapsed >= _lifeTime)
    {
        Scene* scene = GET_SINGLE(SceneManager)->GetCurrentScene();
        if (scene)
            scene->RemoveActor(this);
    }
}

void DamageText::Render(HDC hdc)
{
    Super::Render(hdc);

    Vec2 cam = GET_SINGLE(SceneManager)->GetCameraPos();
    int screenX = (int)(_pos.x - (cam.x - GWinSizeX / 2));
    int screenY = (int)(_pos.y - (cam.y - GWinSizeY / 2));

    // --- 데미지 텍스트 폰트 설정 ---
    HFONT font = CreateFontW(
        (int)_fontSize, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
        L"맑은 고딕"
    );

    HFONT oldFont = (HFONT)SelectObject(hdc, font);

    // --- 텍스트 출력 ---
    SetTextColor(hdc, _color);
    SetBkMode(hdc, TRANSPARENT);

    if (!_text.empty())
    {
        TextOutW(hdc, screenX, screenY, _text.c_str(), _text.length());
    }
    else
    {
        wchar_t buffer[16];
        swprintf_s(buffer, L"%d", _damage);
        TextOutW(hdc, screenX, screenY, buffer, wcslen(buffer));
    }

    // --- 폰트 복구 ---
    SelectObject(hdc, oldFont);
    DeleteObject(font);
}


#include "pch.h"
#include "InfoUI.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "PlayerSkillData.h"
#include "DevScene.h"

static COLORREF GetRarityColor(SkillRarity rarity)
{
    switch (rarity)
    {
    case SkillRarity::Common:     return RGB(220, 220, 220);
    case SkillRarity::Rare:       return RGB(70, 180, 255);
    case SkillRarity::Epic:       return RGB(180, 70, 255);
    case SkillRarity::Legendary:  return RGB(255, 170, 0);
    case SkillRarity::Ultimate:   return RGB(255, 60, 60);
    }
    return RGB(255, 255, 255);
}

InfoUI::InfoUI()
{
    SetLayer(LAYER_UI);
    SetFixed(true);
}

void InfoUI::Tick()
{
    if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::I))
    {
        _closed = true;

        Scene* scene = GET_SINGLE(SceneManager)->GetCurrentScene();
        if (DevScene* dev = dynamic_cast<DevScene*>(scene))
        {
            dev->SetMessageActive(false);
            dev->SetInfoOpen(false);
        }

        scene->RemoveActor(this);
        return;
    }

    if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::WheelUp))
    {
        _scrollOffset -= 40;
        if (_scrollOffset < 0) _scrollOffset = 0;
    }

    if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::WheelDown))
    {
        _scrollOffset += 40;
        if (_scrollOffset > _maxScroll) _maxScroll = _scrollOffset;
    }
}

void InfoUI::Render(HDC hdc)
{
    if (_player == nullptr) return;

    int x = 200;
    int y = 100;
    int w = 1200;
    int h = 700;

    // 기존 클리핑 저장
    HRGN oldClip = CreateRectRgn(0, 0, 0, 0);
    int hasOld = GetClipRgn(hdc, oldClip);

    // ----- 클리핑 영역 -----
    HRGN clip = CreateRectRgn(x, y, x + w, y + h);
    SelectClipRgn(hdc, clip);
    DeleteObject(clip);

    // ----- 패널 배경 -----
    HBRUSH hbrush = CreateSolidBrush(RGB(20, 20, 20));
    RECT rect = { x, y, x + w, y + h };
    FillRect(hdc, &rect, hbrush);
    DeleteObject(hbrush);

    // ----- 폰트 -----
    HFONT titleFont = CreateFontW(26, 0, 0, 0, FW_BOLD,
        FALSE, FALSE, FALSE, HANGEUL_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH, L"맑은 고딕");

    HFONT descFont = CreateFontW(24, 0, 0, 0, FW_NORMAL,
        FALSE, FALSE, FALSE, HANGEUL_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH, L"맑은 고딕");

    HFONT oldFont = (HFONT)SelectObject(hdc, titleFont);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));

    int tx = x + 40;
    int ty = y + 30 - _scrollOffset;

    // ----- 제목 -----
    TextOutW(hdc, tx, ty, L"[플레이어 정보]", 9);
    ty += 60;

    // ----- 플레이어 스탯 -----
    Stat& playerStat = _player->GetStat();
    auto Print = [&](const wchar_t* label, float value, bool isFloat = false)
        {
            wstring str;

            if (isFloat)
                str = format(L"{} : {:.1f}", label, value);   // 소수점 1자리
            else
                str = format(L"{} : {}", label, (int)value);  // 정수 출력

            TextOutW(hdc, tx, ty, str.c_str(), str.length());
            ty += 40;
        };

    Print(L"레벨", playerStat.level);
    Print(L"공격력", playerStat.attack, true);
    Print(L"방어력", playerStat.defence, true);
    Print(L"이동속도", playerStat.speed, true);
    Print(L"치명타 확률", playerStat.critical * 100, true);

    ty += 20;
    SelectObject(hdc, descFont);        // 설명용 작은 폰트
    SetTextColor(hdc, RGB(230, 230, 230));

    TextOutW(hdc, tx, ty, L"A : 칼을 휘둘러 공격", 13);
    ty += 35;
    TextOutW(hdc, tx, ty, L"S : 화살을 발사해 공격", 14);
    ty += 35;
    TextOutW(hdc, tx, ty, L"Space : 전방 10칸을 탐색하여 빈공간으로 텔레포트", 31);
    ty += 35;
    HFONT bigFont = CreateFontW(
        32, 0, 0, 0, FW_BOLD,
        FALSE, FALSE, FALSE,
        HANGEUL_CHARSET,
        OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH, L"맑은 고딕");

    HFONT oldFont2 = (HFONT)SelectObject(hdc, bigFont);
    SetTextColor(hdc, RGB(255, 255, 255));

    TextOutW(hdc, tx, ty, L"[스킬]", 4);
    ty += 45;

    // 폰트 복구
    SelectObject(hdc, oldFont2);
    DeleteObject(bigFont);
    ty += 40;

    // ----- 스킬 리스트 -----
    for (auto& skill : _skills)
    {
        SetTextColor(hdc, GetRarityColor(skill.rarity));
        SelectObject(hdc, titleFont);

        wstring title = format(L"{} ", skill.name);
        TextOutW(hdc, tx, ty, title.c_str(), title.length());
        ty += 35;

        SelectObject(hdc, descFont);
        SetTextColor(hdc, RGB(230, 230, 230));

        // 높이 측정 RECT
        RECT rc = { tx + 20, ty, x + w - 60, ty + 300 };
        DrawTextW(hdc, skill.desc, -1, &rc, DT_WORDBREAK | DT_CALCRECT);

        int textHeight = rc.bottom - rc.top;

        // 실제 출력
        RECT rcDraw = { tx + 20, ty, x + w - 60, ty + textHeight };
        DrawTextW(hdc, skill.desc, -1, &rcDraw, DT_WORDBREAK);

        ty += textHeight + 30;  // 스킬간 간격
    }

    // ----- 스크롤 최대치 계산 -----
    int contentHeight = ty - y;
    int visibleHeight = h;
    _maxScroll = max(0, contentHeight - visibleHeight);

    // 폰트 복구
    SelectObject(hdc, oldFont);
    DeleteObject(titleFont);
    DeleteObject(descFont);

    if (hasOld == 1)
        SelectClipRgn(hdc, oldClip);
    else
        SelectClipRgn(hdc, NULL);

    DeleteObject(oldClip);
}

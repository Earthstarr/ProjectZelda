#include "pch.h"
#include "StatusUI.h"
#include "Player.h"
#include "CameraComponent.h"
#include "TimeManager.h"
#include "DevScene.h"
#include "SceneManager.h"

StatusUI::StatusUI()
{
    
}

void StatusUI::Tick()
{
    Super::Tick();
}

void StatusUI::Render(HDC hdc)
{
    DevScene* dev = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
    if (dev == nullptr)
        return;

    if (_player == nullptr)
        return;
    
    Stat& playerStat = _player->GetStat();

    // 폰트적용
    static HFONT hFont = CreateFontW(
        26, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS,
        L"Malgun Gothic"
    );

    HFONT oldFont = (HFONT)SelectObject(hdc, hFont);

    // 현재 클라이언트 크기 구하기
    HWND hwnd = GET_SINGLE(SceneManager)->GetHwnd();
    RECT rc;
    GetClientRect(hwnd, &rc);

    int clientWidth = rc.right - rc.left;
    int margin = 20;

    // 스테이지 목표 킬수 devscene에서 가져오기
    int stage = dev->GetStageLevel();
    int killed = dev->GetKillsThisStage();
    int need = dev->GetKillsRequired();

    // UI 정렬 기준
    int x = 20;
    int levelY = 10;
    int hpY = 60;
    int hpTextY = hpY - 25;
    int mpY = 110;
    int mpTextY = mpY - 25;
    int stageTextY = 160;
    int infoX = clientWidth - 350;   // 오른쪽에서 350px 왼쪽
    int stageY = 10;
    int monsterY = 50;

    // 스테이지 클리어 목표 킬수
    DrawOutlinedText2(
        hdc,
        infoX,
        stageY,
        std::format(L"Stage {}", stage),
        RGB(255, 255, 255)
    );

    DrawOutlinedText2(
        hdc,
        infoX,
        monsterY,
        std::format(L"남은 몬스터의 수 : {} / {}", killed, need),
        RGB(255, 255, 255)
    );

    // HP 퍼센트
    float hpRatio = (float)playerStat.hp / playerStat.maxHp;
    float mpRatio = (float)playerStat.mp / playerStat.maxMp;

    int hpFill = (int)(_barWidth * hpRatio);
    int mpFill = (int)(_barWidth * mpRatio);

    // HP 바(빨강)
    HBRUSH hpBg = CreateSolidBrush(RGB(80, 0, 0));
    HBRUSH hpFillBrush = CreateSolidBrush(RGB(255, 0, 0));

    RECT hpRect = { x, hpY, x + _barWidth, hpY + _barHeight };
    RECT hpRectFill = { x, hpY, x + hpFill, hpY + _barHeight };

    FillRect(hdc, &hpRect, hpBg);
    FillRect(hdc, &hpRectFill, hpFillBrush);

    DeleteObject(hpBg);
    DeleteObject(hpFillBrush);

    // MP 바(파랑)
    HBRUSH mpBg = CreateSolidBrush(RGB(0, 0, 80));
    HBRUSH mpFillBrush = CreateSolidBrush(RGB(0, 0, 255));

    RECT mpRect = { x, mpY, x + _barWidth, mpY + _barHeight };
    RECT mpRectFill = { x, mpY, x + mpFill, mpY + _barHeight };

    FillRect(hdc, &mpRect, mpBg);
    FillRect(hdc, &mpRectFill, mpFillBrush);

    DeleteObject(mpBg);
    DeleteObject(mpFillBrush);

    
    SetBkMode(hdc, TRANSPARENT);

    // 텍스트 출력
    DrawOutlinedText2(hdc, x, levelY, std::format(L"Level {}  ({} / {})", playerStat.level, playerStat.exp, playerStat.RemainExp), RGB(255, 255, 255));
    DrawOutlinedText2(
        hdc,
        x,
        hpTextY,
        std::format(L"HP  {:.1f} / {:.1f}", playerStat.hp, playerStat.maxHp),
        RGB(255, 255, 255)
    );

    DrawOutlinedText2(
        hdc,
        x,
        mpTextY,
        std::format(L"MP  {:.1f} / {:.1f}", playerStat.mp, playerStat.maxMp),
        RGB(255, 255, 255)
    );
    int statY = mpTextY + 60;
    DrawOutlinedText2(
        hdc,
        x,
        statY,
        std::format(L"공격력 : {:.1f}   방어력 : {:.1f}", playerStat.attack, playerStat.defence),
        RGB(255, 255, 255)
    );
    SelectObject(hdc, oldFont);
}

void StatusUI::DrawOutlinedText(HDC hdc, int x, int y, const wchar_t* text, COLORREF textColor)
{
    // 아웃라인 색
    COLORREF outlineColor = RGB(0, 0, 0);

    // 테두리 오프셋 8방향
    int offset[8][2] =
    {
        {-1, 0}, {1, 0}, {0, -1}, {0, 1},
        {-1,-1}, {-1, 1}, {1,-1}, {1, 1}
    };

    // 테두리 그리기
    SetTextColor(hdc, outlineColor);
    for (int i = 0; i < 8; i++)
    {
        TextOut(hdc, x + offset[i][0], y + offset[i][1], text, (int)wcslen(text));
    }

    // 본문(중앙) 그리기
    SetTextColor(hdc, textColor);
    TextOut(hdc, x, y, text, (int)wcslen(text));
}

void StatusUI::DrawOutlinedText2(HDC hdc, int x, int y, const wstring& text, COLORREF fillColor)
{
    // 테두리용 색
    COLORREF outline = RGB(0, 0, 0);

    // 테두리 1픽셀씩 총 8방향 출력
    SetTextColor(hdc, outline);
    SetBkMode(hdc, TRANSPARENT);
    TextOutW(hdc, x - 1, y, text.c_str(), (int)text.length());
    TextOutW(hdc, x + 1, y, text.c_str(), (int)text.length());
    TextOutW(hdc, x, y - 1, text.c_str(), (int)text.length());
    TextOutW(hdc, x, y + 1, text.c_str(), (int)text.length());
    TextOutW(hdc, x - 1, y - 1, text.c_str(), (int)text.length());
    TextOutW(hdc, x + 1, y - 1, text.c_str(), (int)text.length());
    TextOutW(hdc, x - 1, y + 1, text.c_str(), (int)text.length());
    TextOutW(hdc, x + 1, y + 1, text.c_str(), (int)text.length());

    // 본문 글자 출력
    SetTextColor(hdc, fillColor);
    TextOutW(hdc, x, y, text.c_str(), (int)text.length());
}
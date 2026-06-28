#include "pch.h"
#include "MessageUI.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "SceneManager.h"
#include "Scene.h"
#include "DevScene.h"

MessageUI::MessageUI()
{
    SetLayer(LAYER_UI);
    SetFixed(true);
}

void MessageUI::SetMessages(const vector<wstring>& msgs)
{
    _messages = msgs;
    _index = 0;
    _typingCount = 0;
    _timer = 0.f;
    _finished = false;
}

void MessageUI::Tick()
{
    Super::Tick();

    if (_finished)
        return;

    float dt = GET_SINGLE(TimeManager)->GetDeltaTime();

    // 현재 문장 가져오기
    const wstring& curMsg = _messages[_index];

    // 타이핑 중이면 한 글자씩 증가
    if (_typingCount < curMsg.size())
    {
        _timer += dt;
        if (_timer >= _delay)
        {
            _timer = 0.f;
            _typingCount++;
        }
        return;
    }

    // 타이핑 이후 스페이스바 입력을 기다리기
    if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::SpaceBar))
    {
        _index++;

        if (_index >= _messages.size())
        {
            // 메시지 종료
            _finished = true;

            // UI 제거
            Scene* scene = GET_SINGLE(SceneManager)->GetCurrentScene();

            // 게임 재개 신호 전달
            if (DevScene* devscene = dynamic_cast<DevScene*>(scene))
            {
                devscene->SetMessageActive(false);
                devscene->NotifySpearResume();

                devscene->OnMessageClosed();
            }

            scene->RemoveActor(this);

            return;
        }

        // 다음 문장 시작
        _typingCount = 0;
        _timer = 0.f;
    }
}

void MessageUI::Render(HDC hdc)
{
    if (_finished)
        return;

    const wstring& msg = _messages[_index];
    wstring visible = msg.substr(0, _typingCount);

    int boxX = 100, boxY = 650;
    int boxW = 1400, boxH = 200;

    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, boxW, boxH);
    HBITMAP oldBmp = (HBITMAP)SelectObject(memDC, bmp);

    // ──────────────────────────
    // ① memDC에는 배경만 그린다
    // ──────────────────────────
    HBRUSH brush = CreateSolidBrush(RGB(0, 0, 0));
    RECT rc = { 0, 0, boxW, boxH };
    FillRect(memDC, &rc, brush);
    DeleteObject(brush);

    // ──────────────────────────
    // ② 배경만 AlphaBlend로 출력
    // ──────────────────────────
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 160, 0 };
    AlphaBlend(hdc, boxX, boxY, boxW, boxH,
        memDC, 0, 0, boxW, boxH, bf);

    // ──────────────────────────
    // ③ 텍스트는 hdc에 직접 출력 (투명도 적용 X)
    // ──────────────────────────
    HFONT font = CreateFontW(
        32, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        HANGEUL_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        ANTIALIASED_QUALITY, DEFAULT_PITCH | FF_DONTCARE, L"맑은 고딕");
    HFONT oldFont = (HFONT)SelectObject(hdc, font);

    SetBkMode(hdc, TRANSPARENT);
    SetTextColor(hdc, RGB(255, 255, 255));
    TextOutW(hdc, boxX + 40, boxY + 40, visible.c_str(), visible.length());

    SelectObject(hdc, oldFont);
    DeleteObject(font);

    // 메모리 DC 정리
    SelectObject(memDC, oldBmp);
    DeleteObject(bmp);
    DeleteDC(memDC);
}

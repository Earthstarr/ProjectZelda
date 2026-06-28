#include "pch.h"
#include "DangerZoneActor.h"
#include "SceneManager.h"
#include "TimeManager.h"
#include "Utils.h"
#include "Scene.h"

DangerZoneActor::DangerZoneActor()
{
    SetLayer(LAYER_EFFECT);
}

void DangerZoneActor::Tick()
{
    _life -= GET_SINGLE(TimeManager)->GetDeltaTime();
    if (_life <= 0)
        GET_SINGLE(SceneManager)->GetCurrentScene()->RemoveActor(this);
}

void DangerZoneActor::Render(HDC hdc)
{
    Vec2 camera = GET_SINGLE(SceneManager)->GetCameraPos();
    Vec2 pos = GetPos();
    pos.x -= (camera.x - GWinSizeX / 2);
    pos.y -= (camera.y - GWinSizeY / 2);

    int w = _size.x;
    int h = _size.y;

    // 1) 메모리 DC 생성
    HDC memDC = CreateCompatibleDC(hdc);
    HBITMAP bitmap = CreateCompatibleBitmap(hdc, w, h);
    HBITMAP oldBitmap = (HBITMAP)SelectObject(memDC, bitmap);

    // 2) 반투명 색으로 먼저 채우기
    HBRUSH brush = CreateSolidBrush(_color);
    RECT rc = { 0, 0, w, h };
    FillRect(memDC, &rc, brush);

    DeleteObject(brush);

    // 3) 목적지 좌표 설정
    int x = (int)(pos.x - w / 2);
    int y = (int)(pos.y - h / 2);

    // 4) AlphaBlend로 화면에 그리기
    BLENDFUNCTION bf = {};
    bf.BlendOp = AC_SRC_OVER;
    bf.SourceConstantAlpha = 120;
    bf.AlphaFormat = 0;

    AlphaBlend(hdc, x, y, w, h, memDC, 0, 0, w, h, bf);

    // 정리
    SelectObject(memDC, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memDC);
}



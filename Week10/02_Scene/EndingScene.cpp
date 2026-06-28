#include "pch.h"
#include "EndingScene.h"
#include "SceneManager.h"
#include "InputManager.h"
#include "TimeManager.h"
#include "ResourceManager.h"
#include "SpriteActor.h"
#include "Sprite.h"
#include "SoundManager.h"

void EndingScene::Init()
{
    //Scene::Init();

    GET_SINGLE(SceneManager)->SetCameraPos(Vec2(GWinSizeX / 2, GWinSizeY / 2));
    // 배경 로드
    GET_SINGLE(ResourceManager)->LoadTexture(L"ZeldaTureEndingScene", L"Sprite\\Map\\ZeldaTureEndingScene.bmp");
    GET_SINGLE(ResourceManager)->CreateSprite(L"ZeldaTureEndingScene", GET_SINGLE(ResourceManager)->GetTexture(L"ZeldaTureEndingScene"));
    //GET_SINGLE(SceneManager)->SetCameraPos(Vec2(400, 300));

    Sprite* sprite = GET_SINGLE(ResourceManager)->GetSprite(L"ZeldaTureEndingScene");
    SpriteActor* background = new SpriteActor();
    background->SetSprite(sprite);
    background->SetLayer(LAYER_BACKGROUND);
    const Vec2Int size = sprite->GetSize();
    background->SetPos(Vec2(GWinSizeX / 2, GWinSizeY / 2));
    AddActor(background);

    GET_SINGLE(SoundManager)->PlayBGM(L"SND_BGM_Ending", -3000);

    Scene::Init();
}

void EndingScene::Update()
{
    Scene::Update();

    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

    // 5초 동안 입력 잠금
    if (!_enterEnabled)
    {
        _enterLockTimer -= deltaTime;
        if (_enterLockTimer <= 0.f)
            _enterEnabled = true;

        return;
    }

    // 엔터 입력 시 MainMenu 시작
    if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::Enter))
    {
        GET_SINGLE(SceneManager)->IsTrueBossDead = false;
        GET_SINGLE(SceneManager)->RequestSceneChange(SceneType::MainMenu);
    }

    // "Press Enter" 깜빡이기용
    float delta = GET_SINGLE(TimeManager)->GetDeltaTime();
    _timer += delta;
    if (_timer > 1.f)
    {
        _timer = 0.f;
        _blink = !_blink;
    }
}

void EndingScene::Render(HDC hdc)
{
    Scene::Render(hdc);

    if (!_enterEnabled)
        return;

    if (_blink)
    {
        // ----- 큰 폰트 생성 -----
        HFONT hFont = CreateFontW(
            32, 0, 0, 0,
            FW_BOLD,           // 굵기 (FW_NORMAL / FW_BOLD)
            FALSE,
            FALSE,
            FALSE,
            HANGEUL_CHARSET,
            OUT_DEFAULT_PRECIS,
            CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY,
            DEFAULT_PITCH | FF_SWISS,
            L"맑은 고딕"
        );

        HFONT oldFont = (HFONT)SelectObject(hdc, hFont);

        // ------ 텍스트 출력 ------
        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(0, 0, 0));

        TextOutW(
            hdc,
            GWinSizeX / 2 - 100,
            GWinSizeY / 2 + 380,
            L"PRESS ENTER", 11
        );

        // ----- 폰트 정리 -----
        SelectObject(hdc, oldFont);
        DeleteObject(hFont);
    }
}

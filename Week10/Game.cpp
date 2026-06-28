#include "pch.h"
#include "Game.h"
#include "TimeManager.h"
#include "InputManager.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "SoundManager.h"

Game::Game()
{
	
}

Game::~Game()
{
	GET_SINGLE(SceneManager)->Clear();
	GET_SINGLE(ResourceManager)->Clear();

	_CrtDumpMemoryLeaks();
}

void Game::Init(HWND hwnd)
{
	wstring wd = L"[Working Directory] " + fs::current_path().wstring() + L"\n";
	OutputDebugStringW(wd.c_str());

	_hwnd = hwnd;
	_hdc = ::GetDC(hwnd);

	::GetClientRect(hwnd, &_rect);

	// 더블 버퍼링
	_hdcBack = ::CreateCompatibleDC(_hdc); // _hdc와 호환되는 DC 생성
	_bmpBack = ::CreateCompatibleBitmap(_hdc, _rect.right, _rect.bottom); // _hdc와 호환되는 비트맵 생성
	HBITMAP prev = (HBITMAP)::SelectObject(_hdcBack, _bmpBack); // DC와 BMP를 연결
	::DeleteObject(prev);
	// C:\\Coding\\WindowsAPI\\GameCoding\\Resources
	// C:\\JW\\WindowsAPI\\GameCoding\\Resources
	GET_SINGLE(TimeManager)->Init();
	GET_SINGLE(InputManager)->Init(hwnd);
	GET_SINGLE(SoundManager)->Init(hwnd);
	GET_SINGLE(ResourceManager)->Init(hwnd, fs::path(L"Resources"));
	GET_SINGLE(SceneManager)->Init();
	//GET_SINGLE(ResourceManager)->Init(hwnd, fs::path(L"C:\\JW\\WindowsAPI\\GameCoding\\Resources"));

	GET_SINGLE(SceneManager)->ChangeScene(SceneType::MainMenu);
}

void Game::Update()
{
	GET_SINGLE(TimeManager)->Update();
	GET_SINGLE(InputManager)->Update();
	GET_SINGLE(SceneManager)->Update();
}

void Game::Render()
{
	uint32 fps = GET_SINGLE(TimeManager)->GetFps();
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	/*{
		POINT mousePos = GET_SINGLE(InputManager)->GetMousePos();
		wstring str = std::format(L"Mouse({0}, DT{1})", mousePos.x, mousePos.y);
		::TextOut(_hdcBack, 20, 10, str.c_str(), static_cast<int32>(str.size()));
	}

	{
		wstring str = std::format(L"PFS({0}, DT{1} ms)", fps, static_cast<int32>(deltaTime * 1000));
		::TextOut(_hdcBack, 650, 10, str.c_str(), static_cast<int32>(str.size()));
	}*/

	GET_SINGLE(SceneManager)->Render(_hdcBack);

	// 더블 버퍼링
	// 비트 블릿 : 고속 복사 (_hdcBack의 내용을 _hdc에 복사)
	::BitBlt(_hdc, 0, 0, _rect.right, _rect.bottom, _hdcBack, 0, 0, SRCCOPY);
	::PatBlt(_hdcBack, 0, 0, _rect.right, _rect.bottom, WHITENESS);

	// Utils::DrawRect(_hdcBack, Pos{ 400, 300 }, 1000, 1000);
	//::InvalidateRect(_hwnd, nullptr, true);
}
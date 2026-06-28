#pragma once

class Scene;

class SceneManager
{
	DECLARE_SINGLE(SceneManager)

public:
	void Init();
	void Update();
	void Render(HDC hdc);

	void Clear();

	bool IsNormalBossCleared = false;
	bool IsTrueEndingUnlocked = false;	// 트루엔딩 언락
	bool IsLevelLimitUnlocked = false;	// 플레이어 레벨 제한
	bool IsTrueBossDead = false;
	void StartNewRun();

	bool HasShownDeathTrueMessage = false;	// 1회차 진보스때 사망메세지
	bool HasShownLevel20LimitMessage = false;	// 레벨제한 출력메세지

public:
	void ChangeScene(SceneType sceneType);

	Scene* GetCurrentScene() { return _scene; }

	void RequestSceneChange(SceneType scene);

	void SetHwnd(HWND hwnd) { _hwnd = hwnd; }
	HWND GetHwnd() const { return _hwnd; }

private:
	Scene* _scene;
	SceneType _sceneType = SceneType::None;
	SceneType _nextScene = SceneType::None;

public:
	Vec2 GetCameraPos() { return _cameraPos; }
	void SetCameraPos(Vec2 pos) { _cameraPos = pos; }

private:
	Vec2 _cameraPos = { 400, 300 };
	HWND _hwnd = nullptr;
};
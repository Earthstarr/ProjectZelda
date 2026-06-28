#include "pch.h"
#include "SceneManager.h"
#include "DevScene.h"
#include "EditScene.h"
#include "MainMenuScene.h"
#include "EndingScene.h"

void SceneManager::Init()
{
	ChangeScene(SceneType::MainMenu);
}

void SceneManager::Update()
{
	if (_nextScene != SceneType::None)
	{
		ChangeScene(_nextScene);
		_nextScene = SceneType::None;
	}

	if (_scene)
		_scene->Update();
}

void SceneManager::Render(HDC hdc)
{
	if (_scene)
		_scene->Render(hdc);	
}

void SceneManager::Clear()
{
	SAFE_DELETE(_scene)
}

void SceneManager::StartNewRun()
{
	if (IsNormalBossCleared)
		IsTrueEndingUnlocked = true;

	IsNormalBossCleared = false;
}

void SceneManager::ChangeScene(SceneType sceneType)
{
	if (_scene)
	{
		// DevScene만 플레이어가 있으므로 캐스팅
		DevScene* dev = dynamic_cast<DevScene*>(_scene);
		if (dev)
		{
			Player* player = dev->FindPlayer();   // 이미 가지고 있을 거라 가정
			if (player)
			{
				player->StopFootstepSound();
			}
		}
	}

	Scene* newScene = nullptr;

	switch (sceneType)
	{
		case SceneType::MainMenu:
			newScene = new MainMenuScene();
			break;
		case SceneType::DevScene:
			newScene = new DevScene();
			break;
		case SceneType::EndingScene:
			newScene = new EndingScene();
			break;
		case SceneType::EditScene:
			newScene = new EditScene();
			break;
	}

	SAFE_DELETE(_scene)

	_scene = newScene;
	_sceneType = sceneType;

	SetCameraPos(Vec2(GWinSizeX / 2, GWinSizeY / 2));

	newScene->Init();

}

void SceneManager::RequestSceneChange(SceneType scene)
{
	_nextScene = scene;
}
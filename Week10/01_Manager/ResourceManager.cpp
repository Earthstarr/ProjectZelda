#include "pch.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "Sprite.h"
#include "Flipbook.h"
#include "Tilemap.h"
#include "Sound.h"

ResourceManager::~ResourceManager()
{
	Clear();
}

void ResourceManager::Init(HWND hwnd, fs::path resourcePath)
{
	_hwnd = hwnd;
	_resourcePath = resourcePath;

	LoadSound(L"SND_BGM_MainMenu", L"Sound\\MainMenuBGM.wav");
	LoadSound(L"SND_BGM_Field", L"Sound\\FieldBGM.wav");
	LoadSound(L"SND_BGM_Ending", L"Sound\\EndingBGM.wav");
	LoadSound(L"SND_Footstep_grass", L"Sound\\Player\\Footstep_grass.wav");
	LoadSound(L"SND_SwordAttack", L"Sound\\Player\\Sword.wav");
	LoadSound(L"SND_ArrowWhoosh", L"Sound\\Player\\ArrowWhoosh.wav");
	LoadSound(L"SND_Wave", L"Sound\\Player\\Wave.wav");
	LoadSound(L"SND_FireBallWhoosh", L"Sound\\Player\\FireBallWhoosh.wav");
	LoadSound(L"SND_ChainLightning", L"Sound\\Player\\ChainLightning.wav");
	LoadSound(L"SND_BlackHole", L"Sound\\Player\\BlackHole.wav");
	LoadSound(L"SND_SpearThrow", L"Sound\\Player\\SpearThrow.wav");
	LoadSound(L"SND_AfterShockWave", L"Sound\\Player\\AfterShockWave.wav");
	LoadSound(L"SND_StatPotion", L"Sound\\Player\\StatPotion.wav");
	LoadSound(L"SND_Teleport", L"Sound\\Player\\Teleport.wav");
	LoadSound(L"SND_Hit", L"Sound\\Hit.wav");
	LoadSound(L"SND_BossSnake", L"Sound\\BossSnake.wav");
	LoadSound(L"SND_BossOctopus", L"Sound\\BossOctopus.wav");
	LoadSound(L"SND_Charge", L"Sound\\Charge.wav");
	LoadSound(L"SND_Spin", L"Sound\\Spin.wav");
	LoadSound(L"SND_Breath", L"Sound\\Breath.wav");
	LoadSound(L"SND_Grab", L"Sound\\Grab.wav");
	LoadSound(L"SND_Ink", L"Sound\\Ink.wav");
}

void ResourceManager::Clear()
{
	for (auto& item : _textures)
		SAFE_DELETE(item.second);

	_textures.clear();

	for (auto& item : _sprites)
		SAFE_DELETE(item.second);

	_sprites.clear();

	for (auto& item : _flipbooks)
		SAFE_DELETE(item.second);

	_flipbooks.clear();

	for (auto& item : _tilemaps)
		SAFE_DELETE(item.second);

	_tilemaps.clear();

	for (auto& item : _sounds)
		SAFE_DELETE(item.second);

	_sounds.clear();
}

Texture* ResourceManager::LoadTexture(const wstring& key, const wstring& path, uint32 transparent)
{
	if (_textures.find(key) != _textures.end())
		return _textures[key];

	fs::path fullPath = _resourcePath / path;

	Texture* texture = new Texture();
	texture->LoadBmp(_hwnd, fullPath.c_str());
	texture->SetTransparent(transparent);
	_textures[key] = texture;

	return texture;
}

Sprite* ResourceManager::CreateSprite(const wstring& key, Texture* texture, int32 x, int32 y, int32 cx, int32 cy)
{
	if (_sprites.find(key) != _sprites.end())
		return _sprites[key];

	if (cx == 0)
		cx = texture->GetSize().x;

	if (cy == 0)
		cy = texture->GetSize().y;

	Sprite* sprite = new Sprite(texture, x, y, cx, cy);
	_sprites[key] = sprite;

	return sprite;
}

Flipbook* ResourceManager::CreateFlipbook(const wstring& key)
{
	if (_flipbooks.find(key) != _flipbooks.end())
		return _flipbooks[key];

	Flipbook* fb = new Flipbook();
	_flipbooks[key] = fb;

	return fb;
}

Tilemap* ResourceManager::CreateTilemap(const wstring& key)
{
	if (_tilemaps.find(key) != _tilemaps.end())
		return _tilemaps[key];

	Tilemap* tm = new Tilemap();
	_tilemaps[key] = tm;

	return tm;
}

void ResourceManager::SaveTilemap(const wstring& key, const wstring& path)
{
	Tilemap* tilemap = GetTilemap(key);

	fs::path fullPath = _resourcePath / path;
	tilemap->SaveFile(fullPath);
}

Tilemap* ResourceManager::LoadTilemap(const wstring& key, const wstring& path)
{
	Tilemap* tilemap = nullptr;

	if (_tilemaps.find(key) == _tilemaps.end())
		_tilemaps[key] = new Tilemap();

	tilemap = _tilemaps[key];

	fs::path fullPath = _resourcePath / path;

	if (!fs::exists(fullPath))
	{
		wprintf(L"[LoadTilemap] 파일 없음 → 새로 초기화된 맵으로 사용 (%s)\n", fullPath.c_str());
		return tilemap;
	}

	tilemap->LoadFile(fullPath);

	return tilemap;
}

Sound* ResourceManager::LoadSound(const wstring& key, const wstring& path)
{
	if (_sounds.find(key) != _sounds.end())
		return _sounds[key];

	fs::path fullPath = _resourcePath / path;

	Sound* sound = new Sound();
	sound->LoadWave(fullPath);
	_sounds[key] = sound;

	return sound;
}

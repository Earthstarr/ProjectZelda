#include "pch.h"
#include "CameraComponent.h"
#include "Actor.h"
#include "SceneManager.h"
#include "Scene.h"
#include "DevScene.h"
#include "Tilemap.h"
#include "TilemapActor.h"

CameraComponent::CameraComponent()
{

}

CameraComponent::~CameraComponent()
{

}

void CameraComponent::BeginPlay()
{

}

void CameraComponent::TickComponent()
{
	if (_owner == nullptr)
		return;

	Vec2 pos = _owner->GetPos();

	auto* scene = GET_SINGLE(SceneManager)->GetCurrentScene();
	auto* dev = dynamic_cast<DevScene*>(scene);
	if (dev == nullptr)
		return;

	// TEMP
	//pos.x = ::clamp(pos.x, 800.f, 3024.f - 400.f);
	//pos.y = ::clamp(pos.y, 450.f, 2064.f - 300.f);

    TilemapActor* tileActor = dev->GetTilemapActor();
    if (tileActor == nullptr)
        return;

    Tilemap* tm = tileActor->GetTilemap();
    if (tm == nullptr)
        return;

    // 타일맵의 전체 픽셀 크기
    Vec2Int mapSize = tm->GetMapSize();   // 예: (62, 40)
    int tileSize = tm->GetTileSize();     // 예: 48
    int mapW = mapSize.x * tileSize;      // 62 * 48 = 2976
    int mapH = mapSize.y * tileSize;      // 40 * 48 = 1920

    // 화면 크기
    float halfW = GWinSizeX / 2.f;
    float halfH = GWinSizeY / 2.f;
    
    // 카메라 클램핑
    pos.x = std::clamp(pos.x, halfW, (float)mapW - halfW);
    pos.y = std::clamp(pos.y, halfH, (float)mapH - halfH);

    GET_SINGLE(SceneManager)->SetCameraPos(pos);

}

void CameraComponent::Render(HDC hdc)
{

}

#include "pch.h"
#include "Scene.h"
#include "Actor.h"
#include "Creature.h"
#include "UI.h"
#include "TimeManager.h"
#include "SceneManager.h"

Scene::Scene()
{

}

Scene::~Scene()
{
	for (auto& vec : _actors)
	{
		for (Actor* actor : vec)
			SAFE_DELETE(actor);

		vec.clear();
	}

	for (UI* ui : _uis)
		SAFE_DELETE(ui);
	_uis.clear();
}
void Scene::Init()
{
	for (const vector<Actor*>& actors : _actors)
		for (Actor* actor : actors)
			actor->BeginPlay();

	for (UI* ui : _uis)
		ui->BeginPlay();
}

void Scene::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	// 복사
	for (const vector<Actor*> actors : _actors)
		for (Actor* actor : actors)
			actor->Tick();

	for (UI* ui : _uis)
		ui->Tick();
}

//void Scene::Render(HDC hdc)
//{
//	vector<Actor*>& actors = _actors[LAYER_OBJECT];
//	std::sort(actors.begin(), actors.end(), [=](Actor* a, Actor* b)
//		{
//			return a->GetPos().y < b->GetPos().y;
//		});
//
//	for (const vector<Actor*>& actors : _actors)
//		for (Actor* actor : actors)
//			actor->Render(hdc);
//
//	for (UI* ui : _uis)
//		ui->Render(hdc);
//}

void Scene::Render(HDC hdc)
{
	// 1) 오브젝트 레이어만 정렬
	auto& objLayer = _actors[LAYER_OBJECT];
	std::sort(objLayer.begin(), objLayer.end(),
		[](Actor* a, Actor* b) {
			return a->GetPos().y < b->GetPos().y;
		});

	// 2) 모든 Actor 렌더
	for (auto& layer : _actors)
	{
		for (Actor* actor : layer)
			actor->Render(hdc);
	}

	// 3) UI 렌더
	for (UI* ui : _uis)
		ui->Render(hdc);
}

void Scene::AddActor(Actor* actor)
{
	if (actor == nullptr)
		return;

	_actors[actor->GetLayer()].push_back(actor);
}

void Scene::RemoveActor(Actor* actor)
{
	if (actor == nullptr)
		return;

	vector<Actor*>& v = _actors[actor->GetLayer()];
	v.erase(std::remove(v.begin(), v.end(), actor), v.end());
}

Creature* Scene::GetCreatureAt(Vec2Int cellPos)
{
	//for (Actor* actor : _actors[LAYER_OBJECT])
	//{
	//	// GameObjectType
	//	Creature* creature = dynamic_cast<Creature*>(actor);
	//	if (creature && creature->GetCellPos() == cellPos)
	//		return creature;
	//}

	//return nullptr;

	for (Actor* actor : _actors[LAYER_OBJECT])
	{
		Creature* creature = dynamic_cast<Creature*>(actor);
		if (creature == nullptr)
			continue;

		int w = creature->GetWidth();     // 기본 1, 보스는 2
		int h = creature->GetHeight();    // 기본 1, 보스는 2

		Vec2Int origin = creature->GetCellPos();

		// creature가 차지하는 모든 셀 검사
		for (int y = 0; y < h; y++)
			for (int x = 0; x < w; x++)
			{
				if (origin + Vec2Int{ x, y } == cellPos)
					return creature;
			}
	}
	return nullptr;
}
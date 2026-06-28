#include "pch.h"
#include "HolySpearAftershock.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "DevScene.h"
#include "Creature.h"
#include "HitEffect.h"
#include "TimeManager.h"
#include "MessageUI.h"
#include "Flipbook.h"
#include "Sound.h"
#include "SoundManager.h"

HolySpearAftershock::HolySpearAftershock()
{
    SetLayer(LAYER_EFFECT);

}

void HolySpearAftershock::BeginPlay()
{
    Super::BeginPlay();

    _damage = _owner->GetStat().attack * 0.1f;

    Vec2 basePos = _pos;

    // 이펙트 위치(이미지용)
    Vec2 renderOffset;
    switch (_dir)
    {
    case DIR_UP:    renderOffset = Vec2(0, -800); break;
    case DIR_DOWN:  renderOffset = Vec2(0, 800); break;
    case DIR_LEFT:  renderOffset = Vec2(-600, 0); break;
    case DIR_RIGHT: renderOffset = Vec2(600, 0); break;
    }
    _pos = basePos + renderOffset;

    // 데미지 판정 위치
    switch (_dir)
    {
    case DIR_UP:    _attackOrigin = basePos + Vec2(0, -150); break;
    case DIR_DOWN:  _attackOrigin = basePos + Vec2(0, +150); break;
    case DIR_LEFT:  _attackOrigin = basePos + Vec2(-150, 0); break;
    case DIR_RIGHT: _attackOrigin = basePos + Vec2(+150, 0); break;
    }

    GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_AfterShockWave", -2000);
}

void HolySpearAftershock::Tick()
{
    Super::Tick();

    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
    _elapsed += GET_SINGLE(TimeManager)->GetDeltaTime();

    DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());

    // 넓은 범위 데미지
    for (Actor* actor : scene->_actors[LAYER_OBJECT])
    {
        Creature* creature = dynamic_cast<Creature*>(actor);
        if (!creature || creature == _owner || creature->IsDead()) continue;

        Vec2 diff = creature->GetPos() - _attackOrigin;

        bool inRange = false;
        float width = 250.f;    // 직선 폭 (좌우/상하 허용 오차)
        float length = 3000.f;  // 직선 길이

        switch (_dir)
        {
        case DIR_UP:
            if (fabs(diff.x) < width && diff.y < 0 && diff.y > -length)
                inRange = true;
            break;

        case DIR_DOWN:
            if (fabs(diff.x) < width && diff.y > 0 && diff.y < length)
                inRange = true;
            break;

        case DIR_LEFT:
            if (fabs(diff.y) < width && diff.x < 0 && diff.x > -length)
                inRange = true;
            break;

        case DIR_RIGHT:
            if (fabs(diff.y) < width && diff.x > 0 && diff.x < length)
                inRange = true;
            break;
        }

        // 플레이어 주변도 데미지
        float shockRadius = 400.f;

        bool shock = false;
        float dist = (creature->GetPos() - _owner->GetPos()).Length();
        if (dist < shockRadius)
            shock = true;

        // 직선상 데미지
        if (inRange || shock)
        {            
            _damageAccum[creature] += _damage;
            _damageTimer[creature] += deltaTime;

            // _tickInterval 시간마다 ondamaged
            if (_damageTimer[creature] >= _tickInterval)
            {
                float dealDamage = _damageAccum[creature];
                bool critical = false;
                dealDamage = _owner->CalculatedDamage(dealDamage, critical);

                creature->OnDamaged(_owner, dealDamage, critical, true);
                scene->SpawnObject<HitEffect>(scene->WorldToCell(creature->GetPos()));

                _damageAccum[creature] = 0.f;
                _damageTimer[creature] = 0.f;
            }
        }
        else
        {
            // 범위 이탈 → 누적 제거
            _damageAccum.erase(creature);
            _damageTimer.erase(creature);
        }
    }
    
    // 애니메이션이 끝났으면 제거
    if (IsAnimationEnded())
    {
        scene->RemoveActor(this);
    }
}

void HolySpearAftershock::SetDir(Dir dir)
{
    _dir = dir;

    switch (_dir)
    {
    case DIR_UP:
        _flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_HolyAfterUp");
        SetScale(4.f, 6.f);          // 폭 얇고 위로 길게
        break;

    case DIR_DOWN:
        _flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_HolyAfterDown");
        SetScale(4.f, 6.f);
        break;

    case DIR_LEFT:
        _flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_HolyAfterLeft");
        SetScale(6.f, 3.f);          // 좌우 방향은 가로로 길게
        break;

    case DIR_RIGHT:
        _flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"FB_HolyAfterRight");
        SetScale(6.f, 3.f);
        break;
    }
}

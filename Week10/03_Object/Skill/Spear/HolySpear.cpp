#include "pch.h"
#include "HolySpear.h"
#include "SceneManager.h"
#include "ResourceManager.h"
#include "DevScene.h"
#include "TimeManager.h"
#include "Creature.h"
#include "HitEffect.h"
#include "HolySpearAftershock.h"
#include "Sprite.h"
#include "Sound.h"
#include "SoundManager.h"

HolySpear::HolySpear()
{
	SetLayer(LAYER_EFFECT);
}

void HolySpear::BeginPlay()
{
	Super::BeginPlay();

	_state = SpearState::WaitingMessage;

	DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());

	vector<wstring> msgs = {
		L"「전승 궤도식 접근——차원계의 초상병기(超像兵器) 구조를 불러옵니다…」",
		L"「마력장 공명 확보——초상병기를 현실좌표에 강제 고정합니다…」"
	};

	scene->ShowMessage(msgs);    

	if (_owner == nullptr)
	{
		GET_SINGLE(SceneManager)->GetCurrentScene()->RemoveActor(this);
		return;
	}

	switch (_dir)
	{
	case DIR_UP:
        _sprite = GET_SINGLE(ResourceManager)->GetSprite(L"HolySpearUp");
        _trailOffset = { 800, 0 };
        break;
	case DIR_DOWN:
        _sprite = GET_SINGLE(ResourceManager)->GetSprite(L"HolySpearDown"); 
        _trailOffset = { -800, 0 };
        break;
	case DIR_LEFT: 
        _sprite = GET_SINGLE(ResourceManager)->GetSprite(L"HolySpearLeft"); 
        _trailOffset = { 0, 1200 };
        break;
	case DIR_RIGHT:
        _sprite = GET_SINGLE(ResourceManager)->GetSprite(L"HolySpearRight");
        _trailOffset = { 0, -800 };
        break;
	}
    _impactPos = _pos;

    // 창 데미지
	_damage = _owner->GetStat().attack * 20.f;
}

void HolySpear::Tick()
{
    // 메시지 나오고 있을 때는 아무 것도 안 함
    if (_state == SpearState::WaitingMessage)
        return;    

    Super::Tick();

    _trail.push_back(_pos);
    if (_trail.size() > 8)
        _trail.erase(_trail.begin());

    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
    DevScene* scene = dynamic_cast<DevScene*>(GET_SINGLE(SceneManager)->GetCurrentScene());
    if (scene == nullptr)
        return;

    if (_state == SpearState::Flying)
    {
        _elapsed += deltaTime;

        // 이동
        Vec2 dir;
        switch (_dir)
        {
        case DIR_UP:    dir = { 0,-1 }; break;
        case DIR_DOWN:  dir = { 0, 1 }; break;
        case DIR_LEFT:  dir = { -1,0 }; break;
        case DIR_RIGHT: dir = { 1, 0 }; break;
        }

        _pos += dir * _speed * deltaTime;

        // 몬스터 관통 데미지 처리
        for (Actor* actor : scene->_actors[LAYER_OBJECT])
        {
            Creature* creature = dynamic_cast<Creature*>(actor);
            if (!creature || creature == _owner || creature->IsDead()) continue;

            Vec2 diff = creature->GetPos() - _pos;
            if (diff.Length() < 160.f) // 창의 공격 범위
            {
                if (_hitTargets.contains(creature))
                    continue;

                bool critical = false;
                _damage = _owner->CalculatedDamage(_damage, critical);
                creature->OnDamaged(_owner, _damage, critical, true);
                scene->SpawnObject<HitEffect>(scene->WorldToCell(creature->GetPos()));
                _hitTargets.insert(creature);
            }
        }

        // 창 생존 시간 끝나면 AfterDelay 상태로 전환
        if (_elapsed >= _life)
        {
            _state = SpearState::AfterDelay;
            _elapsed = 0.f;   // 이제부터 "지나간 뒤 대기 시간" 카운트
        }
    }
    else if (_state == SpearState::AfterDelay)
    {
        _elapsed += deltaTime;

        // 창이 사라진 뒤 1초 기다렸다가 후폭풍 생성
        if (_elapsed >= 0.6f)
        {
            HolySpearAftershock* after = new HolySpearAftershock();
            after->SetOwner(_owner);
            after->SetDir(_dir);
            after->SetPos(_impactPos);
            after->BeginPlay();

            scene->AddActor(after);

            scene->RemoveActor(this);
        }
    }

    // 플래시
    if (_flashAlpha > 0)
    {
        _flashAlpha -= 300.f * deltaTime;
        if (_flashAlpha < 0)
            _flashAlpha = 0;
    }
}

void HolySpear::Render(HDC hdc)
{
    if (!_sprite)
        return;
 
    //  카메라 적용
    Vec2 cam = GET_SINGLE(SceneManager)->GetCameraPos();
    Vec2 screenPos = _pos - cam;  // 화면 좌표

    // Trail 렌더
    BLENDFUNCTION bf = { AC_SRC_OVER, 0, 80, 0 };

    HDC srcDC = _sprite->GetDC();
    Vec2Int sprPos = _sprite->GetPos();
    Vec2Int sprSize = _sprite->GetSize();
    UINT transparent = _sprite->GetTransparent();

    float baseScale = 1.5f;

    for (int i = 0; i < (int)_trail.size(); i++)
    {
        Vec2 world = _trail[i];
        Vec2 pos = world - cam + _trailOffset;  // 카메라 적용

        float t = (float)i / _trail.size();
        float alpha = 200 * (1.0f - t);
        float scale = baseScale * (1.0f - t);

        bf.SourceConstantAlpha = (BYTE)alpha;

        int w = (int)(sprSize.x * scale);
        int h = (int)(sprSize.y * scale);

        TransparentBlt(
            hdc,
            (int)(pos.x - w / 2),
            (int)(pos.y - h / 2),
            w, h,
            srcDC,
            sprPos.x,
            sprPos.y,
            sprSize.x,
            sprSize.y,
            transparent
        );
    }

    //  창 본체 렌더
    _sprite->Render(hdc, _pos, Vec2(1.5f, 1.5f));

    //// 빛줄기
    //{
    //    Vec2 cam = GET_SINGLE(SceneManager)->GetCameraPos();

    //    // 창 중심 + trailOffset
    //    Vec2 beamPos = _pos - cam + _trailOffset;

    //    BLENDFUNCTION bfGlow = { AC_SRC_OVER, 0, 120, 0 };

    //    // 빛줄기 크기
    //    int beamWidth = 160;  
    //    int beamLength = 1200;

    //    Vec2 drawPos = beamPos;

    //    switch (_dir)
    //    {
    //    case DIR_RIGHT: drawPos.x -= beamLength * 0.5f; break;
    //    case DIR_LEFT:  drawPos.x += beamLength * 0.5f; break;
    //    case DIR_UP:    drawPos.y += beamLength * 0.5f; break;
    //    case DIR_DOWN:  drawPos.y -= beamLength * 0.5f; break;
    //    }

    //    HDC beamDC = CreateCompatibleDC(hdc);
    //    HBITMAP beamBmp = CreateCompatibleBitmap(hdc, beamWidth, beamLength);
    //    SelectObject(beamDC, beamBmp);

    //    // 황금빛 빛줄기 (상단 밝고 아래쪽 어둡게 그라데이션)
    //    TRIVERTEX vert[2];
    //    vert[0] = { 0, 0,      65000, 65000, 45000, 0 }; // 밝은 금색
    //    vert[1] = { beamWidth, beamLength, 45000, 45000, 25000, 0 };

    //    GRADIENT_RECT gRect = { 0, 1 };
    //    GradientFill(beamDC, vert, 2, &gRect, 1, GRADIENT_FILL_RECT_V);

    //    if (_dir == DIR_UP || _dir == DIR_DOWN)
    //    {
    //        AlphaBlend(hdc,
    //            drawPos.x - beamWidth / 2,
    //            drawPos.y - beamLength / 2,
    //            beamWidth, beamLength,
    //            beamDC, 0, 0, beamWidth, beamLength, bfGlow);
    //    }
    //    else
    //    {
    //        AlphaBlend(hdc,
    //            drawPos.x - beamLength / 2,
    //            drawPos.y - beamWidth / 2,
    //            beamLength, beamWidth,
    //            beamDC, 0, 0, beamWidth, beamLength, bfGlow);
    //    }

    //    DeleteObject(beamBmp);
    //    DeleteDC(beamDC);
    //}

    // 플래시
    if (_flashAlpha > 0)
    {
        RECT rc;
        GetClientRect(GET_SINGLE(SceneManager)->GetHwnd(), &rc);

        HDC flashDC = CreateCompatibleDC(hdc);
        HBITMAP flashBmp = CreateCompatibleBitmap(hdc, rc.right, rc.bottom);
        SelectObject(flashDC, flashBmp);

        // 화면 전체를 밝은 흰색으로 칠함
        HBRUSH br = CreateSolidBrush(RGB(255, 255, 255));
        FillRect(flashDC, &rc, br);
        DeleteObject(br);

        BLENDFUNCTION bf2 = { AC_SRC_OVER, 0, (BYTE)_flashAlpha, 0 };
        AlphaBlend(hdc, 0, 0, rc.right, rc.bottom, flashDC, 0, 0, rc.right, rc.bottom, bf2);

        DeleteObject(flashBmp);
        DeleteDC(flashDC);
    }
}

void HolySpear::OnMessageFinished()
{
	_state = SpearState::Flying;
	_elapsed = 0.f;

    // 플래시 밝기( 0~255)
    _flashAlpha = 100.f;

    GET_SINGLE(SoundManager)->PlayDuplicate(L"SND_SpearThrow", -2000);
}

void HolySpear::RenderLightBeam(HDC hdc)
{
    Vec2 pos = _pos;
    int length = 300;

    if (_dir == DIR_UP)    pos.y -= length / 2;
    if (_dir == DIR_DOWN)  pos.y += length / 2;
    if (_dir == DIR_LEFT)  pos.x -= length / 2;
    if (_dir == DIR_RIGHT) pos.x += length / 2;

    HDC beamDC = CreateCompatibleDC(hdc);
    HBITMAP bmp = CreateCompatibleBitmap(hdc, 16, length);
    SelectObject(beamDC, bmp);

    HBRUSH brush = CreateSolidBrush(RGB(255, 255, 255));
    RECT r = { 0,0,16,length };
    FillRect(beamDC, &r, brush);
    DeleteObject(brush);

    BLENDFUNCTION bf = { AC_SRC_OVER,0,80,0 };

    if (_dir == DIR_UP || _dir == DIR_DOWN)
        AlphaBlend(hdc, pos.x - 8, pos.y - length / 2, 16, length, beamDC, 0, 0, 16, length, bf);
    else
        AlphaBlend(hdc, pos.x - length / 2, pos.y - 8, length, 16, beamDC, 0, 0, length, 16, bf);

    DeleteObject(bmp);
    DeleteDC(beamDC);
}
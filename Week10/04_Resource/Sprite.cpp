#include "pch.h"
#include "Sprite.h"
#include "Texture.h"
#include "SceneManager.h"

Sprite::Sprite(Texture* texture, int32 x, int32 y, int32 cx, int32 cy)
	: _texture(texture), _x(x), _y(y), _cx(cx), _cy(cy)
{

}

Sprite::~Sprite()
{

}

HDC Sprite::GetDC()
{
	return _texture->GetDC();
}

int32 Sprite::GetTransparent()
{
	return _texture->GetTransparent();
}

void Sprite::Render(HDC hdc, Vec2 pos, Vec2 scale)
{
    Texture* tex = _texture;
    if (tex == nullptr) return;

    int dstW = static_cast<int>(_cx * scale.x);
    int dstH = static_cast<int>(_cy * scale.y);

    // 화면 기준 좌표 변환
    Vec2 cam = GET_SINGLE(SceneManager)->GetCameraPos();
    pos.x -= (cam.x - GWinSizeX / 2);
    pos.y -= (cam.y - GWinSizeY / 2);

    TransparentBlt(
        hdc,
        (int)(pos.x - dstW / 2),
        (int)(pos.y - dstH / 2),
        dstW,
        dstH,
        tex->GetDC(),
        _x, _y,
        _cx, _cy,
        tex->GetTransparent()
    );
}

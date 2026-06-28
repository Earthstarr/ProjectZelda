#pragma once
#include "UI.h"
#include "Player.h"
#include "PlayerSkillData.h"

class InfoUI : public Actor
{
public:
    InfoUI();
    virtual ~InfoUI() override {}

    virtual void Tick() override;
    virtual void Render(HDC hdc) override;

    void SetPlayer(Player* player) { _player = player; }
    void SetSkills(const vector<SkillInfo>& skills) { _skills = skills; }

    bool IsClosed() { return _closed; }

private:
    Player* _player = nullptr;
    bool _closed = false;
    vector<SkillInfo> _skills;

    int _scrollOffset = 0;     // 현재 스크롤 위치
    int _maxScroll = 0;        // 스킬 내용 전체 높이
};

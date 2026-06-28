#pragma once
#include <string>
using namespace std;

enum class SkillRarity
{
    Common,
    Rare,
    Epic,
    Legendary,
    Ultimate,
    Passive
};

struct SkillInfo
{
    int type;               // SkillType 대신 int 사용하거나 SkillType forward declare
    SkillRarity rarity;
    const wchar_t* name;
    const wchar_t* desc;
    int mp;
};

// 전역 스킬 테이블 선언부 (정의 X)
extern SkillInfo g_skillInfos[];

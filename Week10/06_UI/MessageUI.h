#pragma once
#include "Actor.h"
#include <vector>

class MessageUI : public Actor
{
    using Super = Actor;

public:
    MessageUI();
    virtual ~MessageUI() override {}

    virtual void Tick() override;
    virtual void Render(HDC hdc) override;

    void SetMessages(const vector<wstring>& msgs);
    void SetTypingSpeed(float speed) { _delay = speed; }

    bool IsFinished() const { return _finished; }

private:
    vector<wstring> _messages;
    int _index = 0;

    // 타이핑 효과용
    float _timer = 0.f;
    float _delay = 0.05f;    // 글자 간 딜레이
    int _typingCount = 0;

    bool _finished = false;
};
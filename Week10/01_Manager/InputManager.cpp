#include "pch.h"
#include "InputManager.h"

void InputManager::Init(HWND hwnd)
{
	_hwnd = hwnd;
	_states.resize(KEY_TYPE_COUNT, KeyState::None);
}

void InputManager::Update()
{
	BYTE asciiKeys[KEY_TYPE_COUNT] = {};
	if (::GetKeyboardState(asciiKeys) == false)
		return;

	for (uint32 key = 0; key < KEY_TYPE_COUNT; key++)
	{
		// 키가 눌려 있으면 true
		if (asciiKeys[key] & 0x80)
		{
			KeyState& state = _states[key];

			// 이전 프레임에 키를 누른 상태라면 PRESS
			// 처음 누르는 경우면 Down
			if (state == KeyState::Press || state == KeyState::Down)
				state = KeyState::Press;
			else
				state = KeyState::Down;
		}
		else // 키가 안눌려있을때
		{
			KeyState& state = _states[key];

			// 이전 프레임에 키를 누른 상태라면 UP
			// 이전 프레임이 눌려진 상태가 아니면 None
			if (state == KeyState::Press || state == KeyState::Down)
				state = KeyState::Up;
			else
				state = KeyState::None;
		}
	}

	// 마우스
	::GetCursorPos(&_mousePos); // 커서의 좌표를 가져옴
	::ScreenToClient(_hwnd, &_mousePos); // 창에 맞게 설정함

	// 휠 업
	if (_wheelUp)
	{
		_states[(uint8)KeyType::WheelUp] = KeyState::Down;
		_wheelUp = false;
	}
	else
	{
		if (_states[(uint8)KeyType::WheelUp] == KeyState::Down ||
			_states[(uint8)KeyType::WheelUp] == KeyState::Press)
			_states[(uint8)KeyType::WheelUp] = KeyState::Up;
		else
			_states[(uint8)KeyType::WheelUp] = KeyState::None;
	}

	// 휠 다운
	if (_wheelDown)
	{
		_states[(uint8)KeyType::WheelDown] = KeyState::Down;
		_wheelDown = false;
	}
	else
	{
		if (_states[(uint8)KeyType::WheelDown] == KeyState::Down ||
			_states[(uint8)KeyType::WheelDown] == KeyState::Press)
			_states[(uint8)KeyType::WheelDown] = KeyState::Up;
		else
			_states[(uint8)KeyType::WheelDown] = KeyState::None;
	}
}

void InputManager::OnMouseWheel(short delta)
{
	if (delta > 0)
		_wheelUp = true;
	else if (delta < 0)
		_wheelDown = true;
}

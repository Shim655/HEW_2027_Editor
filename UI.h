/*
* +-------------------------------------+
* File   : [UI.h]
* Author : ’¾„Œ«
* Date   : 2026/11/24
*
*
* ‘SUI‚ÌŠî’êƒNƒ‰ƒX
* +-------------------------------------+
*/
#pragma once

#include <string>
#include "GameObject.h"

class UI : public GameObject
{
public:
	UI() = default;
	UI(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size);

	virtual void Initialize(void) {};
	virtual void Finalize(void) {};
	virtual void Update(void) {};
	virtual void Draw(void) const {};

	bool IsOnMouse(void);

	void SetMessage(const std::wstring& message)
	{
		m_message = message;
	}

	const std::wstring& GetUIMessage(void) const
	{
		return m_message;
	}

private:
	std::wstring m_message;
};

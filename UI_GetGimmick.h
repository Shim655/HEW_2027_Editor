/*
* +-------------------------------------+
* File   : [UI_GetGimmick.h]
* Author : 沈揆賢
* Date   : 2026/11/27
*
*
* ギミックを選択できるUI
* +-------------------------------------+
*/
#pragma once

#include "UI.h"
#include "Gimmick.h"

class UI_GetGimmick : public UI
{
public:
	UI_GetGimmick(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size)
		:UI(position, size) {
	}

	void Initialize(void) override;
	void Finalize(void) override;
	void Update(void) override;
	void Draw(void) const override;

private:
	UI m_gimmicks[(int)GIMMICK_TYPE::NUM_GIMMICKS - 1];
	bool m_isOpen{ false };
};

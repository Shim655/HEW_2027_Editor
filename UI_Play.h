/*
* +-------------------------------------+
* File   : [UI_Play.h]
* Author : 沈揆賢
* Date   : 2026/11/28
*
*
* シミュレーションスタートとリセットボタン
* +-------------------------------------+
*/
#pragma once

#include "UI.h"

class UI_Play : public UI
{
public:
	UI_Play(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size)
		:UI(position, size) {
	}

	void Initialize(void) override;
	void Finalize(void) override;
	void Update(void) override;
	void Draw(void) const override;

private:
	bool m_isPlay{ false };
};
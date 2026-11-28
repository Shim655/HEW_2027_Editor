/*
* +-------------------------------------+
* File   : [UI_DeleteGimmick.h]
* Author : 沈揆賢
* Date   : 2026/11/28
*
*
* ギミックを削除するボタン
* +-------------------------------------+
*/
#pragma once

#include "UI.h"

class UI_DeleteGimmick : public UI
{
public:
	UI_DeleteGimmick(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size)
		:UI(position, size) {
	}

	void Initialize(void) override;
	void Finalize(void) override;
	void Update(void) override;
	void Draw(void) const override;

private:
};
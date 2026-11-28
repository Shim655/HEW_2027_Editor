/*
* +-------------------------------------+
* File   : [UI_SaveData.h]
* Author : 沈揆賢
* Date   : 2026/11/28
*
*
* データを保存するボタン
* +-------------------------------------+
*/
#pragma once

#include "UI.h"

class UI_SaveData : public UI
{
public:
	UI_SaveData(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size)
		:UI(position, size) {
	}

	void Initialize(void) override;
	void Finalize(void) override;
	void Update(void) override;
	void Draw(void) const override;

private:
};
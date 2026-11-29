/*
* +-------------------------------------+
* File   : [UI_GoBack.h]
* Author : íæùÑå´
* Date   : 2026/11/29
*
*
* ñﬂÇÈÉ{É^Éì
* +-------------------------------------+
*/
#pragma once

#include "UI.h"

class UI_GoBack : public UI
{
public:
	UI_GoBack(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size)
		:UI(position, size) {
	}

	void Initialize(void) override;
	void Finalize(void) override;
	void Update(void) override;
	void Draw(void) const override;

private:
};
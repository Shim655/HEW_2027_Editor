/*
* +-------------------------------------+
* File   : [UI_DeleteGimmick.cpp]
* Author : 沈揆賢
* Date   : 2026/11/28
*
*
* ギミックを削除するボタン
* +-------------------------------------+
*/
#include <Windows.h>
#include "UI_DeleteGimmick.h"
#include "stage.h"
#include "color.h"
#include "sprite.h"
#include "text.h"
#include "mouse.h"
using namespace DirectX;

void UI_DeleteGimmick::Initialize(void)
{
	UI::SetMessage(L"全て削除");
	GameObject::SetTextureId(L"Asset\\Fade.png");
}

void UI_DeleteGimmick::Finalize(void)
{
}

void UI_DeleteGimmick::Update(void)
{
	if (UI::IsOnMouse() && GetMouseState(MOUSE::BUTTON_LEFT_UP))
	{
		if (GetStageState() == STAGE_STATE::RUN)
		{
			return;
		}

		if (MessageBox(nullptr, "すべてのギミックを削除しますか？", "確認", MB_OKCANCEL | MB_DEFBUTTON2) == IDOK)
		{
			DeleteAllStageGimmicks();
		}
	}
}

void UI_DeleteGimmick::Draw(void) const
{
	const XMFLOAT2 position = GameObject::GetPosition();
	DrawSprite(position, GameObject::GetSize(), 0.0f, GameObject::GetTextureID(), GameObject::GetColor());
	DrawSpriteText(UI::GetUIMessage(), { position.x - 25.0f,position.y }, 0.5f, GetColorCode(COLOR::BLACK));
}

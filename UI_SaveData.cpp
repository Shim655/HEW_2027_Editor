/*
* +-------------------------------------+
* File   : [UI_SaveData.cpp]
* Author : 沈揆賢
* Date   : 2026/11/28
*
*
* データを保存するボタン
* +-------------------------------------+
*/
#include <Windows.h>
#include "UI_SaveData.h"
#include "stage.h"
#include "color.h"
#include "sprite.h"
#include "text.h"
#include "mouse.h"
using namespace DirectX;

void UI_SaveData::Initialize(void)
{
	UI::SetMessage(L"保存");
	GameObject::SetTextureId(L"Asset\\Fade.png");
}

void UI_SaveData::Finalize(void)
{
}

void UI_SaveData::Update(void)
{
	if (UI::IsOnMouse() && GetMouseState(MOUSE::BUTTON_LEFT_UP))
	{
		if (GetStageState() == STAGE_STATE::RUN)
		{
			return;
		}

		if (MessageBox(nullptr,"ステージを保存しますか？", "確認", MB_OKCANCEL | MB_DEFBUTTON2) == IDOK)
		{
			SaveStageData();
			MessageBox(nullptr, "ステージを保存しました！", "確認", MB_OK);
		}
	}
}

void UI_SaveData::Draw(void) const
{
	const XMFLOAT2 position = GameObject::GetPosition();
	DrawSprite(position, GameObject::GetSize(), 0.0f, GameObject::GetTextureID(), GameObject::GetColor());
	DrawSpriteText(UI::GetUIMessage(), { position.x - 25.0f,position.y }, 0.5f, GetColorCode(COLOR::BLACK));
}

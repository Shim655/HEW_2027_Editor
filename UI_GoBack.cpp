/*
* +-------------------------------------+
* File   : [UI_GoBack.cpp]
* Author : 沈揆賢
* Date   : 2026/11/29
*
*
* 戻るボタン
* +-------------------------------------+
*/
#include <Windows.h>
#include "UI_GoBack.h"
#include "main.h"
#include "sprite.h"
#include "text.h"
#include "mouse.h"
#include "color.h"
#include "stage.h"
using namespace DirectX;

void UI_GoBack::Initialize(void)
{
	UI::SetMessage(L"戻る");
	GameObject::SetTextureId(L"Asset\\Fade.png");
}

void UI_GoBack::Finalize(void)
{
}

void UI_GoBack::Update(void)
{
	if (UI::IsOnMouse() && GetMouseState(MOUSE::BUTTON_LEFT_UP))
	{
		if (GetStageState() == STAGE_STATE::RUN)
		{
			return;
		}

		if (MessageBox(
			nullptr,
			"データ選択画面に戻りますか？\n保存しないデータは消えます",
			"確認",
			MB_OKCANCEL | MB_DEFBUTTON2) == IDOK)
		{
			SetScene(SCENE::SELECT_DATA);
		}
	}
}

void UI_GoBack::Draw(void) const
{
	const XMFLOAT2 position = GameObject::GetPosition();
	DrawSprite(position, GameObject::GetSize(), 0.0f, GameObject::GetTextureID(), GameObject::GetColor());
	DrawSpriteText(UI::GetUIMessage(), { position.x - 25.0f,position.y }, 0.5f, GetColorCode(COLOR::BLACK));
}

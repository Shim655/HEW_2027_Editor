/*
* +-------------------------------------+
* File   : [UI_Play.cpp]
* Author : 沈揆賢
* Date   : 2026/11/28
*
*
* シミュレーションスタートとリセットボタン
* +-------------------------------------+
*/
#include "UI_Play.h"
#include "stage.h"
#include "color.h"
#include "sprite.h"
#include "text.h"
#include "mouse.h"
using namespace DirectX;

void UI_Play::Initialize(void)
{
	GameObject::SetTextureId(L"Asset\\Fade.png");
	m_isPlay = false;
}

void UI_Play::Finalize(void)
{
}

void UI_Play::Update(void)
{
	if (m_isPlay)
	{
		UI::SetMessage(L"RESET");
		GameObject::SetColor(GetColorCode(COLOR::RED));

		if (UI::IsOnMouse() && GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			m_isPlay = false;
			SetStageState(STAGE_STATE::SETTING);
		}
	}
	else
	{
		UI::SetMessage(L"START");
		GameObject::SetColor(GetColorCode(COLOR::WHITE));

		if (UI::IsOnMouse() && GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			m_isPlay = true;
			SetStageState(STAGE_STATE::RUN);
		}
	}
}

void UI_Play::Draw(void) const
{
	const XMFLOAT2 position = GameObject::GetPosition();
	DrawSprite(position, GameObject::GetSize(), 0.0f, GameObject::GetTextureID(), GameObject::GetColor());
	DrawSpriteText(UI::GetUIMessage(), { position.x - 25.0f,position.y }, 0.5f, GetColorCode(COLOR::BLACK));
}

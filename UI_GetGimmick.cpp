/*
* +-------------------------------------+
* File   : [UI_GetGimmick.cpp]
* Author : 沈揆賢
* Date   : 2026/11/27
*
*
* ギミックを選択できるUI
* +-------------------------------------+
*/
#include "UI_GetGimmick.h"
#include "stage.h"
#include "color.h"
#include "sprite.h"
#include "text.h"
#include "mouse.h"
using namespace DirectX;

void UI_GetGimmick::Initialize(void)
{
	UI::SetMessage(L"ギミック選択");
	GameObject::SetTextureId(L"Asset\\Fade.png");
	m_isOpen = false;

	const XMFLOAT2 position = GameObject::GetPosition();
	const XMFLOAT2 size = GameObject::GetSize();
	for (int i = 0;i < (int)GIMMICK_TYPE::NUM_GIMMICKS;i++)
	{
		m_gimmicks[i].SetPosition({ position.x,position.y + size.y * (i + 1) });
		m_gimmicks[i].SetSize(size);

		const GIMMICK_TYPE type = (GIMMICK_TYPE)i;
		switch (type)
		{
		case GIMMICK_TYPE::BALL:
			m_gimmicks[i].SetMessage(L"ボール");
			break;
		case GIMMICK_TYPE::GOAL:
			m_gimmicks[i].SetMessage(L"ゴール");
			break;
		case GIMMICK_TYPE::BLOCK:
			m_gimmicks[i].SetMessage(L"床");
			break;
		case GIMMICK_TYPE::JUMP:
			m_gimmicks[i].SetMessage(L"ジャンプ台");
			break;
		case GIMMICK_TYPE::SPLIT:
			m_gimmicks[i].SetMessage(L"分裂");
			break;
		case GIMMICK_TYPE::BALL_MIRROR:
			m_gimmicks[i].SetMessage(L"逆ボール");
			break;
		case GIMMICK_TYPE::WARP:
			m_gimmicks[i].SetMessage(L"ワープ");
			break;

		default:
			break;
		}
	}

}

void UI_GetGimmick::Finalize(void)
{
}

void UI_GetGimmick::Update(void)
{
	if (m_isOpen)
	{
		GameObject::SetColor(GetColorCode(COLOR::WHITE, 0.3f));
		if (UI::IsOnMouse() && GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			m_isOpen = false;
		}
	}
	else
	{
		GameObject::SetColor(GetColorCode(COLOR::WHITE));
		if (UI::IsOnMouse() && GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			m_isOpen = true;
		}
	}

	if (m_isOpen == false)
	{
		return;
	}

	for (int i = 0;i < (int)GIMMICK_TYPE::NUM_GIMMICKS;i++)
	{
		if (m_gimmicks[i].IsOnMouse())
		{
			m_gimmicks[i].SetColor(GetColorCode(COLOR::RED));

			if (GetMouseState(MOUSE::BUTTON_LEFT_UP))
			{
				const GIMMICK_TYPE type = (GIMMICK_TYPE)i;
				PlayerGetGimmick(type);
			}
		}
		else
		{
			m_gimmicks[i].SetColor(GetColorCode(COLOR::WHITE));
		}
	}
}

void UI_GetGimmick::Draw(void) const
{
	const XMFLOAT2 position = GameObject::GetPosition();
	const int textureId = GameObject::GetTextureID();
	const XMFLOAT4 textColor = GetColorCode(COLOR::BLACK);

	DrawSprite(GameObject::GetPosition(), GameObject::GetSize(), 0.0f, textureId, GameObject::GetColor());
	DrawSpriteText(UI::GetUIMessage(), { position.x - 50.0f,position.y }, 0.5f, textColor);

	if (m_isOpen)
	{
		for (const UI& gimmick : m_gimmicks)
		{
			const XMFLOAT2 gimmickPosition = gimmick.GetPosition();

			DrawSprite(gimmickPosition, gimmick.GetSize(), 0.0f, textureId, gimmick.GetColor());
			DrawSpriteText(gimmick.GetUIMessage(), { gimmickPosition.x - 50.0f,gimmickPosition.y }, 0.5f, textColor);
		}
	}
}

/*
* +-------------------------------------+
* File   : [UI.h]
* Author : íæùÑå´
* Date   : 2026/11/24
*
*
* ëSUIÇÃäÓíÍÉNÉâÉX
* +-------------------------------------+
*/
#include "UI.h"
#include "mouse.h"
using namespace DirectX;

UI::UI(DirectX::XMFLOAT2 position, DirectX::XMFLOAT2 size)
{
	GameObject::SetPosition(position);
	GameObject::SetSize(size);
}

bool UI::IsOnMouse(void)
{
	const XMFLOAT2 position = GameObject::GetPosition();
	const XMFLOAT2 size = GameObject::GetSize();

	const float top = position.y - size.y * 0.5f;
	const float bottom = position.y + size.y * 0.5f;
	const float left = position.x - size.x * 0.5f;
	const float right = position.x + size.x * 0.5f;

	const XMINT2 mousePosition = GetMousePosition();
	const float x = (float)mousePosition.x;
	const float y = (float)mousePosition.y;

	if (y<top || y>bottom)
	{
		return false;
	}
	if (x<left || x>right)
	{
		return false;
	}
	return true;
}

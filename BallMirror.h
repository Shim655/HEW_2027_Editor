/*
* +-------------------------------------+
* File   : [BallMirror.h]
* Author : íæùÑå´
* Date   : 2026/11/30
*
*
* ãtÇ…ìÆÇ≠É{Å[Éã
* +-------------------------------------+
*/
#pragma once

#include "Gimmick.h"

class BallMirror : public Gimmick
{
public:
	BallMirror();
	BallMirror(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation);

	void Initialize() override;
	void Finalize() override;
	void Update(b2WorldId worldId) override;
	void Draw() const override;
	void Reset(void) override;

private:
	static constexpr float RADIUS = 25.0f;

	DirectX::XMFLOAT2 m_resetPosition{ 0.0f,0.0f };
};
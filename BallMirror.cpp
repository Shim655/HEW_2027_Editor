/*
* +-------------------------------------+
* File   : [BallMirror.cpp]
* Author : 沈揆賢
* Date   : 2026/11/30
*
*
* 逆に動くボール
* +-------------------------------------+
*/
#include "BallMirror.h"
#include "main.h"
#include "sprite.h"
#include "color.h"
using namespace DirectX;

BallMirror::BallMirror()
	:Gimmick(GIMMICK_TYPE::BALL_MIRROR)
{
	GameObject::SetSize({ RADIUS * 2.0f,RADIUS * 2.0f });
}

BallMirror::BallMirror(b2WorldId worldId, DirectX::XMFLOAT2 position, float rotation)
	:Gimmick(GIMMICK_TYPE::BALL_MIRROR)
{
	GameObject::SetPosition(position);
	GameObject::SetRotation(rotation);
	GameObject::SetRigidBody(worldId, b2_dynamicBody);//動くオブジェクトに設定


	//物理属性の設定
	b2ShapeDef shape = b2DefaultShapeDef();
	shape.density = 1.0f;//重さ
	shape.material.friction = 0.5f;//摩擦
	shape.material.restitution = 0.0f;//弾力
	shape.enableContactEvents = true;//衝突判定をオンにする
	shape.userData = this;//衝突判定用のデータ

	//円の形に設定
	b2Circle circle;
	circle.center = { 0.0f,0.0f };//中心
	circle.radius = RADIUS;//半径
	GameObject::SetSize({ circle.radius * 2.0f,circle.radius * 2.0f });

	const RigidBody* rigidBody = GameObject::GetRigidBody();
	b2CreateCircleShape(rigidBody->GetBodyID(), &shape, &circle);

	m_resetPosition = position;
}

void BallMirror::Initialize()
{
	GameObject::SetTextureId(L"Asset\\Ball.png");
}

void BallMirror::Finalize()
{
}

void BallMirror::Update(b2WorldId worldId)
{

}

void BallMirror::Draw() const
{
	const RigidBody* rigidBody = GameObject::GetRigidBody();

	DrawSpriteScroll(
		rigidBody->GetPosition(),
		GameObject::GetSize(),
		rigidBody->GetRotation(),
		GameObject::GetTextureID(),
		GameObject::GetColor());
}

void BallMirror::Reset(void)
{
}

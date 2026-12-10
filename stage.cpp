//Box2Dライブラリーライセンス
/*
MIT License

Copyright (c) 2022 Erin Catto

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/

/*
* +-------------------------------------+
* File   : [stage.cpp]
* Author : 小原崚介
* Date   : 2026/11/20
*
*
* ステージIDを受け取り、ステージの初期化、更新、描画、後始末を行う
*
* +-------------------------------------+
*/
#include <cassert>
#include <fstream>
#include <sstream>
#include <DirectXMath.h>
#include <box2d.h>
#include "main.h"
#include "camera.h"
#include "keyboard.h"
#include "mouse.h"
#include "sprite.h"
#include "Gimmick.h"
#include "Ball.h"
#include "Goal.h"
#include "Block.h"
#include "JumpingPlatform.h"
#include "Split.h"
#include "Boost.h"
#include "BlockBreakable.h"
#include "BallBounce.h"
#include "Warp.h"
#include "StageData.h"
#include "selectDataScene.h"
#include "UIManager.h"
#include "stage.h"
#include "text.h"
using namespace DirectX;


static constexpr int MAX_GIMMICK = 100;
static constexpr float ROTATION_SPEED = 0.03f;
static constexpr XMFLOAT2 RESET_POSITION = { 200.0f,10.0f };


//Box2DのWorldの外でWorld内の物体との
//当たり判定の結果を保存する構造体
struct OverlapContext
{
	bool hit{ false };
	Gimmick* gimmickOverlap{ nullptr };
};


static Gimmick* g_pGimmicks[MAX_GIMMICK]{ nullptr };
static Gimmick* g_pPlayer{ nullptr };
static STAGE_STATE g_stageState{ STAGE_STATE::SETTING };
static bool g_settingOku{ false };

//Box2Dの物理エンジン用の変数
//Box2DはIDでオブジェクトを管理している
static b2WorldId g_worldId;
static b2WorldId g_worldOku;
static b2Vec2 g_gravity{ 0.0f,0.0f };

//-------------------------------------
//ここからプロトタイプ宣言
static void Setting(void);
static void SettingTemae(void);
static void SettingOku(void);
static void Run(void);
static OverlapContext CheckOverlap(b2WorldId worldId, XMFLOAT2 position, XMFLOAT2 size, float rotation);
static bool OverlapCallback(b2ShapeId shapeID, void* context);
//ここまで
//-------------------------------------

void InitializeStage()
{
	g_gravity = { 0.0f,300.0f };

	//セーブファイルを読み込む
	const SaveData saveData = GetDataSelected();
	if (saveData.exist)
	{
		std::ifstream stageData;
		stageData.open(saveData.path);
		assert(stageData.is_open());

		std::string line;
		char comma;
		char enter;
		int type;

		//重力データ
		std::getline(stageData, line);
		std::stringstream ss(line);
		ss >> g_gravity.x;
		ss >> comma;
		ss >> g_gravity.y;
		ss >> enter;

		//-------------------------------------
		//ここからBox2Dを使った物理エンジンの設定
		//Worldを作成
		b2WorldDef world = b2DefaultWorldDef();

		//重力設定
		world.gravity = g_gravity;
		g_worldId = b2CreateWorld(&world);
		g_worldOku = b2CreateWorld(&world);


		//ここまで
		//-------------------------------------

		//Worldを作成した後にギミックを追加する
		//ギミックデータ
		while (std::getline(stageData, line))
		{
			std::stringstream ss2(line);

			int type;
			XMFLOAT2 position;
			float rotation;
			int isOku;

			ss2 >> type;
			ss2 >> comma;
			ss2 >> position.x;
			ss2 >> comma;
			ss2 >> position.y;
			ss2 >> comma;
			ss2 >> rotation;
			ss2 >> comma;
			ss2 >> isOku;
			ss2 >> enter;

			if (isOku == 0)
			{
				SetGimmick((GIMMICK_TYPE)type, position, rotation, false);
			}
			else
			{
				SetGimmick((GIMMICK_TYPE)type, position, rotation, true);
			}
		};


		stageData.close();
	}

	g_stageState = STAGE_STATE::SETTING;
	g_settingOku = false;
}

void FinalizeStage(void)
{
	if (g_pPlayer)
	{
		delete g_pPlayer;
		g_pPlayer = nullptr;
	}

	for (int i = 0;i < MAX_GIMMICK;i++)
	{
		if (g_pGimmicks[i])
		{
			delete g_pGimmicks[i];
			g_pGimmicks[i] = nullptr;
		}
	}

	//Box2dのWorldを破壊
	b2DestroyWorld(g_worldId);
	b2DestroyWorld(g_worldOku);
}

void UpdateStage(void)
{
	switch (g_stageState)
	{
	case STAGE_STATE::SETTING:
		Setting();
		break;

	case STAGE_STATE::RUN:
		Run();
		break;

	default:
		break;
	}

	//破壊状態になったギミックを実際に破壊する
	for (Gimmick*& gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr)
		{
			continue;
		}

		if (gimmick->GetIsDestroy())
		{
			b2DestroyBody(gimmick->GetRigidBody()->GetBodyID());
			delete gimmick;
			gimmick = nullptr;
		}
	}


#if _DEBUG
	if (Keyboard_IsKeyTrigger(KK_ESCAPE))
	{
		//SetScene(SCENE::STAGE_SELECT);
	}
#endif
}

void DrawStage(void)
{
	//奥
	for (const Gimmick* gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy() || gimmick->GetGimmickType() == GIMMICK_TYPE::GOAL)
		{
			continue;
		}

		if (gimmick->GetIsOku() == false)
		{
			continue;
		}
		gimmick->Draw();
	}
	for (const Gimmick* gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy())
		{
			continue;
		}

		if (gimmick->GetGimmickType() == GIMMICK_TYPE::GOAL)
		{
			if (gimmick->GetIsOku() == false)
			{
				continue;
			}
			gimmick->Draw();
		}
	}

	//手前
	for (const Gimmick* gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy() || gimmick->GetGimmickType() == GIMMICK_TYPE::GOAL)
		{
			continue;
		}

		if (gimmick->GetIsOku())
		{
			continue;
		}
		gimmick->Draw();
	}
	for (const Gimmick* gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy())
		{
			continue;
		}

		if (gimmick->GetGimmickType() == GIMMICK_TYPE::GOAL)
		{
			if (gimmick->GetIsOku())
			{
				continue;
			}
			gimmick->Draw();
		}
	}

	if (g_pPlayer && g_stageState == STAGE_STATE::SETTING)
	{
		const XMINT2 mousePosition = GetMousePosition();
		const XMFLOAT2 drawPosition{ (float)mousePosition.x,(float)mousePosition.y };

		if (g_settingOku)
		{
			DrawSpriteZoom(drawPosition, g_pPlayer->GetSize(), g_pPlayer->GetRotation(), g_pPlayer->GetTextureID(), g_pPlayer->GetColor(), true);
		}
		else
		{
			DrawSpriteZoom(drawPosition, g_pPlayer->GetSize(), g_pPlayer->GetRotation(), g_pPlayer->GetTextureID(), g_pPlayer->GetColor(), false);
		}
	}

	constexpr XMFLOAT2 textPosition = { 10.0f,700.0f };
	constexpr float textSize = 0.5f;
	if (g_settingOku)
	{
		DrawSpriteText(L"奥", textPosition, textSize);
	}
	else
	{
		DrawSpriteText(L"手前", textPosition, textSize);
	}

#if _DEBUG

#endif
}

Gimmick* SetGimmick(GIMMICK_TYPE type, XMFLOAT2 position, float rotation, bool isOku, XMFLOAT2 linearVelocity)
{
	b2WorldId worldId;
	if (isOku)
	{
		worldId = g_worldOku;

	}
	else
	{
		worldId = g_worldId;
	}
	for (int i = 0;i < MAX_GIMMICK;i++)
	{
		if (g_pGimmicks[i])
		{
			continue;
		}

		switch (type)
		{
		case GIMMICK_TYPE::BALL:
			g_pGimmicks[i] = new Ball(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::GOAL:
			g_pGimmicks[i] = new Goal(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BLOCK:
			g_pGimmicks[i] = new Block(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::JUMP:
			g_pGimmicks[i] = new JumpingPlatform(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::SPLIT:
			g_pGimmicks[i] = new Split(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::WARP:
			g_pGimmicks[i] = new Warp(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BOOST:
			g_pGimmicks[i] = new Boost(worldId, position, rotation);
			break;
		case GIMMICK_TYPE::BLOCK_BREAKABLE:
			g_pGimmicks[i] = new BlockBreakable(worldId, position, rotation, 0);
			break;
		case GIMMICK_TYPE::BALL_BOUNCE:
			g_pGimmicks[i] = new BallBounce(worldId, position, rotation);
			break;
		default:
			break;
		}

		if (g_pGimmicks[i])
		{
			g_pGimmicks[i]->Initialize();
			b2Body_SetLinearVelocity(g_pGimmicks[i]->GetRigidBody()->GetBodyID(), { linearVelocity.x,linearVelocity.y });
			if (isOku)
			{
				g_pGimmicks[i]->SetOku(true);
			}
			else
			{
				g_pGimmicks[i]->SetOku(false);
			}
			return g_pGimmicks[i];
		}
	}

	return nullptr;
}

void PlayerGetGimmick(GIMMICK_TYPE type)
{
	if (g_pPlayer)
	{
		return;
	}


	switch (type)
	{
	case GIMMICK_TYPE::BALL:
		g_pPlayer = new Ball;
		break;

	case GIMMICK_TYPE::GOAL:
		g_pPlayer = new Goal;
		break;

	case GIMMICK_TYPE::BLOCK:
		g_pPlayer = new Block;
		break;

	case GIMMICK_TYPE::JUMP:
		g_pPlayer = new JumpingPlatform;
		break;

	case GIMMICK_TYPE::SPLIT:
		g_pPlayer = new Split;
		break;

	case GIMMICK_TYPE::WARP:
		g_pPlayer = new Warp;
		break;

	case GIMMICK_TYPE::BOOST:
		g_pPlayer = new Boost;
		break;

	case GIMMICK_TYPE::BLOCK_BREAKABLE:
		g_pPlayer = new BlockBreakable;
		break;

	case GIMMICK_TYPE::BALL_BOUNCE:
		g_pPlayer = new BallBounce;
		break;

	default:
		break;
	}

	if (g_pPlayer)
	{
		g_pPlayer->Initialize();
		if (g_settingOku)
		{
			g_pPlayer->SetOku(true);
		}
		else
		{
			g_pPlayer->SetOku(false);
		}
	}
}

void SetStageState(STAGE_STATE state)
{
	if (state == STAGE_STATE::SETTING)
	{
		for (Gimmick* gimmick : g_pGimmicks)
		{
			if (gimmick == nullptr)
			{
				continue;
			}
			gimmick->Reset();
		}
	}

	g_stageState = state;
}

void Setting(void)
{
	if (g_settingOku)
	{
		SettingOku();

	}
	else
	{
		SettingTemae();
	}
}

void Run(void)
{
	//-------------------------------------
	//ここから物理のシミュレーション
	//更新フレーム
	constexpr float timeStep = 1.0f / 60.0f;//60fps

	//シミュレーションする回数
	//数字が高いほどリアルになるが、処理が重くなる
	constexpr int subStepCount = 4;

	b2World_Step(g_worldId, timeStep, subStepCount);
	b2World_Step(g_worldOku, timeStep, subStepCount);

	//ここまで
	//-------------------------------------

	for (Gimmick* gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr || gimmick->GetEnable() == false || gimmick->GetIsDestroy())
		{
			continue;
		}

		if (gimmick->GetIsOku())
		{
			gimmick->Update(g_worldOku);
		}
		else
		{
			gimmick->Update(g_worldId);
		}
	}
}

void SaveStageData(void)
{
	const SaveData saveData = GetDataSelected();
	if (saveData.exist)
	{
		std::ofstream stageData;
		stageData.open(saveData.path);
		assert(stageData.is_open());

		//重力データ
		stageData << g_gravity.x;
		stageData << ',';
		stageData << g_gravity.y;
		stageData << '\n';

		//ギミックデータ
		for (const Gimmick* gimmick : g_pGimmicks)
		{
			if (gimmick == nullptr)
			{
				continue;
			}

			const RigidBody* rigidBody = gimmick->GetRigidBody();

			stageData << (int)gimmick->GetGimmickType();
			stageData << ',';
			stageData << rigidBody->GetPosition().x;
			stageData << ',';
			stageData << rigidBody->GetPosition().y;
			stageData << ',';
			stageData << rigidBody->GetRotation();
			stageData << ',';
			if (gimmick->GetIsOku())
			{
				stageData << 1;
			}
			else
			{
				stageData << 0;
			}
			stageData << '\n';
		}


		stageData.close();
	}
}

void DeleteAllStageGimmicks(void)
{
	for (Gimmick*& gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr)
		{
			continue;
		}

		gimmick->Destroy();
	}
}

void DeleteGimmick(b2BodyId bodyId)
{
	for (Gimmick*& gimmick : g_pGimmicks)
	{
		if (gimmick == nullptr)
		{
			continue;
		}

		if (B2_ID_EQUALS(bodyId, gimmick->GetRigidBody()->GetBodyID()))
		{
			gimmick->Destroy();
			break;
		}
	}
}

void SettingTemae(void)
{
	if (Keyboard_IsKeyTrigger(KK_Z))
	{
		g_settingOku = true;
	}
	//Player
	//マウスの座標をカメラに合わせて補正
	XMFLOAT2 playerPosition;
	const XMINT2 mousePosition = GetMousePosition();
	const XMFLOAT3 cameraOffset = GetCameraOffset();
	const float centerX = SCREEN_WIDTH * 0.5f;
	const float centerY = SCREEN_HEIGHT * 0.5f;
	playerPosition.x = (float)mousePosition.x;
	playerPosition.y = (float)mousePosition.y;
	playerPosition.x = centerX + (playerPosition.x - centerX) / cameraOffset.z;
	playerPosition.y = centerY + (playerPosition.y - centerY) / cameraOffset.z;
	playerPosition.x -= cameraOffset.x;
	playerPosition.y -= cameraOffset.y;


	if (g_pPlayer)
	{
		g_pPlayer->SetPosition(playerPosition);

		//回転
		if (Keyboard_IsKeyDown(KK_Q))
		{
			g_pPlayer->SetRotation(g_pPlayer->GetRotation() - ROTATION_SPEED);
		}
		if (Keyboard_IsKeyDown(KK_E))
		{
			g_pPlayer->SetRotation(g_pPlayer->GetRotation() + ROTATION_SPEED);
		}

		//配置
		if (GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			SetGimmick(g_pPlayer->GetGimmickType(), g_pPlayer->GetPosition(), g_pPlayer->GetRotation(), false);
			delete g_pPlayer;
			g_pPlayer = nullptr;
		}

		//削除
		if (Keyboard_IsKeyTrigger(KK_DELETE))
		{
			delete g_pPlayer;
			g_pPlayer = nullptr;
		}
	}
	else
	{
		//ステージ上のギミックを選択
		const OverlapContext overlap = CheckOverlap(g_worldId, playerPosition, { 50.0f,50.0f }, 0.0f);
		if (overlap.hit && GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			const GIMMICK_TYPE type = overlap.gimmickOverlap->GetGimmickType();

			DeleteGimmick(overlap.gimmickOverlap->GetRigidBody()->GetBodyID());
			PlayerGetGimmick(type);
		}
	}
}

void SettingOku(void)
{
	if (Keyboard_IsKeyTrigger(KK_Z))
	{
		g_settingOku = false;
	}

	//マウスの座標をカメラに合わせて補正
	XMFLOAT2 playerPosition;
	const XMINT2 mousePosition = GetMousePosition();
	XMFLOAT3 cameraOffset = GetCameraOffset();
	cameraOffset.x *= 0.5f;
	cameraOffset.y *= 0.5f;
	cameraOffset.z *= 0.5f;
	const float centerX = SCREEN_WIDTH * 0.5f;
	const float centerY = SCREEN_HEIGHT * 0.5f;
	playerPosition.x = (float)mousePosition.x;
	playerPosition.y = (float)mousePosition.y;
	playerPosition.x = centerX + (playerPosition.x - centerX) / cameraOffset.z;
	playerPosition.y = centerY + (playerPosition.y - centerY) / cameraOffset.z;
	playerPosition.x -= cameraOffset.x;
	playerPosition.y -= cameraOffset.y;


	if (g_pPlayer)
	{
		g_pPlayer->SetPosition(playerPosition);

		//回転
		if (Keyboard_IsKeyDown(KK_Q))
		{
			g_pPlayer->SetRotation(g_pPlayer->GetRotation() - ROTATION_SPEED);
		}
		if (Keyboard_IsKeyDown(KK_E))
		{
			g_pPlayer->SetRotation(g_pPlayer->GetRotation() + ROTATION_SPEED);
		}

		//配置
		if (GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			SetGimmick(g_pPlayer->GetGimmickType(), g_pPlayer->GetPosition(), g_pPlayer->GetRotation(), true);
			delete g_pPlayer;
			g_pPlayer = nullptr;
		}

		//削除
		if (Keyboard_IsKeyTrigger(KK_DELETE))
		{
			delete g_pPlayer;
			g_pPlayer = nullptr;
		}
	}
	else
	{
		//ステージ上のギミックを選択
		const OverlapContext overlap = CheckOverlap(g_worldOku, playerPosition, { 50.0f,50.0f }, 0.0f);
		if (overlap.hit && GetMouseState(MOUSE::BUTTON_LEFT_UP))
		{
			const GIMMICK_TYPE type = overlap.gimmickOverlap->GetGimmickType();

			DeleteGimmick(overlap.gimmickOverlap->GetRigidBody()->GetBodyID());
			PlayerGetGimmick(type);
		}
	}
}

OverlapContext CheckOverlap(b2WorldId worldId, XMFLOAT2 position, XMFLOAT2 size, float rotation)
{
	//仮想の物体を作成
	b2Polygon box = b2MakeBox(size.x * 0.5f, size.y * 0.5f);
	b2ShapeProxy proxy = b2MakeOffsetProxy(
		box.vertices, box.count, box.radius,
		{ position.x,position.y }, b2MakeRot(rotation));

	//フィルター
	b2QueryFilter filter = b2DefaultQueryFilter();

	//当たり判定の結果
	OverlapContext result;

	//当たり判定を行う
	b2World_OverlapShape(
		worldId,
		{ 0.0f,0.0f },
		&proxy,
		filter,
		OverlapCallback,
		&result);


	return result;
}

bool OverlapCallback(b2ShapeId shapeID, void* context)
{
	//当たった物体を発見
	OverlapContext* result = static_cast<OverlapContext*>(context);
	result->hit = true;
	result->gimmickOverlap = static_cast<Gimmick*>(b2Shape_GetUserData(shapeID));

	//発見したら終了
	return false;
}

STAGE_STATE GetStageState(void)
{
	return g_stageState;
}

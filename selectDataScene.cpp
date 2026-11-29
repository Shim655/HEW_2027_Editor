/*
* +-------------------------------------+
* File   : [selectDataScene.cpp]
* Author : 沈揆賢
* Date   : 2026/11/22
*
*
* 編集するデーターを選択するシーン
* +-------------------------------------+
*/
#include <Windows.h>
#include <DirectXMath.h>
#include "main.h"
#include "camera.h"
#include "keyboard.h"
#include "mouse.h"
#include "text.h"
#include "color.h"
#include "selectDataScene.h"
using namespace DirectX;

static constexpr int MAX_SAVE_DATA = 100;
static constexpr float TEXT_SPACE = 50.0f;



static SaveData* g_saveData[MAX_SAVE_DATA]{ nullptr };
static SaveData g_dataSelected;
static int g_index{ 0 };
static XMFLOAT2 g_textPosition{ 0.0f,0.0f };

void InitializeSelectDataScene(void)
{
	//---------------------------------
	//ここからセーブデータを読み込む
	WIN32_FIND_DATAW dataFound;

	HANDLE hFind = FindFirstFileW(L"SaveData\\*.txt", &dataFound);

	for (int i = 0;i < MAX_SAVE_DATA;i++)
	{
		//.txtファイルのみ処理する
		if ((dataFound.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) == false)
		{
			g_saveData[i] = new SaveData;
			g_saveData[i]->fileName = dataFound.cFileName;
			g_saveData[i]->path = std::wstring{ L"SaveData\\" } + dataFound.cFileName;
			g_saveData[i]->exist = true;
		}

		//次のファイルが見つからないと終了
		if (FindNextFileW(hFind, &dataFound) == false)
		{
			break;
		}
	}

	FindClose(hFind);
	//ここまで
	//---------------------------------

	InitializeCamera();

	g_index = 0;
	g_textPosition = { 50.0f,300.0f };
}

void FinalizeSelectDataScene(void)
{
	for (int i = 0;i < MAX_SAVE_DATA;i++)
	{
		if (g_saveData[i])
		{
			delete g_saveData[i];
			g_saveData[i] = nullptr;
		}
	}
}

void UpdateSelectDataScene(void)
{
	//UpdateCamera();

	if (Keyboard_IsKeyTrigger(KK_UP) || GetMouseState(MOUSE::WHEEL_UP))
	{
		g_index--;
		if (g_index < 0)
		{
			g_index = 0;
		}
		else
		{
			g_textPosition.y += TEXT_SPACE;
		}
	}
	if (Keyboard_IsKeyTrigger(KK_DOWN) || GetMouseState(MOUSE::WHEEL_DOWN))
	{
		g_index++;
		if (g_index >= MAX_SAVE_DATA)
		{
			g_index = MAX_SAVE_DATA - 1;
		}
		else
		{
			g_textPosition.y -= TEXT_SPACE;
		}
	}
	if (Keyboard_IsKeyTrigger(KK_ENTER))
	{
		if (g_saveData[g_index])
		{
			g_dataSelected.fileName = g_saveData[g_index]->fileName;
			g_dataSelected.path = g_saveData[g_index]->path;
			g_dataSelected.exist = g_saveData[g_index]->exist;

			SetScene(SCENE::EDIT);
		}
		else
		{
			g_dataSelected.exist = false;
		}
		//SetScene(SCENE::EDIT);
	}


}

void DrawSelectDataScene(void)
{
	std::wstring text;
	XMFLOAT2 textPosition;
	XMFLOAT4 textColor;
	float scale;

	for (int i = 0;i < MAX_SAVE_DATA;i++)
	{
		textPosition = { g_textPosition.x,g_textPosition.y + (TEXT_SPACE * i) };


		if (i == g_index)
		{
			textColor = GetColorCode(COLOR::WHITE);
			scale = 1.0f;
		}
		else
		{
			textColor = GetColorCode(COLOR::BLACK, 0.3f);
			scale = 0.8f;
		}

		if (g_saveData[i] == nullptr)
		{
			text = std::to_wstring(i) + std::wstring{ L" : NO DATA" };
		}
		else
		{
			text = std::to_wstring(i) + std::wstring{ L" : " } + g_saveData[i]->fileName;
		}
		DrawSpriteText(text, textPosition, scale, textColor);
	}
}

const SaveData& GetDataSelected(void)
{
	return g_dataSelected;
}
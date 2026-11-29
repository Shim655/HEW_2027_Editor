/*
* +-------------------------------------+
* File   : UIŠÇ—E§Œä[UIManager.cpp]
* Author : ’¾„Œ«
* Date   : 2026/11/01
*
*
*
* +-------------------------------------+
*/
#include "UI_GetGimmick.h"
#include "UI_Play.h"
#include "UI_SaveData.h"
#include "UI_DeleteGimmick.h"
#include "UI_GoBack.h"
using namespace DirectX;

static UI* g_pUIs[10]{ nullptr };


void InitializeUIManager(void)
{
	g_pUIs[0] = new UI_GetGimmick({ 100.0f,30.0f }, { 100.0f,50.0f });
	g_pUIs[1] = new UI_Play({ 300.0f,30.0f }, { 100.0f,50.0f });
	g_pUIs[2] = new UI_DeleteGimmick({ 500.0f,30.0f }, { 100.0f,50.0f });
	g_pUIs[3] = new UI_SaveData({ 700.0f,30.0f }, { 100.0f,50.0f });
	g_pUIs[4] = new UI_GoBack({ 1200.0f,30.0f }, { 100.0f,50.0f });


	for (UI* UI : g_pUIs)
	{
		if (UI == nullptr)
		{
			continue;
		}

		UI->Initialize();
	}
}

void FinalizeUIManager(void)
{
	for (UI*& UI : g_pUIs)
	{
		if (UI)
		{
			delete UI;
			UI = nullptr;
		}
	}
}

void UpdateUIManager(void)
{
	for (UI* UI : g_pUIs)
	{
		if (UI == nullptr)
		{
			continue;
		}

		UI->Update();
	}
}

void DrawUIManager(void)
{
	for (const UI* UI : g_pUIs)
	{
		if (UI == nullptr)
		{
			continue;
		}

		UI->Draw();
	}
}
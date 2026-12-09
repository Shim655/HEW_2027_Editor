/*
* +-------------------------------------+
* File   : [editScene.cpp]
* Author : 沈揆賢
* Date   : 2026/11/22
*
*
* 編集を行うシーン
* +-------------------------------------+
*/
#include "camera.h"
#include "stage.h"
#include "UIManager.h"


void InitializeEditScene(void)
{
	InitializeCamera();
	InitializeStage();
	InitializeUIManager();

}

void FinalizeEditScene(void)
{
	FinalizeStage();
	FinalizeUIManager();
}

void UpdateEditScene(void)
{
	UpdateCamera();
	//UpdateUIManager();
	UpdateStage();
	UpdateUIManager();
}

void DrawEditScene(void)
{
	DrawStage();
	DrawUIManager();
}

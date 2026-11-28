/*
* +-------------------------------------+
* File   : [selectDataScene.h]
* Author : 沈揆賢
* Date   : 2026/11/22
*
*
* 編集するデーターを選択するシーン
* +-------------------------------------+
*/
#pragma once

struct SaveData
{
	std::wstring fileName;
	std::wstring path;
	bool exist{ false };
};


void InitializeSelectDataScene(void);
void FinalizeSelectDataScene(void);
void UpdateSelectDataScene(void);
void DrawSelectDataScene(void);

const SaveData& GetDataSelected(void);
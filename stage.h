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
* File   : [stage.h]
* Author : 小原崚介
* Date   : 2026/11/20
*
*
* ステージIDを受け取り、ステージの初期化、更新、描画、後始末を行う
*
* +-------------------------------------+
*/
#pragma once

#include"Gimmick.h"


enum class STAGE_STATE
{
	SETTING,
	RUN,
};


void InitializeStage(void);
void FinalizeStage(void);
void UpdateStage(void);
void DrawStage(void);

void PlayerGetGimmick(GIMMICK_TYPE type);
void SetStageState(STAGE_STATE state);
void SaveStageData(void);
void DeleteGimmick(b2BodyId bodyId);
void DeleteAllStageGimmicks(void);
STAGE_STATE GetStageState(void);
Gimmick* SetGimmick(GIMMICK_TYPE type, DirectX::XMFLOAT2 position, float rotation, bool isOku, DirectX::XMFLOAT2 linearVelocity = { 0.0f,0.0f });




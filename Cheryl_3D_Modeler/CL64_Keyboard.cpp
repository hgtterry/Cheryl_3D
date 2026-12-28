/*
Copyright (c) 2024 - 2026 HGT_Software W.T.Flanigan H.C.Flanigan

Cheryl 3D Modeler

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
*/

#include "pch.h"
#include "CL64_App.h"
#include "CL64_Keyboard.h"

#define KEYDOWN(key) (GetAsyncKeyState(key) & 0x8000 ? 1 : 0)

CL64_Keyboard::CL64_Keyboard(void)
{
	Mouse_Wheel_Zoom = 10.5;
}

CL64_Keyboard::~CL64_Keyboard(void)
{
}

// *************************************************************************
// *		Keyboard_Mode_Model:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Keyboard::Keyboard_Mode_Model(float deltaTime)
{
	bool Update = false;

	auto& m_Listener = App->CL_Ogre->Main_Listener; // Local Pointer to the 3D Frame Listener

	// Define movement rate based on sensitivity
	float rate = (m_Listener->mMoveSensitivity / 1000) * 4;
	Ogre::Vector3 oldPos = m_Listener->mCamNode->getPosition();

	// Pan Up E key 
	if (GetAsyncKeyState(69) < 0)
	{
		m_Listener->mCamNode->setPosition(oldPos.x, oldPos.y += rate, oldPos.z);
		Update = true;
	}

	// Pan Down Q Key
	if (GetAsyncKeyState(81) < 0)
	{
		m_Listener->mCamNode->setPosition(oldPos.x, oldPos.y -= rate, oldPos.z);
		Update = true;
	}

	// Forward and Backward movement
	if (GetAsyncKeyState(87) < 0) // W Key Forward
	{
		m_Listener->mTranslateVector.z = -m_Listener->mMoveScale * 1;
		Update = true;
	}
	else if (GetAsyncKeyState(83) < 0) // S Key Back
	{
		m_Listener->mTranslateVector.z = m_Listener->mMoveScale * 1;
		Update = true;
	}

	// Pan Left A Key
	if (GetAsyncKeyState(65) < 0)
	{
		m_Listener->mTranslateVector.x = -m_Listener->mMoveScale;
		Update = true;
	}

	// Pan Right  D Key
	if (GetAsyncKeyState(68) < 0)
	{
		m_Listener->mTranslateVector.x = m_Listener->mMoveScale;
		Update = true;
	}

	// -------------------------- Escape 
	if (KEYDOWN(0x54))
	{
		App->CL_ImGui_System_Data->Selected_System_Page = 2;

		if (App->CL_ImGui_System_Data->flag_System_Viewer_Active == false)
		{
			App->CL_ImGui_System_Data->Start_Ogre_Window();
			Sleep(300);
		}
		else
		{
			App->CL_ImGui_System_Data->flag_System_Viewer_Active = false;
			App->CL_ImGui_System_Data->Close_OgreWindow();
			EndDialog(App->CL_ImGui_System_Data->SD_Dlg_hWnd, 0);
			Sleep(300);
		}
	}

	if (Update == true)
	{
		//App->CL_Doc->UpdateAllViews(Enums::UpdateViews_Grids);
	}
}

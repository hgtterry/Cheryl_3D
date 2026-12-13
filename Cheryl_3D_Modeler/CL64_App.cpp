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

CL64_App::CL64_App(void)
{
	CL_Render_Map =		nullptr;
	CL_Views_Com =		nullptr;
	CL_View_Top_Left =	nullptr;
	//CL_View_Top_Right = nullptr;
	//CL_View_Bottom_Left = nullptr;
	//CL_View_3D = nullptr;

	hInst = nullptr;
	MainHwnd = nullptr;

	App_Directory_FullPath[0] = 0;
}

CL64_App::~CL64_App(void)
{
}

// *************************************************************************
// *				InitApp:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_App::InitApp(void)
{
	CL_Render_Map =		new CL64_Render_Map();
	CL_Views_Com =		new CL64_Views_Com();
	CL_View_Top_Left =	new CL64_View_Top_Left();
	//CL_View_Top_Right = new CL64_View_Top_Right();
	//CL_View_Bottom_Left = new CL64_View_Bottom_Left();
	//CL_View_3D = new CL64_View_3D();

}

// *************************************************************************
// *			SetMainWinCentre:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_App::SetMainWinCentre(void) const
{
	int ClientWidth_X = GetSystemMetrics(SM_CXSCREEN);
	int ClientHeight_Y = GetSystemMetrics(SM_CYSCREEN);

	RECT Control;
	GetClientRect(MainHwnd, &Control);

	int AllX = (ClientWidth_X / 2) - (Control.right / 2) - 10;
	int AllY = (ClientHeight_Y / 2) - (Control.bottom / 2) - 30;

	SetWindowPos(MainHwnd, NULL, AllX, AllY, 0, 0, SWP_NOSIZE);
}

// *************************************************************************
// *			Say_Win:- Terry and Hazel Flanigan 2026					   *
// *************************************************************************
void CL64_App::Say_Win(const char* Message)
{
	MessageBox(App->MainHwnd, Message, "Message", MB_OK);
}

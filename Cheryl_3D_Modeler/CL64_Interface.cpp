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
#include "CL64_Interface.h"

CL64_Interface::CL64_Interface()
{
	flag_Grids_Are_Visible = false;
}

CL64_Interface::~CL64_Interface()
{
}

// *************************************************************************
// *			Show_Grid_Windows:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Interface::Show_Grid_Windows(bool Show)
{
	if (Show == true)
	{
		ShowWindow(App->CL_View_Top_Left->Top_Left_Window_Hwnd, true);
		ShowWindow(App->CL_View_Top_Right->Top_Right_Window_Hwnd, true);
		ShowWindow(App->CL_View_Bottom_Left->Bottom_Left_Window_Hwnd, true);
		ShowWindow(App->CL_View_3D->Bottom_Right_Window_Hwnd, true);

		flag_Grids_Are_Visible = true;
	}
	else
	{
		ShowWindow(App->CL_View_Top_Left->Top_Left_Window_Hwnd, false);
		ShowWindow(App->CL_View_Top_Right->Top_Right_Window_Hwnd, false);
		ShowWindow(App->CL_View_Bottom_Left->Bottom_Left_Window_Hwnd, false);
		ShowWindow(App->CL_View_3D->Bottom_Right_Window_Hwnd, false);

		flag_Grids_Are_Visible = false;
	}
}

// *************************************************************************
// *		Resize_Top_ToolBar_Dlg:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Interface::Resize_Top_ToolBar_Dlg(void)
{
	RECT rcl;
	GetClientRect(App->MainHwnd, &rcl);
	MoveWindow(App->CL_Top_ToolBar->Top_ToolBar_Dlg_hWnd, 0, 0, rcl.right, 75, true);
	UpdateWindow(App->CL_Top_ToolBar->Top_ToolBar_Dlg_hWnd);
}
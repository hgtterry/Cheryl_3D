/*
Copyright (c) 2024 - 2027 HGT_Software W.T.Flanigan H.C.Flanigan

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
#include "resource.h"
#include "CL64_App.h"
#include "CL64_Top_ToolBar.h"

CL64_Top_ToolBar::CL64_Top_ToolBar(void)
{
	Top_ToolBar_Dlg_hWnd = nullptr;
}

CL64_Top_ToolBar::~CL64_Top_ToolBar(void)
{
}

// *************************************************************************
// *	  		Start_Top_ToolBar:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Top_ToolBar::Start_Top_ToolBar()
{
	Top_ToolBar_Dlg_hWnd = CreateDialog(App->hInst, (LPCTSTR)IDD_TOP_TOOLBAR, App->MainHwnd, (DLGPROC)Proc_Top_ToolBar);

}

// *************************************************************************
// *        	Proc_Top_ToolBar:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
LRESULT CALLBACK CL64_Top_ToolBar::Proc_Top_ToolBar(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{

	case WM_INITDIALOG:
	{
		HFONT Font;
		Font = CreateFont(-20, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, OUT_TT_ONLY_PRECIS, 0, 0, 0, "Courier Black");
		SendDlgItemMessage(hDlg, IDC_ST_MODELNAME, WM_SETFONT, (WPARAM)Font, MAKELPARAM(TRUE, 0));

		char buff[MAX_PATH];
		sprintf(buff, "%s %s", "Model:", App->CL_File->Loaded_FileName);
		SetDlgItemText(hDlg, IDC_ST_MODELNAME, buff);

		return TRUE;
	}

	case WM_CTLCOLORDLG:
	{
		return (LONG)App->Brush_Top_ToolBar;
	}

	case WM_CTLCOLORSTATIC:
	{
		if (GetDlgItem(hDlg, IDC_ST_MODELNAME) == (HWND)lParam)
		{
			SetBkColor((HDC)wParam, RGB(0, 255, 0));
			SetTextColor((HDC)wParam, RGB(255, 255, 255));
			SetBkMode((HDC)wParam, TRANSPARENT);
			return (UINT)App->Brush_Top_ToolBar;
		}
		return FALSE;
	}

	case WM_COMMAND:
	{
		//if (LOWORD(wParam) == IDOK)
		//{
		//	//App->CL_Properties_Tabs->Enable_Tabs_Dlg(true);
		//	EndDialog(hDlg, LOWORD(wParam));
		//	return TRUE;
		//}

		//if (LOWORD(wParam) == IDCANCEL)
		//{
		//	//App->CL_Properties_Tabs->Enable_Tabs_Dlg(true);
		//	EndDialog(hDlg, LOWORD(wParam));
		//	return TRUE;
		//}
	}
	}

	return FALSE;
}

// *************************************************************************
// *	  		Set_Loaded_Filename:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Top_ToolBar::Set_Loaded_Filename()
{
	char buff[MAX_PATH];
	sprintf(buff, "%s %s", "Model:", App->CL_File->Loaded_FileName);
	SetDlgItemText(Top_ToolBar_Dlg_hWnd, IDC_ST_MODELNAME, buff);
}

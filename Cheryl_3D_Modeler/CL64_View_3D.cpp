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
#include "resource.h"
#include "CL64_App.h"
#include "CL64_View_3D.h"

CL64_View_3D::CL64_View_3D()
{
	VCam_3D = { 0 };

	Bottom_Right_Window_Hwnd = nullptr;
	Bottom_3D_Banner = nullptr;
}

CL64_View_3D::~CL64_View_3D()
{
}

// *************************************************************************
// *		 Create_3D_Bottom_Right:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_View_3D::Create_3D_Bottom_Right()
{
	VCam_3D = new ViewVars;

	Set_VCam_3D_Defaults();

	App->CL_View_3D->Bottom_Right_Window_Hwnd = CreateDialog(App->hInst, (LPCTSTR)IDD_MAP_BOTTOM_RIGHT, App->CL_Views_Com->Main_View_Dlg_Hwnd, (DLGPROC)Proc_Bottom_Right_Window);

	//VCam_3D->hDlg = Bottom_Right_Window_Hwnd;

	//App->CL_Ogre->RenderHwnd = RenderWin3D_hWnd;
}

// *************************************************************************
// *		Proc_Bottom_Right_Window:- Terry Mo and Hazel 2026			   *
// *************************************************************************
LRESULT CALLBACK CL64_View_3D::Proc_Bottom_Right_Window(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{

	case WM_INITDIALOG:
	{
		SendDlgItemMessage(hDlg, IDC_ST_3D_TITLE, WM_SETFONT, (WPARAM)App->Font_CB10, MAKELPARAM(TRUE, 0));
		App->CL_View_3D->Bottom_3D_Banner = GetDlgItem(hDlg, IDC_ST_3D_TITLE);

		//App->CL_View_3D->RenderWin3D_hWnd = CreateDialog(App->hInst, (LPCTSTR)IDD_MAP_RENDER_WINDOW, hDlg, (DLGPROC)Proc_3D_Window);
		return TRUE;
	}

	case WM_CTLCOLORSTATIC:
	{
		if (GetDlgItem(hDlg, IDC_ST_3D_TITLE) == (HWND)lParam)
		{
			/*if (App->CL_Views_Com->Selected_Window == Enums::Selected_Map_View_3D)
			{
				SetBkColor((HDC)wParam, RGB(0, 255, 0));
				SetTextColor((HDC)wParam, RGB(0, 0, 0));
				SetBkMode((HDC)wParam, TRANSPARENT);
				return (UINT)App->Brush_Green;
			}
			else
			{*/
				SetBkColor((HDC)wParam, RGB(0, 255, 0));
				SetTextColor((HDC)wParam, RGB(0, 0, 0));
				SetBkMode((HDC)wParam, TRANSPARENT);
				return (LRESULT)App->Brush_But_Test;
			//}
		}

		return FALSE;
	}

	// Left Mouse Down
	case WM_LBUTTONDOWN:
	{
		auto& Views_Com = App->CL_Views_Com;

		//Views_Com->Current_View = App->CL_View_3D->VCam_3D;

		/*if (Views_Com->Selected_Window != Enums::Selected_Map_View_3D)
		{
			Views_Com->Set_Selected_View(Enums::Selected_Map_View_3D);
		}*/

		return 1;
	}

	// Right Mouse Down
	case WM_RBUTTONDOWN:
	{
		auto& Views_Com = App->CL_Views_Com;

		/*Views_Com->Current_View = App->CL_View_3D->VCam_3D;

		if (Views_Com->Selected_Window != Enums::Selected_Map_View_3D)
		{
			Views_Com->Set_Selected_View(Enums::Selected_Map_View_3D);
		}*/

		return 1;
	}

	case WM_CTLCOLORDLG:
	{
		//return (LONG)App->AppBackground;
	}
	case WM_COMMAND:
	{

	}
	break;

	}
	return FALSE;
}

// *************************************************************************
// *	  		Set_VCam_3D_Defaults:- Terry Mo and Hazel 2026			   *
// *************************************************************************
void CL64_View_3D::Set_VCam_3D_Defaults()
{
	strcpy(VCam_3D->Name, "Ogre_Window");
	VCam_3D->ViewType = VIEWOGRE;
	VCam_3D->ZoomFactor = 1.5;

	VCam_3D->XCenter = 310;
	VCam_3D->YCenter = 174;

	VCam_3D->XScreenScale = 0;
	VCam_3D->YScreenScale = 0;

	VCam_3D->Width = 310;
	VCam_3D->Height = 174;

	//App->CL_X_Maths->Vector3_Set(&VCam_3D->CamPos, 0, 0, 0);

	VCam_3D->MaxScreenScaleInv = 100;
}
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
#include "CL64_View_Top_Left.h"

CL64_View_Top_Left::CL64_View_Top_Left()
{
	VCam_TL = { 0 };
}

CL64_View_Top_Left::~CL64_View_Top_Left()
{
}

// *************************************************************************
// *		Create_Top_Left_Window:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_View_Top_Left::Create_Top_Left_Window()
{
	VCam_TL = new ViewVars;

	Set_VCam_TL_Defaults();

	/*Top_Left_Window_Hwnd = CreateDialog(App->hInst, (LPCTSTR)IDD_MAP_TOP_LEFT, App->CL_Views_Com->Main_View_Dlg_Hwnd, (DLGPROC)Proc_Top_Left_Window);

	VCam_TL->hDlg = Top_Left_Window_Hwnd;*/

}

// *************************************************************************
// *			Set_VCam_TL_Defaults:- Terry and Hazel Flanigan 2026	   *
// *************************************************************************
void CL64_View_Top_Left::Set_VCam_TL_Defaults()
{
	strcpy(VCam_TL->Name, "Top_Left");
	VCam_TL->ViewType = TOP_LEFT_VIEW;
	VCam_TL->ZoomFactor = 1.5;

	VCam_TL->XCenter = 310;
	VCam_TL->YCenter = 174;

	VCam_TL->XScreenScale = 0;
	VCam_TL->YScreenScale = 0;

	VCam_TL->Width = 310;
	VCam_TL->Height = 174;

	//App->CL_X_Maths->Vector3_Set(&VCam_TL->CamPos, 0, 0, 0);

	VCam_TL->MaxScreenScaleInv = 100;
}

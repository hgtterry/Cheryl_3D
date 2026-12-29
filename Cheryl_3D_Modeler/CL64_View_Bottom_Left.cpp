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
#include "CL64_View_Bottom_Left.h"

#define	VectorToSUB(a, b) (*((((float *)(&a))) + (b)))

CL64_View_Bottom_Left::CL64_View_Bottom_Left()
{
	VCam_BL = { 0 };
	m_brushDrawData_BL = { 0 };

	Bottom_Left_Window_Hwnd = nullptr;
	Bottom_Left_Banner_Hwnd = nullptr;

	m_GridSize = 128;
	m_GridSnapSize = 8;
	m_Zoom_Scale = (float)0.1;
	m_ZoomFactor = (float)0.5;
	BackGround_Brush = CreateSolidBrush(RGB(60, 60, 60));

	Pen_Fine_Grid = CreatePen(PS_SOLID, 0, RGB(0, 0, 0));
	m_Pen_Grid = CreatePen(PS_SOLID, 0, RGB(0, 112, 112));
	PenBrushes = CreatePen(PS_SOLID, 1, RGB(255, 255, 255));
	Pen_Camera = CreatePen(PS_SOLID, 0, RGB(0, 255, 0));

	Saved_Cam_Position = { 0 };

	m_MemoryhDC_BL = nullptr;
}

CL64_View_Bottom_Left::~CL64_View_Bottom_Left()
{
}

// *************************************************************************
// *		Create_Bottom_Left_Window:- Terry and Hazel Flanigan 2026	   *
// *************************************************************************
void CL64_View_Bottom_Left::Create_Bottom_Left_Window()
{

	VCam_BL = new ViewVars;

	Set_VCam_BL_Defaults();

	Bottom_Left_Window_Hwnd = CreateDialog(App->hInst, (LPCTSTR)IDD_MAP_BOTTOM_LEFT, 
		App->CL_Views_Com->Grids_View_BG_Dlg_Hwnd, (DLGPROC)Proc_Bottom_Left_Window);


	VCam_BL->hDlg = Bottom_Left_Window_Hwnd;
}

// *************************************************************************
// *		 Proc_Bottom_Left_Window:- Terry and Hazel Flanigan 2026	   *
// *************************************************************************
LRESULT CALLBACK CL64_View_Bottom_Left::Proc_Bottom_Left_Window(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{

	case WM_INITDIALOG:
	{
		SendDlgItemMessage(hDlg, IDC_ST_BL_TITLE, WM_SETFONT, (WPARAM)App->Font_CB10, MAKELPARAM(TRUE, 0));
		App->CL_View_Bottom_Left->Bottom_Left_Banner_Hwnd = GetDlgItem(hDlg, IDC_ST_BL_TITLE);

		return TRUE;
	}

	case WM_ERASEBKGND:
	{
		return (LRESULT)1;
	}

	case WM_CTLCOLORSTATIC:
	{
		if (GetDlgItem(hDlg, IDC_ST_BL_TITLE) == (HWND)lParam)
		{
			if (App->CL_Views_Com->Selected_Window == Enums::Selected_Map_View_BL)
			{
				SetBkColor((HDC)wParam, RGB(0, 255, 0));
				SetTextColor((HDC)wParam, RGB(0, 0, 0));
				SetBkMode((HDC)wParam, TRANSPARENT);
				return (LRESULT)App->Brush_Green;
			}
			else
			{
				SetBkColor((HDC)wParam, RGB(0, 255, 0));
				SetTextColor((HDC)wParam, RGB(0, 0, 0));
				SetBkMode((HDC)wParam, TRANSPARENT);
				return (LRESULT)App->Brush_But_Test;
			}
		}

		return FALSE;
	}

	/*case WM_CTLCOLORDLG:
	{
		return (LONG)App->AppBackground;
	}*/

	case WM_NOTIFY:
	{
		return CDRF_DODEFAULT;
	}

	case WM_SETCURSOR:
	{
		auto& Views_Com = App->CL_Views_Com;

		/*if (Views_Com->flag_Context_Menu_Active == true)
		{
			return false;
		}*/

		if (Views_Com->flag_Right_Button_Down == true || Views_Com->flag_Left_Button_Down == true)
		{
			return true;
		}
		/*else if (App->CL_Doc->mModeTool == ID_TOOLS_BRUSH_MOVEROTATEBRUSH)
		{
			SetCursor(Views_Com->hcBoth);
			return true;
		}
		else if (App->CL_Doc->mModeTool == ID_TOOLS_BRUSH_SCALEBRUSH)
		{
			return true;
		}
		else
		{
			return false;
		}*/

		return false;
	}

	case WM_MOUSEWHEEL:
	{
		auto& Views_Com = App->CL_Views_Com;

		// Check if the left mouse button is pressed
		if (Views_Com->flag_Left_Button_Down == true)
		{
			return 1;
		}

		// Process mouse wheel events only for the selected map view
		if (Views_Com->Selected_Window == Enums::Selected_Map_View_BL)
		{
			//Views_Com->flag_Wheel_Active = true;

			// Get the wheel rotation value
			if (Views_Com->flag_Left_Button_Down == false)
			{
				int zDelta = static_cast<short>(HIWORD(wParam)); // wheel rotation

				auto& View_Zoom = App->CL_View_Bottom_Left->VCam_BL->ZoomFactor;

				if (zDelta > 0)
				{
					View_Zoom += +App->CL_View_Bottom_Left->m_Zoom_Scale;
					RedrawWindow(App->CL_View_Bottom_Left->Bottom_Left_Window_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
					//App->CL_View_Bottom_Left->Redraw_Window_BL();
				}

				if (zDelta < 0)
				{
					View_Zoom += -App->CL_View_Bottom_Left->m_Zoom_Scale;
					RedrawWindow(App->CL_View_Bottom_Left->Bottom_Left_Window_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
					//App->CL_View_Bottom_Left->Redraw_Window_BL();
				}

			}

			return 1;
		}

		//Views_Com->flag_Wheel_Active = false;

		return 1;
	}

	case WM_MOUSEMOVE:
	{
		auto& Views_Com = App->CL_Views_Com;

		if (Views_Com->flag_Right_Button_Down == false && Views_Com->flag_Left_Button_Down == false)
		{
			return true;
		}

		POINT		RealCursorPosition;
		GetCursorPos(&RealCursorPosition);
		ScreenToClient(hDlg, &RealCursorPosition);

		App->CL_Views_Com->On_Mouse_Move(RealCursorPosition, hDlg);

		return 1;
	}

	// Left Mouse Down
	case WM_LBUTTONDOWN:
	{
		POINT		RealCursorPosition;
		GetCursorPos(&RealCursorPosition);
		ScreenToClient(hDlg, &RealCursorPosition);

		auto& Views_Com = App->CL_Views_Com;

		Views_Com->Current_View = App->CL_View_Bottom_Left->VCam_BL;

		if (Views_Com->Selected_Window != Enums::Selected_Map_View_BL)
		{
			Views_Com->Selected_Window = Enums::Selected_Map_View_BL;
			Views_Com->Update_Banners();
		}

		Views_Com->flag_Right_Button_Down = false;
		Views_Com->flag_Left_Button_Down = true;

		//Views_Com->On_Left_Button_Down(RealCursorPosition, hDlg);

		return 1;
	}

	case WM_LBUTTONUP:
	{
		POINT		RealCursorPosition;
		GetCursorPos(&RealCursorPosition);
		ScreenToClient(hDlg, &RealCursorPosition);

		auto& Views_Com = App->CL_Views_Com;

		Views_Com->Current_View = App->CL_View_Bottom_Left->VCam_BL;

		Views_Com->flag_Left_Button_Down = false;
		Views_Com->flag_Right_Button_Down = false;

		//Views_Com->On_Left_Button_Up(RealCursorPosition);

		return 1;
	}

	// Right Mouse Down
	case WM_RBUTTONDOWN:
	{
		auto& Views_Com = App->CL_Views_Com;

		Views_Com->Current_View = App->CL_View_Bottom_Left->VCam_BL;

		if (Views_Com->Selected_Window != Enums::Selected_Map_View_BL)
		{
			Views_Com->Selected_Window = Enums::Selected_Map_View_BL;
			Views_Com->Update_Banners();
		}

		GetCursorPos(&Views_Com->mStartPoint);
		ScreenToClient(hDlg, &Views_Com->mStartPoint);

		Views_Com->flag_Right_Button_Down = true;
		Views_Com->flag_Left_Button_Down = false;

		App->CUR = SetCursor(NULL);

		//App->CL_View_Bottom_Left->Saved_Cam_Position = App->CL_View_Bottom_Left->VCam_BL->CamPos;

		return 1;
	}

	// Right Mouse Up
	case WM_RBUTTONUP:
	{
		auto Maths_Lib = CL64_Lib_Maths();
		auto& Views_Com = App->CL_Views_Com;

		Views_Com->flag_Right_Button_Down = false;
		Views_Com->flag_Left_Button_Down = false;

		App->CUR = SetCursor(App->CUR);

		int cameraComparison = Maths_Lib.Vector3_Compare(&App->CL_View_Bottom_Left->VCam_BL->CamPos, &App->CL_View_Bottom_Left->Saved_Cam_Position, 0);

		if (cameraComparison == 1)
		{
			Views_Com->Current_View = App->CL_View_Bottom_Left->VCam_BL;
			Views_Com->Context_Grids_Menu(hDlg);
		}

		return 1;
	}

	case WM_COMMAND:
	{
		if (App->CL_Views_Com->Context_Grids_Command(LOWORD(wParam)))
		{
			return TRUE;
		}

		break;
	}

	case WM_PAINT:
	{
		if (App->flag_3D_Started == true)
		{
			App->CL_Views_Com->Current_View = App->CL_View_Bottom_Left->VCam_BL;
			App->CL_View_Bottom_Left->Draw_Screen_BL(hDlg);
		}

		return 0;
	}

	}

	return FALSE;
}
//#include "CL64_Render_Map.h"
// *************************************************************************
// *			Draw_Screen_BL:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_View_Bottom_Left::Draw_Screen_BL(HWND hwnd)
{
	// Initialize variables
	auto Render_Map = CL64_Render_Map();
	auto Box_Lib = CX_Box();
	auto& Views_Com = App->CL_Views_Com;

	int			inidx = 0;
	HDC RealhDC = GetDC(hwnd);
	m_MemoryhDC_BL = CreateCompatibleDC(RealhDC);

	RECT		Rect;

	// Get client rectangle and set current view dimensions
	GetClientRect(hwnd, &Rect);
	Rect.left--;
	Rect.bottom--;
	VCam_BL->Width = Rect.left;
	VCam_BL->Height = Rect.bottom;
	VCam_BL->XScreenScale = (float)Rect.left;
	VCam_BL->YScreenScale = (float)Rect.bottom;

	// Set up view box
	T_Vec3 XTemp;
	Box3d ViewBox;
	inidx = Render_Map.Render_GetInidx(VCam_BL);
	Box_Lib.Box3d_SetBogusBounds(&ViewBox);
	Render_Map.Render_ViewToWorld(VCam_BL, 0, 0, &XTemp);
	Box_Lib.Box3d_AddPoint(&ViewBox, XTemp.x, XTemp.y, XTemp.z);
	Render_Map.Render_ViewToWorld(VCam_BL, Render_Map.Render_GetWidth(VCam_BL), Render_Map.Render_GetHeight(VCam_BL), &XTemp);
	Box_Lib.Box3d_AddPoint(&ViewBox, XTemp.x, XTemp.y, XTemp.z);
	VectorToSUB(ViewBox.Min, inidx) = -FLT_MAX;
	VectorToSUB(ViewBox.Max, inidx) = FLT_MAX;

	// Prepare brush draw data
	m_brushDrawData_BL.pViewBox = &ViewBox;
	m_brushDrawData_BL.pDC = m_MemoryhDC_BL;
	m_brushDrawData_BL.v = VCam_BL;
	//m_brushDrawData_BL.pDoc = App->CL_Doc;
	m_brushDrawData_BL.GroupId = 0;
	//m_brushDrawData_BL.FlagTest = NULL;

	GetClipBox(RealhDC, &Rect);

	//SetDCBrushColor(m_MemoryhDC_BL, (RGB(Views_Com->Background_Colour.R, Views_Com->Background_Colour.G, Views_Com->Background_Colour.B)));


	HBITMAP OffScreenBitmap = CreateCompatibleBitmap(RealhDC, Rect.right - Rect.left, Rect.bottom - Rect.top);
	SelectObject(m_MemoryhDC_BL, OffScreenBitmap);
	FillRect(m_MemoryhDC_BL, &Rect, (HBRUSH)BackGround_Brush); // BackGround

	bool Do_Grid = true;
	if (Do_Grid == true)
	{
		auto Render_Map = CL64_Render_Map();

		// ---------------------- Draw Grid Fine
		if (VCam_BL->ZoomFactor > 0.1)
		{
			SelectObject(m_MemoryhDC_BL, Pen_Fine_Grid);
			Render_Map.Render_Grid_FromSize(VCam_BL, int(m_GridSnapSize), m_MemoryhDC_BL, Rect);
		}

		// ---------------------- Draw Grid
		if (VCam_BL->ZoomFactor < 0.1)
		{
			VCam_BL->ZoomFactor = (float)0.1;
		}

		SelectObject(m_MemoryhDC_BL, m_Pen_Grid);
		Render_Map.Render_Grid_FromSize(VCam_BL, int(m_GridSize), m_MemoryhDC_BL, Rect);
	}

	bool test = 0;
	if (test == 0)
	{
		
		// ------------------------------------------ Draw Brushes
		SelectObject(m_MemoryhDC_BL, PenBrushes);

		//// Iterate through all brushes
		int BrushCount = App->CL_Brush_Mgr->Get_Brush_Count();;
		int Count = 0;
		Brush* SB = nullptr;

		while (Count < BrushCount)
		{
			SB = App->CL_Brush_Mgr->Get_Brush_ByIndex(Count);

			if (App->CL_Brush_Mgr->Brush_IsMulti(SB))
			{
				App->CL_Brush_Mgr->BrushList_EnumLeafBrushes(SB->BList, &m_brushDrawData_BL, Draw_Brush_BL);
			}
			else
			{
				Draw_Faces_BL(SB);
			}

			Count++;
		}

		//bool Draw_Sel = 0;
		//if (Draw_Sel == 0)
		//{
		//	// Draw selected brushes
		//	SelectObject(m_MemoryhDC_BL, Views_Com->PenSelected);
		//	int NumSelBrushes = App->CL_X_SelBrushList->SelBrushList_GetSize(App->CL_Doc->pSelBrushes);

		//	int i = 0;
		//	for (i = 0; i < NumSelBrushes; i++)
		//	{
		//		Brush* pBrush;

		//		pBrush = App->CL_X_SelBrushList->SelBrushList_GetBrush(App->CL_Doc->pSelBrushes, i);
		//		{
		//			if (App->CL_X_Brush->Brush_IsMulti(pBrush))
		//			{
		//				App->CL_X_Brush->BrushList_EnumLeafBrushes(App->CL_X_Brush->Brush_GetBrushList(pBrush), &m_brushDrawData_BL, Draw_Brush);
		//			}
		//			else
		//			{
		//				Draw_Faces_BL(pBrush);
		//				//Views_Com->Render_RenderBrushFacesOrtho(VCam_BL, App->CL_Doc->CurBrush, m_MemoryhDC_BL);
		//			}
		//		}
		//	}
		//}

		// Draw selected faces
		//BrushList* BList = App->CL_Level->Level_Get_Main_Brushes();
		//SelectObject(m_MemoryhDC_BL, Views_Com->PenSelectedFaces);
		//App->CL_X_Brush->BrushList_EnumLeafBrushes(BList, &m_brushDrawData_BL, BrushDrawSelFacesOrtho);


		//// Draw camera if tracking
		//if (App->CL_Doc->flag_Track_Camera == true)
		//{
		//	SelectObject(m_MemoryhDC_BL, Pen_Camera);
		//	App->CL_Render->Render_Camera(m_MemoryhDC_BL);
		//}

	}

	// BitBlt to the real device context
	BitBlt(RealhDC, Rect.left, Rect.top + 17, Rect.right - Rect.left, Rect.bottom - Rect.top, m_MemoryhDC_BL, 0, 0, SRCCOPY);

	// Clean up
	//SetDCBrushColor(m_MemoryhDC_BL, (RGB(255, 255, 255)));

	DeleteObject(OffScreenBitmap);
	DeleteDC(m_MemoryhDC_BL);
	ReleaseDC(hwnd, RealhDC);

}

// *************************************************************************
// *	  						BrushDraw								   *
// *************************************************************************
signed int CL64_View_Bottom_Left::Draw_Brush_BL(Brush* pBrush, void* lParam)
{
	BrushDrawData_BL* pData = (BrushDrawData_BL*)lParam;


	////if (App->CL_Brush->Brush_GetGroupId(pBrush) == pData->GroupId))
	//{
	//	if ((pData->FlagTest == NULL) || pData->FlagTest(pBrush))
	//	{
	//		if (App->CL_View_Bottom_Left->fdocShowBrush(pBrush, pData->pViewBox))
	//		{
	//			App->CL_View_Bottom_Left->Draw_Faces_BL(pBrush);
	//		}
	//	}
	//}

	return true;
}

// *************************************************************************
// *	  	Draw_Faces_BL:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_View_Bottom_Left::Draw_Faces_BL(Brush* SB)
{
	auto Maths_Lib = CL64_Lib_Maths();

	T_Vec3 ptView;
	int Num_Faces = SB->Faces->NumFaces;

	for (int i = 0; i < Num_Faces; i++)
	{
		Face* f = SB->Faces->Faces[i];
		const T_Vec3* pnts = pnts = f->Points;
		int Num_Points = f->NumPoints;

		// Create a temporary array to hold the transformed points
		std::vector<POINT> transformedPoints(Num_Points);

		for (int j = 0; j < Num_Points; j++)
		{
			// Calculate the view position
			Maths_Lib.Vector3_Subtract(&pnts[j], &VCam_BL->CamPos, &ptView);
			Maths_Lib.Vector3_Scale(&ptView, VCam_BL->ZoomFactor, &ptView);

			// Store the transformed points in the vector
			transformedPoints[j].x = static_cast<int>(VCam_BL->XCenter + ptView.x);
			transformedPoints[j].y = static_cast<int>(VCam_BL->YCenter - ptView.y);
		}

		// Close the polygon by adding the first point at the end
		transformedPoints.push_back(transformedPoints[0]);
		Polyline(m_MemoryhDC_BL, transformedPoints.data(), transformedPoints.size());
	}
}

// *************************************************************************
// *			Set_VCam_BL_Defaults:- Terry and Hazel Flanigan 2026	   *
// *************************************************************************
void CL64_View_Bottom_Left::Set_VCam_BL_Defaults()
{
	auto Maths_Lib = CL64_Lib_Maths();

	strcpy(VCam_BL->Name, "Bottom_Left");
	VCam_BL->ViewType = BOTTOM_LEFT_VIEW;
	VCam_BL->ZoomFactor = 0.5;

	VCam_BL->XCenter = 310;
	VCam_BL->YCenter = 174;

	VCam_BL->XScreenScale = 0;
	VCam_BL->YScreenScale = 0;

	VCam_BL->Width = 310;
	VCam_BL->Height = 174;

	Maths_Lib.Vector3_Set(&VCam_BL->CamPos, 0, 0, 0);

	VCam_BL->MaxScreenScaleInv = 100;
}

// *************************************************************************
// *	  	Zoom_To_Model:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_View_Bottom_Left::Zoom_To_Model()
{
	if (App->CL_Model->flag_Model_Loaded == true)
	{
		RECT		Rect;

		float Sc_Size = VCam_BL->Height - 80;
		float zoomValue = Sc_Size / App->CL_Model->BBox_Size.z;

		VCam_BL->ZoomFactor = zoomValue;

		GetClientRect(VCam_BL->hDlg, &Rect);

		VCam_BL->XCenter = static_cast<float>(Rect.right) / 2;
		VCam_BL->YCenter = static_cast<float>(Rect.bottom) / 2;

		VCam_BL->CamPos.x = App->CL_Model->BBox_Centre.x;
		VCam_BL->CamPos.y = App->CL_Model->BBox_Centre.y;
		VCam_BL->CamPos.z = App->CL_Model->BBox_Centre.z;

		//Redraw_Window_BL();
	}
}

// *************************************************************************
// *			Redraw_Window_BL:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_View_Bottom_Left::Redraw_Window_BL()
{
	RedrawWindow(Bottom_Left_Window_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
}

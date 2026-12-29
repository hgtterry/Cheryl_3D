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
#include "CL64_Views_Com.h"

#define WIDTH_ADJUST			2
#define BOTTOM_POS_BOTLEFT		5
#define	TOP_POS					2
#define	SPLITTER_BAR_WIDTH		5

#define IDM_GRID_SNAP 1
#define IDM_3D_OPTIONS 2

CL64_Views_Com::CL64_Views_Com()
{
	Main_View_Dlg_Hwnd = nullptr;

	LEFT_WINDOW_WIDTH = 500;
	nleftWnd_width = 500;

	LEFT_WINDOW_DEPTH = 215;
	nleftWnd_Depth = 215;

	TOP_POS_BOTLEFT = 215;

	RIGHT_MINIMUM_SPACE = 1000;
	LEFT_MINIMUM_SPACE = 15;

	flag_Do_Width = false;
	flag_Do_Depth = false;
	flag_Do_All = false;

	mStartPoint = { 0,0 };

	hMenu = 0;

	hcSizeEW = LoadCursor(NULL, IDC_SIZEWE);
	hcSizeNS = LoadCursor(NULL, IDC_SIZENS);
	hcBoth = LoadCursor(NULL, IDC_SIZEALL);

	Selected_Window = Enums::Selected_Map_View_None;

	Current_View = { 0 };

	flag_Left_Button_Down = false;
	flag_Right_Button_Down = false;
}

CL64_Views_Com::~CL64_Views_Com()
{
}

// *************************************************************************
// *			Show_Main_Dialog:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Views_Com::Show_Main_Dialog(bool Show)
{
	ShowWindow(Main_View_Dlg_Hwnd, Show);
}

// *************************************************************************
// *			Init_Map_Views:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Views_Com::Init_Map_Views()
{
	Main_View_Dlg_Hwnd = CreateDialog(App->hInst, (LPCTSTR)IDD_MAPEDITOR, App->MainHwnd,(DLGPROC)Proc_Main_Dlg);

	Create_Views();

	App->CL_Interface->Show_Grid_Windows(false);

	RECT rcl;
	GetClientRect(App->MainHwnd, &rcl);
	MoveWindow(Main_View_Dlg_Hwnd, 0, 75, rcl.right, rcl.bottom - 75, TRUE);

	Init_Views(Enums::Selected_Map_View_None);
	RedrawWindow(Main_View_Dlg_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);

}

// *************************************************************************
// *			Proc_Main_Dlg:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
LRESULT CALLBACK CL64_Views_Com::Proc_Main_Dlg(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	static  bool        xSizing;
	static  bool        ySizing;

	static UINT			nwnd_resizing = 0;

	RECT rect;

	switch (message)
	{

	case WM_INITDIALOG:
	{
		App->CL_Views_Com->Main_View_Dlg_Hwnd = hDlg;

		return TRUE;
	}

	/*case WM_CTLCOLORDLG:
	{
		return (LRESULT)App->Brush_Green;
	}*/

	case WM_CTLCOLORSTATIC:
	{
		return FALSE;
	}

	case WM_ERASEBKGND:
	{
		return (LRESULT)1;
	}

	//case WM_PAINT:
	//{
	//	PAINTSTRUCT ps;
	//	HDC hdcScreen = BeginPaint(hDlg, &ps);

	//	// 1. Get the dimensions of the client area
	//	RECT rc;
	//	GetClientRect(hDlg, &rc);
	//	int width = rc.right - rc.left;
	//	int height = rc.bottom - rc.top;

	//	if (width > 0 && height > 0)
	//	{
	//		// 2. Create an off-screen DC and a compatible bitmap
	//		HDC hdcMem = CreateCompatibleDC(hdcScreen);
	//		HBITMAP hbmMem = CreateCompatibleBitmap(hdcScreen, width, height);
	//		HBITMAP hbmOld = (HBITMAP)SelectObject(hdcMem, hbmMem);

	//		// 3. Draw everything to the off-screen buffer (hdcMem)
	//		// Fill the background manually
	//		HBRUSH hbrBg = CreateSolidBrush(RGB(30, 30, 30));
	//		FillRect(hdcMem, &rc, hbrBg);
	//		DeleteObject(hbrBg);

	//		// Example custom drawing (a red ellipse)
	//		HBRUSH hbrShape = CreateSolidBrush(RGB(220, 50, 50));
	//		HBRUSH hbrOld = (HBRUSH)SelectObject(hdcMem, hbrShape);
	//		Ellipse(hdcMem, 50, 50, width - 50, height - 50);
	//		SelectObject(hdcMem, hbrOld);
	//		DeleteObject(hbrShape);

	//		// 4. Copy the finished image to the screen in a single operation
	//		BitBlt(hdcScreen, 0, 0, width, height, hdcMem, 0, 0, SRCCOPY);

	//		// 5. Clean up GDI objects in reverse order
	//		SelectObject(hdcMem, hbmOld);
	//		DeleteObject(hbmMem);
	//		DeleteDC(hdcMem);
	//	}

	//	EndPaint(hDlg, &ps);
	//	return 0;
	//}

	case WM_PAINT:
	{
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hDlg, &ps);

		if (App->flag_3D_Started == true)
		{
			App->CL_Views_Com->Show_Main_Dialog(false);

			FillRect(hdc, &ps.rcPaint, (HBRUSH)App->AppBackground);
		}
		else
		{
			FillRect(hdc, &ps.rcPaint, (HBRUSH)App->BlackBrush);
		}

		App->CL_Views_Com->Show_Main_Dialog(false);

		EndPaint(hDlg, &ps);

		App->CL_Views_Com->Show_Main_Dialog(true);
		//Sleep(500);
		return 0;
	}

	case WM_SIZE:
	{
		App->CL_Views_Com->Init_Views(Enums::Selected_Map_View_None);
		App->CL_Views_Com->Resize_Windows(hDlg, App->CL_Views_Com->nleftWnd_width, App->CL_Views_Com->nleftWnd_Depth);
		return 0;
	}

	case WM_MOUSEWHEEL:
	{
		//if (App->CL_Ogre->Listener_3D->flag_LeftMouseDown == 0)
		//{
		//	int zDelta = (short)HIWORD(wParam);    // wheel rotation

		//	if (zDelta > 0)
		//	{
		//		App->CL_Ogre->Listener_3D->Wheel = -1;
		//	}
		//	else if (zDelta < 0)
		//	{
		//		App->CL_Ogre->Listener_3D->Wheel = 1;
		//	}

		//	return 1;
		//}

		return 1;
	}

	case WM_LBUTTONDOWN:
	{
		auto& Views_Com = App->CL_Views_Com;

		int                 xPos;
		int                 yPos;

		// Varible used to get the mouse cursor x and y co-ordinates
		xPos = (int)LOWORD(lParam);
		yPos = (int)HIWORD(lParam);

		// Checks whether the mouse is over the splitter window
		xSizing = (xPos > Views_Com->nleftWnd_width - SPLITTER_BAR_WIDTH && xPos < Views_Com->nleftWnd_width + SPLITTER_BAR_WIDTH);
		ySizing = (yPos > Views_Com->nleftWnd_Depth - SPLITTER_BAR_WIDTH && yPos < Views_Com->nleftWnd_Depth + SPLITTER_BAR_WIDTH);

		if (xSizing && ySizing == false)
		{
			SetCapture(hDlg);
			if (xSizing)
			{
				SetCursor(Views_Com->hcSizeEW);
			}

		}

		if (ySizing && xSizing == false)
		{
			SetCapture(hDlg);
			if (ySizing)
			{
				SetCursor(Views_Com->hcSizeNS);
			}

		}

		if (xSizing && ySizing)
		{
			SetCapture(hDlg);
			if (ySizing)
			{
				SetCursor(Views_Com->hcBoth);
			}
		}

		return 1;
	}

	case WM_LBUTTONUP:
	{
		auto& Views_Com = App->CL_Views_Com;

		// Release mouse capture
		ReleaseCapture();

		// Get device context and client rectangle
		HDC hdc = GetDC(hDlg);
		RECT rect;
		GetClientRect(hDlg, &rect);

		// Handle horizontal resizing
		if (xSizing)
		{
			RECT focusrect;
			SetRect(&focusrect,
				Views_Com->nleftWnd_width - (WIDTH_ADJUST * 2),
				rect.top + TOP_POS,
				Views_Com->nleftWnd_width + WIDTH_ADJUST,
				rect.bottom - 80);

			DrawFocusRect(hdc, &focusrect);
			xSizing = false; // Reset sizing flag
		}

		// Handle vertical resizing
		if (ySizing)
		{
			ySizing = false; // Reset sizing flag
		}

		// Resize windows after adjustments
		Views_Com->Resize_Windows(hDlg, Views_Com->nleftWnd_width, Views_Com->nleftWnd_Depth);

		// Release device context
		ReleaseDC(hDlg, hdc);

		return 1;
	}

	case WM_MOUSEMOVE:
	{
		auto& Views_Com = App->CL_Views_Com;
		//if (App->CL_Editor_Map->flag_Right_Button_Down == 0)
		{
			int   xPos;
			int   yPos;

			// Get the x and y co-ordinates of the mouse
			xPos = (int)LOWORD(lParam);
			yPos = (int)HIWORD(lParam);

			if (xPos < Views_Com->LEFT_MINIMUM_SPACE || xPos > Views_Com->RIGHT_MINIMUM_SPACE)
			{
				return 0;
			}

			// Checks if the left button is pressed during dragging the splitter
			if (wParam == MK_LBUTTON)
			{
				if (xSizing && Views_Com->flag_Do_Width == true)
				{
					RECT    focusrect;
					HDC     hdc;

					hdc = GetDC(hDlg);
					GetClientRect(hDlg, &rect);

					if (xSizing && Views_Com->flag_Do_Width == true)
					{
						SetRect(&focusrect, Views_Com->nleftWnd_width - (WIDTH_ADJUST * 2), rect.top + TOP_POS,
							Views_Com->nleftWnd_width + WIDTH_ADJUST,
							rect.bottom - 6);

						DrawFocusRect(hdc, &focusrect);

						Views_Com->nleftWnd_width = xPos;

						SetRect(&focusrect, Views_Com->nleftWnd_width - (WIDTH_ADJUST * 2), rect.top + TOP_POS,
							Views_Com->nleftWnd_width + WIDTH_ADJUST,
							rect.bottom - 6);

						DrawFocusRect(hdc, &focusrect);
					}

					ReleaseDC(hDlg, hdc);
				}

				if (ySizing && Views_Com->flag_Do_Depth == true)
				{
					RECT    focusrect;
					HDC     hdc;

					hdc = GetDC(hDlg);
					GetClientRect(hDlg, &rect);

					if (ySizing && Views_Com->flag_Do_Depth == true)
					{
						SetRect(&focusrect, 0, Views_Com->nleftWnd_Depth, rect.right, Views_Com->nleftWnd_Depth + (WIDTH_ADJUST * 2));

						DrawFocusRect(hdc, &focusrect);

						Views_Com->nleftWnd_Depth = yPos;

						SetRect(&focusrect, 0, Views_Com->nleftWnd_Depth, rect.right, Views_Com->nleftWnd_Depth + (WIDTH_ADJUST * 2));

						DrawFocusRect(hdc, &focusrect);
					}

					ReleaseDC(hDlg, hdc);
				}
			}

			if ((xPos > Views_Com->nleftWnd_width - SPLITTER_BAR_WIDTH && xPos < Views_Com->nleftWnd_width + SPLITTER_BAR_WIDTH))
			{
				if (Views_Com->flag_Do_All == false)
				{
					SetCursor(Views_Com->hcSizeEW);
				}

				Views_Com->flag_Do_Width = true;
			}
			else
			{
				Views_Com->flag_Do_Width = false;
			}

			if ((yPos > Views_Com->nleftWnd_Depth - SPLITTER_BAR_WIDTH && yPos < Views_Com->nleftWnd_Depth + SPLITTER_BAR_WIDTH))
			{
				if (Views_Com->flag_Do_All == false)
				{
					SetCursor(Views_Com->hcSizeNS);
				}

				Views_Com->flag_Do_Depth = true;
			}
			else
			{
				Views_Com->flag_Do_Depth = false;
			}

			if (Views_Com->flag_Do_Width == true && Views_Com->flag_Do_Depth == true)
			{
				SetCursor(Views_Com->hcBoth);
				Views_Com->flag_Do_All = true;
			}
			else
			{
				Views_Com->flag_Do_All = false;
			}
		}

		return 1;
	}

	break;

	}
	return FALSE;
}

// *************************************************************************
// *	  			On_Mouse_Move:- Terry Mo and Hazel 2025				   *
// *************************************************************************
void CL64_Views_Com::On_Mouse_Move(POINT CursorPosition, HWND hDlg)
{
	auto Render_Map = CL64_Render_Map();

	// Pan
	if (flag_Right_Button_Down == true)
	{
		Render_Map.Pan_View(Current_View, mStartPoint.x, mStartPoint.y);
		return;
	}

	// Zoom
	if (flag_Right_Button_Down == true && GetAsyncKeyState(VK_CONTROL) < 0)
	{
		//App->CL_Render->Zoom_View(Current_View, mStartPoint.y, mStartPoint.x, CursorPosition.y);
		return;
	}

	//if (KEYDOWN(VK_CONTROL) == true)
	//{
	//	return;
	//}

	//int	dx, dy;
	//T_Vec3 sp, wp, dv;

	//dx = (CursorPosition.x - mStartPoint.x);
	//dy = (CursorPosition.y - mStartPoint.y);

	//if ((dx == 0) && (dy == 0))	// don't do anything if no delta
	//{
	//	return;
	//}

	//if (flag_Left_Button_Down == true && KEYDOWN(VK_CONTROL) == false)
	//{
	//	App->CL_Render->Render_ViewToWorld(Current_View, mStartPoint.x, mStartPoint.y, &sp);
	//	App->CL_Render->Render_ViewToWorld(Current_View, CursorPosition.x, CursorPosition.y, &wp);
	//	App->CL_X_Maths->Vector3_Subtract(&wp, &sp, &dv);

	//	if (App->CL_Doc->mModeTool == ID_TOOLS_BRUSH_MOVEROTATEBRUSH)
	//	{
	//		if (App->CL_Faces_Control->flag_Brush_Move == 1)
	//		{
	//			App->CL_Doc->LockAxis(&dv);
	//			App->CL_Doc->MoveSelectedBrushes(&dv);

	//			Draw_Selected_Screen();
	//		}

	//		if (App->CL_Faces_Control->flag_Brush_Rotate == 1)
	//		{
	//			App->CL_Doc->LockAxis(&dv);
	//			App->CL_Render->Render_ViewDeltaToRotation(Current_View, (float)dx, &dv);

	//			App->CL_Doc->RotateSelectedBrushes(Current_View, &dv);

	//			Draw_Selected_Screen();
	//		}
	//	}

	//	if (App->CL_Doc->mModeTool == ID_TOOLS_BRUSH_SCALEBRUSH)
	//	{
	//		//LockAxisView (&dx, &dy);
	//		App->CL_Doc->ScaleSelected(dx, dy);

	//		Draw_Selected_Screen();
	//	}

	//	if (KEYDOWN(VK_CONTROL) == false)
	//	{
	//		POINT pt = mStartPoint;	// The position works on the delta mStartPoint...
	//		ClientToScreen(hDlg, &pt);
	//		SetCursorPos(pt.x, pt.y);
	//	}
	//}
	//else
	//{

	//	if (App->CL_Doc->mModeTool == ID_TOOLS_BRUSH_SCALEBRUSH) //|| (Tool == ID_TOOLS_BRUSH_MOVESELECTEDBRUSHES))
	//	{
	//		SetEditCursor(ID_TOOLS_BRUSH_SCALEBRUSH, &CursorPosition);
	//	}
	//}
}

// *************************************************************************
// *			Create_Views:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Views_Com::Create_Views()
{
	// Create the top left view window
	App->CL_View_Top_Left->Create_Top_Left_Window();
	
	// Create the top right view window
	App->CL_View_Top_Right->Create_Top_Right_Window();
	
	// Create the bottom left view window
	App->CL_View_Bottom_Left->Create_Bottom_Left_Window();
	
	// Create the 3D view window
	App->CL_View_3D->Create_3D_Bottom_Right();
}

// *************************************************************************
// *	  		Init_Views:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_Views_Com::Init_Views(int View)
{
	RECT rect;
	GetClientRect(Main_View_Dlg_Hwnd, &rect);

	// Initialize default values
	LEFT_WINDOW_WIDTH = 0;
	nleftWnd_width = 0;
	LEFT_WINDOW_DEPTH = 0;
	TOP_POS_BOTLEFT = 0;

	switch (View)
	{
	case Enums::Selected_Map_View_None:
		LEFT_WINDOW_WIDTH = rect.right / 2;
		nleftWnd_width = rect.right / 2;
		LEFT_WINDOW_DEPTH = rect.bottom / 2;
		TOP_POS_BOTLEFT = rect.bottom / 2;
		break;

	case Enums::Selected_Map_View_3D:
		break;

	case Enums::Selected_Map_View_TL:
		LEFT_WINDOW_WIDTH = rect.right;
		nleftWnd_width = rect.right;
		LEFT_WINDOW_DEPTH = rect.bottom;
		TOP_POS_BOTLEFT = rect.bottom;
		break;

	case Enums::Selected_Map_View_TR:
		LEFT_WINDOW_DEPTH = rect.bottom;
		TOP_POS_BOTLEFT = rect.bottom;
		break;

	case Enums::Selected_Map_View_BL:
		LEFT_WINDOW_WIDTH = rect.right;
		nleftWnd_width = rect.right;
		break;

	default:
		// Handle unexpected view types if necessary
		break;
	}

	nleftWnd_Depth = LEFT_WINDOW_DEPTH;

	RIGHT_MINIMUM_SPACE = rect.right - 15;
	LEFT_MINIMUM_SPACE = rect.left + 15;
}

// *************************************************************************
// *	  		Reset_Views_All:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Views_Com::Reset_Views_All(float Default_Zoom)
{
	Init_Views(Enums::Selected_Map_View_None);
	Resize_Windows(Main_View_Dlg_Hwnd, nleftWnd_width, nleftWnd_Depth);

	//Save_Splitter_Width_Depth();

	//------------------------ Top Left
	auto& Cam_TL = App->CL_View_Top_Left->VCam_TL;

	RECT		Rect;
	GetClientRect(Cam_TL->hDlg, &Rect);

	Cam_TL->XCenter = (float)Rect.right / 2;
	Cam_TL->YCenter = (float)Rect.bottom / 2;

	Cam_TL->CamPos.x = 0;
	Cam_TL->CamPos.y = 0;
	Cam_TL->CamPos.z = 0;

	Cam_TL->ZoomFactor = Default_Zoom;

	//------------------------ Top Right
	auto& Cam_TR = App->CL_View_Top_Right->VCam_TR;

	GetClientRect(Cam_TR->hDlg, &Rect);

	Cam_TR->XCenter = (float)Rect.right / 2;
	Cam_TR->YCenter = (float)Rect.bottom / 2;

	Cam_TR->CamPos.x = 0;
	Cam_TR->CamPos.y = 0;
	Cam_TR->CamPos.z = 0;

	Cam_TR->ZoomFactor = Default_Zoom;;

	//------------------------ Bottom Left
	auto& Cam_BL = App->CL_View_Bottom_Left->VCam_BL;

	GetClientRect(Cam_BL->hDlg, &Rect);

	Cam_BL->XCenter = (float)Rect.right / 2;
	Cam_BL->YCenter = (float)Rect.bottom / 2;

	Cam_BL->CamPos.x = 0;
	Cam_BL->CamPos.y = 0;
	Cam_BL->CamPos.z = 0;

	Cam_BL->ZoomFactor = Default_Zoom;

	if (App->CL_Model->flag_Model_Loaded == true)
	{
		App->CL_View_Top_Left->Zoom_To_Model();
		App->CL_View_Top_Right->Zoom_To_Model();
		App->CL_View_Bottom_Left->Zoom_To_Model();
	}

	App->CL_Brush_Mgr->UpdateAllViews(Enums::UpdateViews_Grids);

}

// *************************************************************************
// *			Resize_Windows:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Views_Com::Resize_Windows(HWND hDlg, int newWidth, int newDepth)
{
	RECT clientRect;
	GetClientRect(hDlg, &clientRect);

	const int adjustedDepth = newDepth - 3;
	const int bannerHeight = 17;

	//                                                       Resize Ogre Window
	MoveWindow(App->CL_View_3D->Bottom_Right_Window_Hwnd,
		newWidth + WIDTH_ADJUST,
		newDepth,
		clientRect.right - (newWidth + WIDTH_ADJUST),
		clientRect.bottom - (newDepth + BOTTOM_POS_BOTLEFT), FALSE);
	MoveWindow(App->CL_View_3D->Bottom_3D_Banner, 0, 0, clientRect.right - newWidth - WIDTH_ADJUST, bannerHeight, FALSE);


	ResizeOgreWindow();
	//Sleep(500);
	//                                                     Resize Top Left Window
	MoveWindow(App->CL_View_Top_Left->Top_Left_Window_Hwnd,
		0,
		0,
		clientRect.left + (newWidth - WIDTH_ADJUST),
		adjustedDepth,FALSE);
	MoveWindow(App->CL_View_Top_Left->Top_Left_Banner_Hwnd, 0, 0, newWidth - WIDTH_ADJUST, bannerHeight, FALSE);


	//                                                     Resize Top Right Window
	MoveWindow(App->CL_View_Top_Right->Top_Right_Window_Hwnd,
		newWidth + WIDTH_ADJUST,
		0,
		clientRect.right - (newWidth + WIDTH_ADJUST),
		adjustedDepth,FALSE);
	MoveWindow(App->CL_View_Top_Right->Top_Right_Banner_Hwnd, 0, 0, clientRect.right - newWidth - WIDTH_ADJUST, bannerHeight, FALSE);

	//                                                      Resize Bottom Left Window
	MoveWindow(App->CL_View_Bottom_Left->Bottom_Left_Window_Hwnd,
		0,
		newDepth,
		newWidth - WIDTH_ADJUST,
		clientRect.bottom - (newDepth + BOTTOM_POS_BOTLEFT),FALSE);
	MoveWindow(App->CL_View_Bottom_Left->Bottom_Left_Banner_Hwnd, 0, 0, newWidth - WIDTH_ADJUST, bannerHeight, FALSE);

	/*RedrawWindow(App->CL_View_3D->Bottom_Right_Window_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	RedrawWindow(App->CL_View_Top_Left->Top_Left_Window_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	RedrawWindow(App->CL_View_Top_Right->Top_Right_Window_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	RedrawWindow(App->CL_View_Bottom_Left->Bottom_Left_Window_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);*/

	RedrawWindow(Main_View_Dlg_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
}

// ************************************************************************
// *			Resize_OgreWin:- Terry Mo and Hazel 2025				  *
// ************************************************************************
void CL64_Views_Com::ResizeOgreWindow()
{
	RECT clientRect;
	GetClientRect(App->CL_View_3D->Bottom_Right_Window_Hwnd, &clientRect);

	// Set the position and size of the window
	SetWindowPos(App->CL_View_3D->RenderWin3D_hWnd, NULL, 0, 17, clientRect.right, clientRect.bottom - 17, SWP_NOZORDER);

	// Check if the 3D engine has started
	if (App->flag_3D_Started == true)
	{
		// Get the updated client rectangle
		RECT updatedRect;
		GetClientRect(App->CL_View_3D->Bottom_Right_Window_Hwnd, &updatedRect);

		// Ensure the height is valid and the camera is initialized
		if ((updatedRect.bottom - updatedRect.top) != 0 && App->CL_Ogre->mCamera != nullptr)
		{
			App->CL_Ogre->mWindow->windowMovedOrResized();
			App->CL_Ogre->mCamera->setAspectRatio(static_cast<Ogre::Real>(App->CL_Ogre->mWindow->getWidth()) /
				static_cast<Ogre::Real>(App->CL_Ogre->mWindow->getHeight()));

			App->CL_Ogre->Main_Camera_Node->yaw(Radian(0));
		}
	}
}

// *************************************************************************
// *	  		Update_Banners:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Views_Com::Update_Banners()
{
	RedrawWindow(App->CL_View_Top_Left->Top_Left_Banner_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	RedrawWindow(App->CL_View_Top_Right->Top_Right_Banner_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	RedrawWindow(App->CL_View_Bottom_Left->Bottom_Left_Banner_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	RedrawWindow(App->CL_View_3D->Bottom_3D_Banner, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
}

// *************************************************************************
// *		Context_Grids_Command:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
bool CL64_Views_Com::Context_Grids_Command(WPARAM wParam)
{
	switch (LOWORD(wParam))
	{
	case IDM_GRID_SNAP:
	{
		if (App->CL_ImGui_System_Data->flag_System_Viewer_Active == false)
		{
			App->CL_ImGui_System_Data->Selected_System_Page = 3;
			App->CL_ImGui_System_Data->Start_Ogre_Window();
		}
		else
		{

		}
		return TRUE;
	}

	return TRUE;
	}

	return true;
}

// *************************************************************************
// *		Context_Grids_Menu:- Terry and Hazel Flanigan 2026		 	   *
// *************************************************************************
void CL64_Views_Com::Context_Grids_Menu(HWND hDlg)
{
	RECT rcTree;
	TVHITTESTINFO htInfo = { 0 };
	POINT pt;
	GetCursorPos(&pt);

	long xPos = pt.x;   // x position from message, in screen coordinates
	long yPos = pt.y;   // y position from message, in screen coordinates 

	GetWindowRect(hDlg, &rcTree);        // get its window coordinates
	htInfo.pt.x = xPos - rcTree.left;    // convert to client coordinates
	htInfo.pt.y = yPos - rcTree.top;

	hMenu = CreatePopupMenu();

	AppendMenuW(hMenu, MF_STRING, IDM_GRID_SNAP, L"&Grid Optioins");

	TrackPopupMenu(hMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hDlg, NULL);
	
	DestroyMenu(hMenu);
}

// *************************************************************************
// *			Context_3D_Menu:- Terry and Hazel Flanigan 2026		 	   *
// *************************************************************************
void CL64_Views_Com::Context_3D_Menu(HWND hDlg)
{
	RECT rcTree;
	POINT pt;
	GetCursorPos(&pt);

	GetWindowRect(hDlg, &rcTree);
	long xPos = pt.x - rcTree.left; // Convert to client coordinates
	long yPos = pt.y - rcTree.top;

	HMENU hMenu = CreatePopupMenu();

	AppendMenuW(hMenu, MF_STRING, IDM_3D_OPTIONS, L"&Reset View");
	TrackPopupMenu(hMenu, TPM_RIGHTBUTTON, pt.x, pt.y, 0, hDlg, NULL);

	DestroyMenu(hMenu);
}

// *************************************************************************
// *			Context_3D_Command:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
bool CL64_Views_Com::Context_3D_Command(WPARAM wParam)
{
	switch (LOWORD(wParam))
	{
	case IDM_3D_OPTIONS:
	{
		App->Say_Win("here");
		return TRUE;
	}

	default:
		return FALSE;
	}
}

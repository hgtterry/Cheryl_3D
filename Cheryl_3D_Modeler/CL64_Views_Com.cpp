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

CL64_Views_Com::CL64_Views_Com()
{
	Main_View_Dlg_Hwnd = nullptr;
}

CL64_Views_Com::~CL64_Views_Com()
{
}

// *************************************************************************
// *			Init_Map_Views:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Views_Com::Init_Map_Views()
{
	Main_View_Dlg_Hwnd = CreateDialog(App->hInst, (LPCTSTR)IDD_MAPEDITOR, App->MainHwnd,(DLGPROC)Proc_Main_Dlg);

	Create_Views();

	/*App->CL_Interface->Show_Grid_Windows(false);

	RECT rcl;
	GetClientRect(App->MainHwnd, &rcl);
	MoveWindow(Main_View_Dlg_Hwnd, 0, 75, rcl.right, rcl.bottom - 75, TRUE);

	Init_Views(Enums::Selected_Map_View_None);
	RedrawWindow(Main_View_Dlg_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);*/

}

// *************************************************************************
// *			Proc_Main_Dlg:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
LRESULT CALLBACK CL64_Views_Com::Proc_Main_Dlg(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	static  BOOL        xSizing;
	static  BOOL        ySizing;

	static UINT			nwnd_resizing = 0;

	RECT rect;

	switch (message)
	{

	case WM_INITDIALOG:
	{
		App->CL_Views_Com->Main_View_Dlg_Hwnd = hDlg;

		return TRUE;
	}

	case WM_CTLCOLORSTATIC:
	{
		return FALSE;
	}

	case WM_ERASEBKGND:
	{
		return (LRESULT)1;
	}

	case WM_PAINT:
	{
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hDlg, &ps);

		/*if (App->flag_3D_Started == true)
		{
			FillRect(hdc, &ps.rcPaint, (HBRUSH)App->AppBackground);
		}
		else
		{
			FillRect(hdc, &ps.rcPaint, (HBRUSH)App->BlackBrush);
		}*/

		EndPaint(hDlg, &ps);
		return 0;
	}

	case WM_SIZE:
	{
		/*App->CL_Views_Com->Init_Views(Enums::Selected_Map_View_None);
		App->CL_Views_Com->Resize_Windows(hDlg, App->CL_Views_Com->nleftWnd_width, App->CL_Views_Com->nleftWnd_Depth);*/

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
		//if (App->CL_MapEditor->flag_Right_Button_Down == 0)
		{
			int                 xPos;
			int                 yPos;

			// Varible used to get the mouse cursor x and y co-ordinates
			xPos = (int)LOWORD(lParam);
			yPos = (int)HIWORD(lParam);

			// Checks whether the mouse is over the splitter window
			//xSizing = (xPos > Views_Com->nleftWnd_width - SPLITTER_BAR_WIDTH && xPos < Views_Com->nleftWnd_width + SPLITTER_BAR_WIDTH);
			//ySizing = (yPos > Views_Com->nleftWnd_Depth - SPLITTER_BAR_WIDTH && yPos < Views_Com->nleftWnd_Depth + SPLITTER_BAR_WIDTH);

			/*if (xSizing && ySizing == 0)
			{
				SetCapture(hDlg);
				if (xSizing)
				{
					SetCursor(Views_Com->hcSizeEW);
				}

			}

			if (ySizing && xSizing == 0)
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
			}*/
		}

		return 1;
	}

	case WM_LBUTTONUP:
	{
		auto& Views_Com = App->CL_Views_Com;
		//if (App->CL_Editor_Map->flag_Right_Button_Down == 0)
		{
			if (xSizing)
			{
				RECT    focusrect;
				HDC     hdc;

				ReleaseCapture();

				hdc = GetDC(hDlg);
				GetClientRect(hDlg, &rect);

				if (xSizing)
				{
					/*SetRect(&focusrect, Views_Com->nleftWnd_width - (WIDTH_ADJUST * 2), rect.top + TOP_POS,
						Views_Com->nleftWnd_width + WIDTH_ADJUST,
						rect.bottom - 80);

					DrawFocusRect(hdc, &focusrect);*/

					xSizing = FALSE;
				}

				ReleaseDC(hDlg, hdc);
			}

			if (ySizing)
			{
				HDC     hdc;

				ReleaseCapture();

				hdc = GetDC(hDlg);
				GetClientRect(hDlg, &rect);

				if (ySizing)
				{
					ySizing = FALSE;
				}

				ReleaseDC(hDlg, hdc);
			}

			//Views_Com->Resize_Windows(hDlg, Views_Com->nleftWnd_width, Views_Com->nleftWnd_Depth);
			//Views_Com->Save_Splitter_Width_Depth();

		}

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

			//if (xPos < Views_Com->LEFT_MINIMUM_SPACE || xPos > Views_Com->RIGHT_MINIMUM_SPACE)
			{
				//return 0;
			}

			// Checks if the left button is pressed during dragging the splitter
			if (wParam == MK_LBUTTON)
			{
				/*if (xSizing && Views_Com->Do_Width == 1)
				{
					RECT    focusrect;
					HDC     hdc;

					hdc = GetDC(hDlg);
					GetClientRect(hDlg, &rect);

					if (xSizing && Views_Com->Do_Width == 1)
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
				}*/

				/*if (ySizing && Views_Com->Do_Depth == 1)
				{
					RECT    focusrect;
					HDC     hdc;

					hdc = GetDC(hDlg);
					GetClientRect(hDlg, &rect);

					if (ySizing && Views_Com->Do_Depth == 1)
					{
						SetRect(&focusrect, 0, Views_Com->nleftWnd_Depth, rect.right, Views_Com->nleftWnd_Depth + (WIDTH_ADJUST * 2));

						DrawFocusRect(hdc, &focusrect);

						Views_Com->nleftWnd_Depth = yPos;

						SetRect(&focusrect, 0, Views_Com->nleftWnd_Depth, rect.right, Views_Com->nleftWnd_Depth + (WIDTH_ADJUST * 2));

						DrawFocusRect(hdc, &focusrect);
					}

					ReleaseDC(hDlg, hdc);
				}*/
			}

			/*if ((xPos > Views_Com->nleftWnd_width - SPLITTER_BAR_WIDTH && xPos < Views_Com->nleftWnd_width + SPLITTER_BAR_WIDTH))
			{
				if (Views_Com->Do_All == 0)
				{
					SetCursor(Views_Com->hcSizeEW);
				}

				Views_Com->Do_Width = 1;
			}
			else
			{
				Views_Com->Do_Width = 0;
			}*/

			/*if ((yPos > Views_Com->nleftWnd_Depth - SPLITTER_BAR_WIDTH && yPos < Views_Com->nleftWnd_Depth + SPLITTER_BAR_WIDTH))
			{
				if (Views_Com->Do_All == 0)
				{
					SetCursor(Views_Com->hcSizeNS);
				}

				Views_Com->Do_Depth = 1;
			}
			else
			{
				Views_Com->Do_Depth = 0;
			}*/

			/*if (Views_Com->Do_Width == 1 && Views_Com->Do_Depth == 1)
			{
				SetCursor(Views_Com->hcBoth);
				Views_Com->Do_All = 1;
			}
			else
			{
				Views_Com->Do_All = 0;
			}*/
		}

		return 1;
	}

	break;

	}
	return FALSE;
}

// *************************************************************************
// *				Create_Views:- Terry Mo and Hazel 2026				   *
// *************************************************************************
void CL64_Views_Com::Create_Views()
{
	// Create the top left view window
	App->CL_View_Top_Left->Create_Top_Left_Window();

	// Create the top right view window
	//App->CL_View_Top_Right->Create_Top_Right_Window();

	// Create the bottom left view window
	//App->CL_View_Bottom_Left->Create_Bottom_Left_Window();

	// Create the 3D view window
	//App->CL_View_3D->Create_Ogre_Bottom_Right();
}

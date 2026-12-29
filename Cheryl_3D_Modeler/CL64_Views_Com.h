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


#pragma once

#include "CL64_Render_Map.h"

class CL64_Views_Com
{
public:
	CL64_Views_Com();
	~CL64_Views_Com();

	void Show_Main_Dialog(bool Show);
	void Init_Map_Views();
	void Create_Views();
	void Init_Views(int View);
	void Reset_Views_All(float Default_Zoom);
	void Resize_Windows(HWND hDlg, int newWidth, int newDepth);
	void ResizeOgreWindow();
	void Update_Banners();

	void On_Mouse_Move(POINT CursorPosition, HWND hDlg);

	bool Context_Grids_Command(WPARAM wParam);
	void Context_Grids_Menu(HWND hDlg);

	void Context_3D_Menu(HWND hDlg);
	bool Context_3D_Command(WPARAM wParam);

	HMENU hMenu;

	HWND Grids_View_BG_Dlg_Hwnd; // Background of MDI

	HCURSOR	hcSizeEW;
	HCURSOR	hcSizeNS;
	HCURSOR	hcBoth;

	ViewVars* Current_View;

	POINT mStartPoint;

	int Selected_Window;

	bool flag_Left_Button_Down;
	bool flag_Right_Button_Down;

private:
	static LRESULT CALLBACK Proc_Main_Dlg(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

	int LEFT_WINDOW_WIDTH;

	int LEFT_WINDOW_DEPTH;
	int TOP_POS_BOTLEFT;

	int RIGHT_MINIMUM_SPACE;
	int LEFT_MINIMUM_SPACE;

	int nleftWnd_width;
	int nleftWnd_Depth;

	bool flag_Do_Width;
	bool flag_Do_Depth;
	bool flag_Do_All;
};


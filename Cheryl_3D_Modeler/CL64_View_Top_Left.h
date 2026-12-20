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

class CL64_View_Top_Left
{
public:
	CL64_View_Top_Left();
	~CL64_View_Top_Left();

	void Create_Top_Left_Window();
	void Set_VCam_TL_Defaults();
	void Draw_Screen_TL(HWND hwnd);

	float m_GridSize;
	float m_GridSnapSize;
	float m_Zoom_Amount;

	HWND Top_Left_Window_Hwnd;
	HWND Top_Left_Banner_Hwnd;

	HBRUSH BackGround_Brush;

	HPEN Pen_Fine_Grid;
	HPEN m_Pen_Grid;

	HDC	m_MemoryhDC_TL;
	ViewVars* VCam_TL;

private:
	static LRESULT CALLBACK Proc_Top_Left_Window(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

};


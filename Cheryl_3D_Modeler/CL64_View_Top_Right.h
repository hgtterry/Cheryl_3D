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

typedef struct tagBrushDrawData_TR
{
	const Box3d* pViewBox;
	HDC 			pDC;
	ViewVars* v;
	int				GroupId;
	//CL64_Doc* pDoc;
	//BrushFlagTest	FlagTest;
	Ogre::uint32	Color;
} BrushDrawData_TR;

class CL64_View_Top_Right
{
public:
	CL64_View_Top_Right();
	~CL64_View_Top_Right();

	void Create_Top_Right_Window();
	void Draw_Screen_TR(HWND hwnd);
	void Redraw_Window_TR();

	void Draw_Faces_TR(Brush* SB);

	static signed int Draw_Brush_2D(Brush* pBrush, void* lParam);

	HWND Top_Right_Window_Hwnd;
	HWND Top_Right_Banner_Hwnd;

	float m_GridSize;
	float m_GridSnapSize;
	float m_Zoom_Scale;

	HBRUSH BackGround_Brush;

	HPEN Pen_Fine_Grid;
	HPEN m_Pen_Grid;
	HPEN PenBrushes;
	HPEN Pen_Camera;

	HDC	m_MemoryhDC_TR;
	ViewVars* VCam_TR;

	BrushDrawData_TR m_brushDrawData_TR;

private:
	static LRESULT CALLBACK Proc_Top_Right_Window(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);

	signed int	BrushList_EnumLeafBrushes(const BrushList* pList, void* pVoid, BrushList_CB	CallBack);

	void Set_VCam_TR_Defaults();
};


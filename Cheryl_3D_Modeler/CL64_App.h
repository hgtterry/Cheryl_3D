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

#pragma once

//#include "CL64_Render_Map.h"
#include "CL64_Views_Com.h"
#include "CL64_View_Top_Left.h"
#include "CL64_View_Top_Right.h"
#include "CL64_View_Bottom_Left.h"
#include "CL64_View_3D.h"

//#include "CL64_Lib_Maths.h"
//#include "G_Box.h"

#include "CL64_Ogre3D_Setup.h"
#include "CL64_ImGui.h"
#include "CL64_ImGui_System_Data.h"
#include "CL64_Model.h"
#include "CL64_Keyboard.h"
#include "CL64_Interface.h"
#include "CL64_Gizmos.h"
#include "CL64_Camera.h"
#include "CL64_Mesh.h"
#include "CL64_Brush_Mgr.h"
#include "CL64_Dialogs.h"
#include "CL64_Top_ToolBar.h"
#include "CL64_File.h"
#include "CL64_Importers.h"
#include "CL64_Assimp.h"
#include "CL64_Textures.h"
#include "CL64_Utilities.h"

#include "CL64_Test.h"


class CL64_App
{
public:
	CL64_App(void);
	~CL64_App(void);

//	CL64_Render_Map*		CL_Render_Map;
	CL64_Views_Com*			CL_Views_Com;
	CL64_View_Top_Left*		CL_View_Top_Left;
	CL64_View_Top_Right*	CL_View_Top_Right;
	CL64_View_Bottom_Left*	CL_View_Bottom_Left;
	CL64_View_3D*			CL_View_3D;

	//CL64_Lib_Maths*			CL_X_Maths;
	//CX_Box*					CL_X_Box;

	CL64_Ogre3D_Setup*		CL_Ogre;
	CL64_ImGui*				CL_ImGui;
	CL64_ImGui_System_Data* CL_ImGui_System_Data;
	CL64_Model*				CL_Model;
	CL64_Keyboard*			CL_Keyboard;
	CL64_Interface*			CL_Interface;
	CL64_Gizmos*			CL_Gizmos;
	CL64_Camera*			CL_Camera;
	CL64_Mesh*				CL_Mesh;
	CL64_Brush_Mgr*			CL_Brush_Mgr;
	CL64_Dialogs*			CL_Dialogs;
	CL64_Top_ToolBar*		CL_Top_ToolBar;
	CL64_File*				CL_File;
	CL64_Importers*			CL_Importers;
	CL64_Assimp*			CL_Assimp;
	CL64_Textures*			CL_Textures;
	CL64_Utilities*			CL_Utilities;

	CL64_Test*				CL_Test;

	void InitApp(void);
	void StartOgre();
	void Close_App();

	void SetMainWinCentre(void) const;
	void Say_Win(const char* Message);
	void Say(const char* Message, const char* Message2 = NULL);
	void Flash_Window();

	HINSTANCE hInst;
	HWND MainHwnd;

	char App_Directory_FullPath[MAX_PATH];

	bool flag_Debug_App;
	bool flag_3D_Started;

	int CursorPosX;
	int CursorPosY;

	HBRUSH AppBackground;
	HBRUSH DM_Background;
	HBRUSH Brush_But_Pressed;
	HBRUSH Brush_But_Normal;
	HBRUSH Brush_But_Normal_DM;
	HBRUSH Brush_But_Hover;
	HBRUSH Brush_Tabs_UnSelected;
	HBRUSH Brush_Tabs;
	HBRUSH BlackBrush;
	HBRUSH Brush_White;
	HBRUSH Brush_Top_ToolBar;
	HBRUSH Brush_Red;
	HBRUSH Brush_Green;
	HBRUSH Brush_Blue;
	HBRUSH Brush_But_Test;

	HPEN GreenPen;
	HPEN WhitePen;

	HFONT Font_CB10;
	HFONT Font_CB15;
	HFONT Font_CB18;
	HFONT Font_Arial20;
	HFONT Font_Banner;

	HCURSOR CUR;

private:
	void Set_Brushes_Fonts(void);
};

extern CL64_App* App;


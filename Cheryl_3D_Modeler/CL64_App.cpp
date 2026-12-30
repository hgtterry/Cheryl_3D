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
#include "CL64_App.h"

CL64_App::CL64_App(void)
{
	//CL_Render_Map =			nullptr;
	CL_Views_Com =			nullptr;
	CL_View_Top_Left =		nullptr;
	CL_View_Top_Right =		nullptr;
	CL_View_Bottom_Left =	nullptr;
	CL_View_3D =			nullptr;

	//CL_X_Maths =			nullptr;
	//CL_X_Box =			nullptr;

	CL_Ogre =				nullptr;
	CL_ImGui =				nullptr;
	CL_ImGui_System_Data =	nullptr;
	CL_Model =				nullptr;
	CL_Keyboard =			nullptr;
	CL_Interface =			nullptr;
	CL_Gizmos =				nullptr;
	CL_Camera =				nullptr;
	CL_Mesh =				nullptr;
	CL_Brush_Mgr =			nullptr;
	CL_Dialogs =			nullptr;
	CL_Top_ToolBar =		nullptr;
	CL_File =				nullptr;
	CL_Importers =			nullptr;
	CL_Assimp =				nullptr;
	CL_Textures =			nullptr;
	CL_Utilities =			nullptr;

	CL_Test =				nullptr;

	CursorPosX = 500;
	CursorPosY = 500;

	hInst = nullptr;
	MainHwnd = nullptr;

	App_Directory_FullPath[0] = 0;

	AppBackground = 0;
	DM_Background = 0;
	Brush_But_Pressed = 0;
	Brush_But_Normal = 0;
	Brush_But_Normal_DM = 0;
	Brush_But_Hover = 0;
	Brush_Tabs_UnSelected = 0;
	Brush_Tabs = 0;

	GreenPen = 0;
	WhitePen = 0;

	BlackBrush = 0;
	Brush_White = 0;
	Brush_Red = 0;
	Brush_Green = 0;
	Brush_Blue = 0;
	Brush_But_Test = 0;

	Font_CB10 = 0;
	Font_CB15 = 0;
	Font_CB18 = 0;
	Font_Arial20 = 0;
	Font_Banner = 0;

	CUR = 0;

	flag_Debug_App = false;
	flag_3D_Started = false;
}

CL64_App::~CL64_App(void)
{
}

// *************************************************************************
// *				InitApp:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_App::InitApp(void)
{
	//CL_Render_Map =			new CL64_Render_Map();
	CL_Views_Com =			new CL64_Views_Com();
	CL_View_Top_Left =		new CL64_View_Top_Left();
	CL_View_Top_Right =		new CL64_View_Top_Right();
	CL_View_Bottom_Left =	new CL64_View_Bottom_Left();
	CL_View_3D =			new CL64_View_3D();

	//CL_X_Maths =			new CL64_Lib_Maths();
	//CL_X_Box =				new CX_Box();

	CL_Ogre =				new CL64_Ogre3D_Setup();
	CL_ImGui =				new CL64_ImGui();
	CL_ImGui_System_Data =	new CL64_ImGui_System_Data();
	CL_Model =				new CL64_Model();
	CL_Keyboard =			new CL64_Keyboard();
	CL_Interface =			new CL64_Interface();
	CL_Gizmos =				new CL64_Gizmos();
	CL_Camera =				new CL64_Camera();
	CL_Mesh =				new CL64_Mesh();
	CL_Brush_Mgr =			new CL64_Brush_Mgr();
	CL_Dialogs =			new CL64_Dialogs();
	CL_Top_ToolBar =		new CL64_Top_ToolBar();
	CL_File =				new CL64_File;
	CL_Importers =			new CL64_Importers();
	CL_Assimp =				new CL64_Assimp();
	CL_Textures =			new CL64_Textures();
	CL_Utilities =			new CL64_Utilities();

	CL_Test =				new CL64_Test();

	Set_Brushes_Fonts();
}

// *************************************************************************
// *				StartOgre:- Terry and Hazel Flanigan 2026     	 	   *
// *************************************************************************
void CL64_App::StartOgre()
{
	KillTimer(App->MainHwnd, 1);

	//Sleep(100);

	////EndDialog(App->ViewPLeaseWait, LOWORD(0));

	App->flag_3D_Started = true;

	RedrawWindow(App->CL_Views_Com->Grids_View_BG_Dlg_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	App->CL_Interface->Show_Grid_Windows(true);

	App->CL_Ogre->RenderFrame(5);

	App->CL_Ogre->Render_Loop_3D();

	Close_App();

	//SystemParametersInfo(SPI_SETSCREENSAVEACTIVE, TRUE, NULL, TRUE);
	PostQuitMessage(0);
}

// *************************************************************************
// *				Close_App:- Terry and Hazel Flanigan 2026     	  	   *
// *************************************************************************
void CL64_App::Close_App()
{
	if (App->CL_Ogre->mRoot)
	{
		delete App->CL_Ogre->mRoot;
		App->CL_Ogre->mRoot = NULL;
	}

	ImGui::DestroyContext();

	//// Delete Contents of working folder
	//char mWorld_File_PathAndFile[MAX_PATH];
	//strcpy(mWorld_File_PathAndFile, App->App_Directory_FullPath);
	//strcat(mWorld_File_PathAndFile, "\\");
	//strcat(mWorld_File_PathAndFile, "Data");
	//strcat(mWorld_File_PathAndFile, "\\");
	//strcat(mWorld_File_PathAndFile, "World_Test");
	//App->CL_Utilities->Delete_Folder_Contents(mWorld_File_PathAndFile);

	PostQuitMessage(0);
}

// *************************************************************************
// *		Set_Brushes_Fonts:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_App::Set_Brushes_Fonts(void)
{
	// Initialize brushes
	AppBackground = CreateSolidBrush(RGB(213, 222, 242));
	DM_Background = CreateSolidBrush(RGB(77, 77, 77));

	BlackBrush = CreateSolidBrush(RGB(0, 0, 0));
	Brush_White = CreateSolidBrush(RGB(255, 255, 255));
	Brush_Top_ToolBar = CreateSolidBrush(RGB(90, 90, 90));

	GreenPen = CreatePen(PS_INSIDEFRAME, 0, RGB(0, 255, 0));
	WhitePen = CreatePen(PS_INSIDEFRAME, 0, RGB(255, 255, 255));

	Brush_Red = CreateSolidBrush(RGB(255, 0, 0));
	Brush_Green = CreateSolidBrush(RGB(0, 255, 0));
	Brush_Blue = CreateSolidBrush(RGB(0, 0, 255));

	Brush_Tabs = CreateSolidBrush(RGB(255, 255, 255));
	Brush_Tabs_UnSelected = CreateSolidBrush(RGB(240, 240, 240));

	Brush_But_Normal = CreateSolidBrush(RGB(255, 255, 180));
	Brush_But_Normal_DM = CreateSolidBrush(RGB(46, 89, 148));

	Brush_But_Hover = CreateSolidBrush(RGB(255, 255, 230));
	Brush_But_Pressed = CreateSolidBrush(RGB(240, 240, 190));
	Brush_But_Test = CreateSolidBrush(RGB(240, 240, 190));

	// Initialize fonts
	Font_CB10 = CreateFont(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, 0, OUT_TT_ONLY_PRECIS, 0, 0, 0, "Courier Black");
	Font_CB15 = CreateFont(-15, 0, 0, 0, FW_NORMAL, 0, 0, 0, 0, OUT_TT_ONLY_PRECIS, 0, 0, 0, "Courier Black");
	Font_CB18 = CreateFont(-18, 0, 0, 0, FW_NORMAL, 0, 0, 0, 0, OUT_TT_ONLY_PRECIS, 0, 0, 0, "Courier Black");
	Font_Arial20 = CreateFont(-20, 0, 0, 0, FW_NORMAL, 0, 0, 0, 0, OUT_TT_ONLY_PRECIS, 0, 0, 0, "Arial");
	Font_Banner = CreateFont(-30, 0, 0, 0, FW_BOLD, 0, 0, 0, 0, OUT_TT_ONLY_PRECIS, 0, 0, 0, "Arial Black");

}

// *************************************************************************
// *			SetMainWinCentre:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_App::SetMainWinCentre(void) const
{
	int ClientWidth_X = GetSystemMetrics(SM_CXSCREEN);
	int ClientHeight_Y = GetSystemMetrics(SM_CYSCREEN);

	RECT Control;
	GetClientRect(MainHwnd, &Control);

	int AllX = (ClientWidth_X / 2) - (Control.right / 2) - 10;
	int AllY = (ClientHeight_Y / 2) - (Control.bottom / 2) - 30;

	SetWindowPos(MainHwnd, NULL, AllX, AllY, 0, 0, SWP_NOSIZE);
}

// *************************************************************************
// *				Say:- Terry Mo and Hazel 2024						   *
// *************************************************************************
void CL64_App::Say(const char* Message, const char* Message2)
{
	// Prepare Message
	std::string text(Message);
	std::string text2 = (Message2 != nullptr) ? Message2 : " ";

	// Call the Message function
	App->CL_Dialogs->Message((LPSTR)text.c_str(), (LPSTR)text2.c_str());
}

// *************************************************************************
// *			Say_Win:- Terry and Hazel Flanigan 2026					   *
// *************************************************************************
void CL64_App::Say_Win(const char* Message)
{
	MessageBox(App->MainHwnd, Message, "Message", MB_OK);
}

// *************************************************************************
// *			Flash_Window:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_App::Flash_Window()
{
	FlashWindow(App->MainHwnd, true);
}

#include "pch.h"
#include "CL64_App.h"
#include "CL64_Interface.h"

CL64_Interface::CL64_Interface()
{
	flag_Grids_Are_Visible = false;
}

CL64_Interface::~CL64_Interface()
{
}

// *************************************************************************
// *			Show_Grid_Windows:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Interface::Show_Grid_Windows(bool Show)
{
	if (Show == true)
	{
		ShowWindow(App->CL_View_Top_Left->Top_Left_Window_Hwnd, true);
		ShowWindow(App->CL_View_Top_Right->Top_Right_Window_Hwnd, true);
		ShowWindow(App->CL_View_Bottom_Left->Bottom_Left_Window_Hwnd, true);
		ShowWindow(App->CL_View_3D->Bottom_Right_Window_Hwnd, true);

		flag_Grids_Are_Visible = true;
	}
	else
	{
		ShowWindow(App->CL_View_Top_Left->Top_Left_Window_Hwnd, false);
		ShowWindow(App->CL_View_Top_Right->Top_Right_Window_Hwnd, false);
		ShowWindow(App->CL_View_Bottom_Left->Bottom_Left_Window_Hwnd, false);
		ShowWindow(App->CL_View_3D->Bottom_Right_Window_Hwnd, false);

		flag_Grids_Are_Visible = false;
	}
}
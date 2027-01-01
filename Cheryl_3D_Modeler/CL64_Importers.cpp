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
#include "CL64_Importers.h"

CL64_Importers::CL64_Importers(void)
{
}

CL64_Importers::~CL64_Importers(void)
{
}

// *************************************************************************
// *			Assimp_Loader:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
bool CL64_Importers::Assimp_Loader(bool UseDialog, const LPCWSTR Filetype, const LPCWSTR Extension)
{
	/*if (App->CL_Model->flag_Model_Loaded == true)
	{
		App->CL_Dialogs->YesNo("Model Loaded", "Clear");

		if (App->CL_Dialogs->flag_Dlg_Canceled == true)
		{
			return 1;
		}
	}*/

	if (UseDialog)
	{
		if (!App->CL_File->Open_File(Filetype, Extension))
		{
			return false;
		}

		App->CL_Model->Clear_Model();

		strcpy(App->CL_File->Loaded_PathFileName, App->CL_File->s_Path_And_File.c_str());
		strcpy(App->CL_File->Loaded_FileName, App->CL_File->s_Just_FileName.c_str());

	}

	//App->CL_PB->Start_ProgressBar();
	//App->CL_PB->Set_Progress((LPSTR)"Loading Model", 3);

	//// Clear previous model
	//App->CL_PB->Nudge((LPSTR)"Clear Model");
	/*App->CL_Model->Clear_Model();*/
	//App->CL_Editor_Control->Set_Editor_Import_Model();

	//// Temporary resource management commented out for review
	//// App->CL_Resources->Destroy_Resources_Group(App->CL_Resources->Ogre_Loader_Resource_Group);
	//// App->CL_Resources->Ogre_ExternalResourceLoaded = 0;

	//App->CL_Resources->mSelected_Resource_Group = "App_Resource_Group";

	//// Set paths and load file
	//App->CL_PB->Nudge((LPSTR)"Set_Paths");
	App->CL_Model->Set_Paths();

	//App->CL_PB->Nudge((LPSTR)"Load File");
	if (App->CL_Assimp->LoadFile(App->CL_File->Loaded_PathFileName) == false)
	{
		App->Say("Failed To Load");
		return false;
	}

	App->CL_Model->Model_Type = Enums::Model_Type_Assimp;
	App->CL_Model->flag_Model_Loaded = true;
	//App->CL_Properties_Materials->Fill_Materials_ListBox();

	//App->CL_Camera->Reset_View_and_Zoom();
	//App->CL_Interface->Set_Title(false);
	//App->CL_Interface->Set_Menu_Items_Import();

	//Set_Editor();
	//App->CL_File_IO->RecentFileHistory_Update();

	//App->CL_Properties_Materials->Selected_Group = 0;
	//App->CL_Properties_Materials->Update_Dlg_Bmp_Texture();
	//App->CL_Properties_Materials->Get_First_Texture();

	App->CL_Brush_Mgr->Create_Brush_Test();

	//if (App->CL_Editor_Control->flag_Mode_3DEditor_View == true)
	//{
	//	App->CL_Editor_Control->Set_3DEditor_View();
	//}
	//else
	//{
	//	App->CL_Editor_Control->Set_Map_View();
	//}

	//App->CL_PB->Stop_Progress_Bar((LPSTR)"Test");
	//App->CL_Ogre->Listener_OGL->flag_Render_Groups = true;
	//App->CL_Ogre->Listener_OGL->flag_ShowTextured = true;

	

	App->CL_Mesh->Mesh_Group_To_Ogre3D(true);

	App->CL_Views_Com->Reset_Views_All(1);

	if (App->CL_Model->flag_Model_Loaded == true)
	{
		App->CL_View_Top_Left->Zoom_To_Model();
		App->CL_View_Top_Right->Zoom_To_Model();
		App->CL_View_Bottom_Left->Zoom_To_Model();
	}

	App->CL_Ogre->RenderFrame(7);

	App->CL_Top_ToolBar->Set_Loaded_Filename();

	App->Say(App->CL_File->Loaded_FileName);
	return true;
}

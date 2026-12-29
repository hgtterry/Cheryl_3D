#include "pch.h"
#include "CL64_App.h"
#include "Structs.h"
#include "CL64_Brush_Mgr.h"

#include "CX_FaceList.h"
#include "CX_Face.h"
#include "CX_Brush.h"

CL64_Brush_Mgr::CL64_Brush_Mgr()
{
	LastTemplateTypeName[0] = 0;

	CurBrush = nullptr;
	Model_Brush = nullptr;
	Current_Level = nullptr;
}

CL64_Brush_Mgr::~CL64_Brush_Mgr()
{
}

// *************************************************************************
// *						RemoveBrush									   *
// *************************************************************************
void CL64_Brush_Mgr::RemoveBrush(Brush* pBrush)
{
	auto p_Brush = CX_Brush();
	p_Brush.BrushList_Remove(Current_Level->Brushes, pBrush);
}

// *************************************************************************
// *		    Init_Brush_System:- Terry and Hazel Flanigan 2026 	 	   *
// *************************************************************************
void CL64_Brush_Mgr::Init_Brush_System()
{
	strcpy(LastTemplateTypeName, "Box");

	Current_Level = Level_Create();

	/*pSelBrushes = App->CL_X_SelBrushList->SelBrushList_Create();
	pTempSelBrushes = App->CL_X_SelBrushList->SelBrushList_Create();
	pSelFaces = App->CL_X_SelFaceList->SelFaceList_Create();*/

	//SetLockAxis(0);	// Start with no axis locked

	//// create our default box 
	//BrushTemplate_Box* pBoxTemplate;

	//pBoxTemplate = App->CL_Level->Level_GetBoxTemplate();

	//BTemplate = App->CL_X_BrushTemplate->BrushTemplate_CreateBox(pBoxTemplate);

	//App->CL_X_Brush->Brush_Bound(BTemplate);
	//CurBrush = BTemplate;

	//mModeTool = ID_TOOLS_TEMPLATE;

	//App->CL_X_Maths->Vector3_Clear(&SelectedGeoCenter);

	//strcpy(App->CL_Export->mJustName, App->CL_File->MTF_Just_Name);

	//CheckMenuItem(App->Menu_Map, ID_CAMERA_TRACKCAMERA, MF_BYCOMMAND | MF_CHECKED);

}

// *************************************************************************
// *							Level_Create							   *
// *************************************************************************
Level* CL64_Brush_Mgr::Level_Create()
{
	Level* m_pLevel = NULL;

	m_pLevel = new Level;

	if (m_pLevel != NULL)
	{
		auto p_Brush = CX_Brush();

		m_pLevel->Brushes = p_Brush.BrushList_Create();

		if (m_pLevel->Brushes == NULL)
		{
			App->Say_Win("Can not create brush lists");
			return m_pLevel;
		}

		//strcpy(TXL_PathAndFile, "Empty");
		//strcpy(TXL_Just_File_Name, "Empty");

		//m_pLevel->WadSizeInfos = NULL;

		//GridInfo* pGridInfo;
		//pGridInfo = &m_pLevel->GridSettings;
		//pGridInfo->GridType = GridTexel;
		//pGridInfo->SnapType = GridTexel;
		//pGridInfo->MetricSnapSize = GridSize_Decimeter;
		//pGridInfo->TexelSnapSize = 8;
		//pGridInfo->RotationSnap = 15;


		///*for (int iView = 0; iView < NUM_VIEWS; ++iView)
		//{
		//	ViewStateInfo* pInfo;

		//	pInfo = &pLevel->ViewInfo[iView];
		//	pInfo->IsValid = GE_FALSE;
		//	pInfo->ZoomFactor = 1.0f;
		//	geVec3d_Clear(&pInfo->PitchRollYaw);
		//	geVec3d_Set(&pInfo->CameraPos, 0.0f, 0.0f, 0.0f);
		//}*/

		///*App->CL_X_BrushTemplate->BrushTemplate_ArchDefaults(&m_pLevel->ArchTemplate);
		//App->CL_X_BrushTemplate->BrushTemplate_BoxDefaults(&m_pLevel->BoxTemplate);
		//App->CL_X_BrushTemplate->BrushTemplate_ConeDefaults(&m_pLevel->ConeTemplate);
		//App->CL_X_BrushTemplate->BrushTemplate_CylinderDefaults(&m_pLevel->CylinderTemplate);
		//App->CL_X_BrushTemplate->BrushTemplate_SpheroidDefaults(&m_pLevel->SpheroidTemplate);
		//App->CL_X_BrushTemplate->BrushTemplate_StaircaseDefaults(&m_pLevel->StaircaseTemplate);*/

		//App->CL_X_Maths->Vector3_Clear(&m_pLevel->TemplatePos);

		//m_pLevel->DrawScale = 0.50f;
		//m_pLevel->LightmapScale = 2.0f;
	}
	else
	{
		App->Say_Win("Cannot Creat Level");
		return nullptr;

	}

	return m_pLevel;
}

// *************************************************************************
// *		Create_Brush_Test:- Terry and Hazel Flanigan 2026 			   *
// *************************************************************************
void CL64_Brush_Mgr::Create_Brush_Test()
{
	auto p_Face_List = CX_FaceList();
	auto p_Face = CX_Face();
	auto p_Brush = CX_Brush();

	Face* f = NULL;

	int NumFaces = App->CL_Model->FaceCount;
	FaceList* fl = p_Face_List.FaceList_Create(NumFaces);
	if (!fl)
	{
		App->Say_Win("Can not create Faces");
		return;
	}

	int GroupCount = App->CL_Model->GroupCount;
	int Count = 0;

	while (Count < GroupCount)
	{
		//MeshData_Face_Groups(Count);
		auto& p_Group = App->CL_Mesh->Mesh_Group[Count];
		int faceCount = p_Group->GroupFaceCount;

		// Iterate through each face in the group
		for (int i = 0; i < faceCount; ++i)
		{
			T_Vec3 FaceVerts[3];

			// Retrieve vertex indices for the current face
			int A = p_Group->Face_Data[i].a;
			int B = p_Group->Face_Data[i].b;
			int C = p_Group->Face_Data[i].c;

			// Specify the vertices of the polygon
			FaceVerts[0].x = p_Group->vertex_Data[A].x;
			FaceVerts[0].y = p_Group->vertex_Data[A].y;
			FaceVerts[0].z = p_Group->vertex_Data[A].z;

			FaceVerts[1].x = p_Group->vertex_Data[B].x;
			FaceVerts[1].y = p_Group->vertex_Data[B].y;
			FaceVerts[1].z = p_Group->vertex_Data[B].z;

			FaceVerts[2].x = p_Group->vertex_Data[C].x;
			FaceVerts[2].y = p_Group->vertex_Data[C].y;
			FaceVerts[2].z = p_Group->vertex_Data[C].z;

			f = p_Face.Face_Create(3, FaceVerts, 0);

			if (f)
			{
				p_Face_List.FaceList_AddFace(fl, f);
			}
		}

		Count++;
	}

	Model_Brush = nullptr;
	Model_Brush = p_Brush.Brush_Create(BRUSH_LEAF, fl, NULL);

	if (Model_Brush)
	{
			Level_AppendBrush(Model_Brush);

		//	App->CL_Doc->SetDefaultBrushTexInfo(Model_Brush);
		//	App->CL_X_Brush->Brush_Bound(Model_Brush);

			strcpy(Model_Brush->Name, "Test");
			//App->CL_X_Brush->Brush_SetName(Model_Brush, App->CL_File->Model_Just_Name);

			CurBrush = Model_Brush;

		//	App->CL_Brush_X->Set_Brush_Faces_Name(App->CL_Doc->CurBrush);

		//	UpdateAllViews(Enums::UpdateViews_Grids);

			//App->Say_Win("Brush Created");
	}
}

// *************************************************************************
// *						Level_AppendBrush							   *
// *************************************************************************
void CL64_Brush_Mgr::Level_AppendBrush(Brush* pBrush)
{
	auto p_Brush = CX_Brush();

	p_Brush.BrushList_Append(Current_Level->Brushes, pBrush);
}

// *************************************************************************
// *						BrushList_EnumLeafBrushes					   *
// *************************************************************************
signed int	CL64_Brush_Mgr::BrushList_EnumLeafBrushes(const BrushList* pList, void* pVoid, BrushList_CB	CallBack)
{
	signed int	bResult = true;	// TRUE means entire list was processed
	Brush* b;

	for (b = pList->First; b; b = b->Next)
	{
		assert(b->Type != BRUSH_CSG);

		if (b->Type == BRUSH_MULTI)
		{
			if (!BrushList_EnumLeafBrushes(b->BList, pVoid, CallBack))
			{
				break;
			}
		}
		else if ((bResult = CallBack(b, pVoid)) == false)
		{

			break;
		}
	}

	return bResult;
}

// *************************************************************************
// *							Get_Brush_Count							   *
// *************************************************************************
int CL64_Brush_Mgr::Get_Brush_Count(void)
{
	int Count = 0;
	Brush* b;

	BrushList* pList = Current_Level->Brushes;

	b = pList->First;
	while (b != NULL)
	{
		Count++;
		b = b->Next;
	}

	return Count;
}

// *************************************************************************
// *							Get_Brush_ByIndex						   *
// *************************************************************************
Brush* CL64_Brush_Mgr::Get_Brush_ByIndex(int Index)
{
	BrushList* pList = App->CL_Brush_Mgr->Current_Level->Brushes;

	int Count = 0;
	Brush* b;
	b = pList->First;
	while (b != NULL)
	{
		if (Count == Index)
		{
			return b;
		}

		Count++;
		b = b->Next;
	}

	return NULL;
}

// *************************************************************************
// *						Brush_IsMulti								   *
// *************************************************************************
signed int CL64_Brush_Mgr::Brush_IsMulti(const Brush* b)
{
	assert(b != NULL);

	return (b->Type == BRUSH_MULTI) ? true : false;
}

// *************************************************************************
// *         UpdateAllViews:- Terry and Hazel Flanigan 2026                *
// *************************************************************************
void CL64_Brush_Mgr::UpdateAllViews(int Update_Mode)
{

	ViewVars* Save_View = App->CL_Views_Com->Current_View;

	// Redraw windows based on the update mode
	switch (Update_Mode)
	{
	case Enums::UpdateViews_Grids:
		Redraw_Grid_Views();
		break;

	case Enums::UpdateViews_3D:
		Update3DView();
		break;

	case Enums::UpdateViews_All:
		Redraw_Grid_Views();
		Update3DView();
		break;

	default:
		// Handle unexpected update modes if necessary
		break;
	}

	App->CL_Views_Com->Current_View = Save_View;
}

// *************************************************************************
// *         Redraw_Grid_Views:- Terry and Hazel Flanigan 2026             *
// *************************************************************************
void CL64_Brush_Mgr::Redraw_Grid_Views()
{
	RedrawWindow(App->CL_View_Top_Left->Top_Left_Window_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	RedrawWindow(App->CL_View_Top_Right->Top_Right_Window_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
	RedrawWindow(App->CL_View_Bottom_Left->Bottom_Left_Window_Hwnd, NULL, NULL, RDW_INVALIDATE | RDW_UPDATENOW);
}

// *************************************************************************
// *             Update3DView:- Terry and Hazel Flanigan 2026              *
// *************************************************************************
void CL64_Brush_Mgr::Update3DView()
{
	/*int brushCount = App->CL_X_Brush->Get_Brush_Count();
	if (brushCount > 0)
	{
		App->CL_Mesh_Mgr->Rebuild_3D_Model();
	}
	else
	{
		if (App->CL_Mesh_Mgr->World_Ent && App->CL_Mesh_Mgr->World_Node)
		{
			App->CL_Mesh_Mgr->World_Node->setVisible(false);
		}
	}*/
}

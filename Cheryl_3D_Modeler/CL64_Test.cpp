#include "pch.h"
#include "CL64_App.h"
#include "Structs.h"
#include "CL64_Test.h"


CL64_Test::CL64_Test()
{
	Model_Brush = NULL;
}

CL64_Test::~CL64_Test()
{
}

// *************************************************************************
// *	  		Load_Test_Model:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Test::Load_Test_Model()
{
	auto& m_Model_Ent = App->CL_Model->Imported_Ogre_Ent;
	auto& m_Model_Node = App->CL_Model->Imported_Ogre_Node;

	if (m_Model_Ent)
	{
		return;
	}

	// New_Room.mesh
	// Sinbad.mesh
	// Cube.mesh

	m_Model_Ent = App->CL_Ogre->mSceneMgr->createEntity("TestMesh", "Cube.mesh", "App_Resource_Group");
	m_Model_Node = App->CL_Ogre->mSceneMgr->getRootSceneNode()->createChildSceneNode();
	m_Model_Node->attachObject(m_Model_Ent);

	App->CL_Camera->Reset_Camera(0, 5, 35);
	App->CL_Gizmos->Reset_Grid();

	m_Model_Node->setPosition(0, 0, 0);
	m_Model_Node->setScale(1, 1, 1);
	m_Model_Node->setVisible(true);

	App->CL_Model->Model_Type = Enums::Model_Type_Ogre3D;

	App->CL_Camera->Reset_View_and_Zoom();

	App->CL_Mesh->Ogre_To_Mesh_Data(m_Model_Ent);

	Create_Brush();
}

#include "CX_FaceList.h"
#include "CX_Face.h"
#include "CX_Brush.h"

// *************************************************************************
// *			Create_Brush:- Terry and Hazel Flanigan 2026 			   *
// *************************************************************************
void CL64_Test::Create_Brush()
{
	auto p_Face_List = CX_FaceList();
	auto p_Face = CX_Face();
	auto p_Brush = CX_Brush();

	Face* f;
	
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

	Model_Brush = NULL;
	Model_Brush = p_Brush.Brush_Create(BRUSH_LEAF, fl, NULL);

	if (Model_Brush)
	{
	//	App->CL_Level->Level_AppendBrush(Model_Brush);

	//	App->CL_Doc->SetDefaultBrushTexInfo(Model_Brush);
	//	App->CL_X_Brush->Brush_Bound(Model_Brush);

	//	App->CL_X_Brush->Brush_SetName(Model_Brush, App->CL_File->Model_Just_Name);

	//	App->CL_Doc->CurBrush = Model_Brush;
	//	App->CL_Brush_X->Set_Brush_Faces_Name(App->CL_Doc->CurBrush);

	//	App->CL_Doc->UpdateAllViews(Enums::UpdateViews_Grids);
		//App->Say("Brush Created");
	}
}
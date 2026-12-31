#include "pch.h"
#include "CL64_App.h"
#include "CL64_Model.h"

CL64_Model::CL64_Model(void)
{
	Model_Type = Enums::Model_Type_None;

	TextureCount = 0;
	GroupCount = 0;
	VerticeCount = 0;
	FaceCount = 0;

	Ogre_Model_Visible = true;
	flag_Model_Loaded = false;

	Imported_Ogre_Ent = nullptr;
	Imported_Ogre_Node = nullptr;

	BBox_Max = Ogre::Vector3::ZERO;
	BBox_Min = Ogre::Vector3::ZERO;
	BBox_Size = Ogre::Vector3::ZERO;
	BBox_Centre = Ogre::Vector3::ZERO;
	BBox_Radius = 0;
	flag_BoundingBox_Created = false;
}

CL64_Model::~CL64_Model(void)
{
}

// *************************************************************************
// *				Show_Model:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Model::Show_Model(bool Show)
{
	if (Imported_Ogre_Node && App->CL_Model->Model_Type == Enums::Model_Type_Ogre3D)
	{
		Ogre_Model_Visible = Show;
		Imported_Ogre_Node->setVisible(Show);
	}
}

// *************************************************************************
// *				Reset_Model:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Model::Reset_Model()
{
	if (Imported_Ogre_Node && App->CL_Model->Model_Type == Enums::Model_Type_Ogre3D)
	{
		Imported_Ogre_Node->setOrientation(Ogre::Quaternion::IDENTITY);
		Imported_Ogre_Node->setPosition(0, 0, 0);
	}

	App->CL_Ogre->Listener_OGL->RX = 0;
	App->CL_Ogre->Listener_OGL->RZ = 0;
}

// *************************************************************************
// *			Clear_Model:- Terry and Hazel Flanigan 2026				   *
// *************************************************************************
void CL64_Model::Clear_Model()
{
	// Check if the imported Ogre entity and node exist
	if (App->CL_Model->Imported_Ogre_Ent && App->CL_Model->Imported_Ogre_Node)
	{
		// Detach all objects from the node and destroy the node and entity
		App->CL_Model->Imported_Ogre_Node->detachAllObjects();
		App->CL_Ogre->mSceneMgr->destroySceneNode(App->CL_Model->Imported_Ogre_Node);
		App->CL_Ogre->mSceneMgr->destroyEntity(App->CL_Model->Imported_Ogre_Ent);

		// Nullify pointers to prevent dangling references
		App->CL_Model->Imported_Ogre_Ent = nullptr;
		App->CL_Model->Imported_Ogre_Node = nullptr;
	}

	// Check if the Internal entity and node exist
	if (App->CL_Mesh->Internal_Ent && App->CL_Mesh->Internal_Node)
	{
		// Detach all objects from the node and destroy the node and entity
		App->CL_Mesh->Internal_Node->detachAllObjects();
		App->CL_Ogre->mSceneMgr->destroySceneNode(App->CL_Mesh->Internal_Node);
		App->CL_Ogre->mSceneMgr->destroyEntity(App->CL_Mesh->Internal_Ent);

		// Nullify pointers to prevent dangling references
		App->CL_Mesh->Internal_Ent = nullptr;
		App->CL_Mesh->Internal_Node = nullptr;
	}

	// Clear groups
	for (int Count = 0; Count < GroupCount; ++Count)
	{
		auto& p_Group = App->CL_Mesh->Mesh_Group;

		// Check if the group exists before clearing
		if (p_Group[Count] != nullptr)
		{
			// Clear vertex, face, normal, and texture coordinate data
			p_Group[Count]->vertex_Data.clear();
			p_Group[Count]->Face_Data.clear();
			p_Group[Count]->Normal_Data.clear();
			p_Group[Count]->MapCord_Data.clear();

			// Delete the base bitmap if it exists
			if (p_Group[Count]->Base_Bitmap)
			{
				DeleteObject(p_Group[Count]->Base_Bitmap);
			}

			// Delete the group and nullify the pointer
			delete p_Group[Count];
			p_Group[Count] = nullptr;
		}
	}

	App->CL_Model->flag_Model_Loaded = false;

	if (App->CL_Brush_Mgr->Model_Brush)
	{
		App->CL_Brush_Mgr->RemoveBrush(App->CL_Brush_Mgr->Model_Brush);
		App->CL_Brush_Mgr->Model_Brush = NULL;
		App->CL_Views_Com->Reset_Views_All(1);
	}

	// Reset counts to zero
	GroupCount = 0;
	TextureCount = 0;
	//MotionCount = 0;
	VerticeCount = 0;
	FaceCount = 0;
	//BoneCount = 0;

	App->CL_Camera->Reset_Camera(0, 5, 35);
	App->CL_Gizmos->Reset_Grid_And_Hair();

	App->CL_Model->Model_Type = Enums::Model_Type_None;

	Reset_Model();
	
	strcpy(App->CL_File->Loaded_FileName, "None Loaded");	
	App->CL_Top_ToolBar->Set_Loaded_Filename();
	
}

// *************************************************************************
// *		Create_BondingBox_Model:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Model::Set_BondingBox_Model()
{
	auto& p_Mesh_Group = App->CL_Mesh->Mesh_Group;

	if (GroupCount > 0 && App->CL_Model->VerticeCount > 4)
	{
		// Initialize bounding box with the first vertex
		const auto& firstVertex = p_Mesh_Group[0]->vertex_Data[0];
		BBox_Min = BBox_Max = Ogre::Vector3(firstVertex.x, firstVertex.y, firstVertex.z);

		// Iterate through each group and vertex to find the min and max
		for (int count = 0; count < GroupCount; ++count)
		{
			for (int vertCount = 0; vertCount < p_Mesh_Group[count]->GroupVertCount; ++vertCount)
			{
				const auto& vertex = p_Mesh_Group[count]->vertex_Data[vertCount];
				BBox_Min.x = std::min(BBox_Min.x, vertex.x);
				BBox_Min.y = std::min(BBox_Min.y, vertex.y);
				BBox_Min.z = std::min(BBox_Min.z, vertex.z);
				BBox_Max.x = std::max(BBox_Max.x, vertex.x);
				BBox_Max.y = std::max(BBox_Max.y, vertex.y);
				BBox_Max.z = std::max(BBox_Max.z, vertex.z);
			}
		}

		// Calculate size and radius
		BBox_Size = BBox_Max - BBox_Min;
		BBox_Radius = std::min(BBox_Size.x, BBox_Size.z) / 2.0f;

		// Calculate center
		BBox_Centre = (BBox_Min + BBox_Max) / 2.0f;
	}

	flag_BoundingBox_Created = true;
}

// *************************************************************************
// *			Set_Paths:- Terry and Hazel Flanigan 2024				   *
// *************************************************************************
void CL64_Model::Set_Paths(void)
{
	// Model Folder Path
	int len1 = strlen(App->CL_File->Loaded_FileName);
	int len2 = strlen(App->CL_File->Loaded_PathFileName);
	strcpy(App->CL_File->Model_FolderPath, App->CL_File->Loaded_PathFileName);
	App->CL_File->Model_FolderPath[len2 - len1] = 0;

	if (_stricmp(App->CL_File->Loaded_FileName + strlen(App->CL_File->Loaded_FileName) - 5, ".mesh") == 0)
	{
		strcpy(App->CL_File->Model_Just_Name, App->CL_File->Loaded_FileName);
		int Len = strlen(App->CL_File->Model_Just_Name);
		App->CL_File->Model_Just_Name[Len - 5] = 0;
	}
	else if (_stricmp(App->CL_File->Loaded_FileName + strlen(App->CL_File->Loaded_FileName) - 5, ".G3ds") == 0)
	{
		strcpy(App->CL_File->Loaded_FileName, App->CL_File->Loaded_FileName);
		int Len = strlen(App->CL_File->Loaded_FileName);
		App->CL_File->Loaded_FileName[Len - 5] = 0;
	}
	else if (_stricmp(App->CL_File->Loaded_FileName + strlen(App->CL_File->Loaded_FileName) - 5, ".Wepf") == 0)
	{

	}
	else
	{
		strcpy(App->CL_File->Model_Just_Name, App->CL_File->Loaded_FileName);
		int Len = strlen(App->CL_File->Model_Just_Name);
		App->CL_File->Model_Just_Name[Len - 4] = 0;
	}
}

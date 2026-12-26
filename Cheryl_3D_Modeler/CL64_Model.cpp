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

	Imported_Ogre_Ent = nullptr;
	Imported_Ogre_Node = nullptr;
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

	// Reset counts to zero
	GroupCount = 0;
	TextureCount = 0;
	//MotionCount = 0;
	VerticeCount = 0;
	FaceCount = 0;
	//BoneCount = 0;

	App->CL_Camera->Reset_Camera(0, 5, 35);
	App->CL_Gizmos->Reset_Grid();

	App->CL_Model->Model_Type = Enums::Model_Type_None;
}

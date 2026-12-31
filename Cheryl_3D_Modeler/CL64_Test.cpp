#include "pch.h"
#include "CL64_App.h"
#include "Structs.h"
#include "CL64_Test.h"


CL64_Test::CL64_Test()
{
	
}

CL64_Test::~CL64_Test()
{
}

// *************************************************************************
// *	  		Load_Test_Model:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Test::Load_Test_Model(int Model)
{
	auto& m_Model_Ent = App->CL_Model->Imported_Ogre_Ent;
	auto& m_Model_Node = App->CL_Model->Imported_Ogre_Node;

	App->CL_Model->Clear_Model();

	/*if (m_Model_Ent)
	{
		return;
	}*/

	// New_Room.mesh
	// Sinbad.mesh
	// Cube.mesh

	if (Model == 1)
	{
		m_Model_Ent = App->CL_Ogre->mSceneMgr->createEntity("TestMesh", "New_Room.mesh", "App_Resource_Group");
		strcpy(App->CL_File->Loaded_FileName, "New_Room.mesh");
	}

	if (Model == 2)
	{
		m_Model_Ent = App->CL_Ogre->mSceneMgr->createEntity("TestMesh", "Cube.mesh", "App_Resource_Group");
		strcpy(App->CL_File->Loaded_FileName, "Cube.mesh");
	}

	if (Model == 3)
	{
		m_Model_Ent = App->CL_Ogre->mSceneMgr->createEntity("TestMesh", "Sinbad.mesh", "App_Resource_Group");
		strcpy(App->CL_File->Loaded_FileName, "Sinbad.mesh");
	}

	App->CL_Top_ToolBar->Set_Loaded_Filename();

	m_Model_Node = App->CL_Ogre->mSceneMgr->getRootSceneNode()->createChildSceneNode();
	m_Model_Node->attachObject(m_Model_Ent);

	App->CL_Camera->Reset_Camera(0, 5, 35);
	App->CL_Gizmos->Reset_Grid();

	m_Model_Node->setPosition(0, 0, 0);
	m_Model_Node->setScale(1, 1, 1);
	m_Model_Node->setVisible(true);

	//m_Model_Ent->getSubEntity(1)->setVisible(false);
	
	App->CL_Model->Model_Type = Enums::Model_Type_Ogre3D;

	App->CL_Model->flag_Model_Loaded = true;

	App->CL_Camera->Reset_View_and_Zoom();

	App->CL_Mesh->Ogre_Convert_To_Mesh_Groups(m_Model_Ent);

	App->CL_Brush_Mgr->Create_Brush_Test();

	if (App->CL_Model->flag_Model_Loaded == true)
	{
		App->CL_View_Top_Left->Zoom_To_Model();
		App->CL_View_Top_Right->Zoom_To_Model();
		App->CL_View_Bottom_Left->Zoom_To_Model();
	}

	App->CL_Views_Com->Reset_Views_All(1);

}

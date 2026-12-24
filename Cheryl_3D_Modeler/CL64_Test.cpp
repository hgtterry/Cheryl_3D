#include "pch.h"
#include "CL64_App.h"
#include "CL64_Test.h"

CL64_Test::CL64_Test()
{
	Test_Ent = nullptr;
	Test_Node = nullptr;
}

CL64_Test::~CL64_Test()
{
}

// *************************************************************************
// *	  		Load_Test_Model:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Test::Load_Test_Model()
{
	if (Test_Ent)
	{
		return;
	}

	Test_Ent = App->CL_Ogre->mSceneMgr->createEntity("Crosshair", "Cube.mesh", "App_Resource_Group");
	Test_Node = App->CL_Ogre->mSceneMgr->getRootSceneNode()->createChildSceneNode();
	Test_Node->attachObject(Test_Ent);

	Test_Node->setPosition(0, 0, 0);
	Test_Node->setScale(0.3, 0.3, 0.3);
	Test_Node->setVisible(true);
}
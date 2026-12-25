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

	Imported_Ogre_Ent = nullptr;
	Imported_Ogre_Node = nullptr;
}

CL64_Model::~CL64_Model(void)
{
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
}

#include "pch.h"
#include "CL64_Model.h"

CL64_Model::CL64_Model(void)
{
	Model_Type = Enums::Model_Type_None;

	Imported_Ogre_Ent = nullptr;
	Imported_Ogre_Node = nullptr;
}

CL64_Model::~CL64_Model(void)
{
}

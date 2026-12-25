#pragma once
class CL64_Model
{
public:
	CL64_Model(void);
	~CL64_Model(void);

	int Model_Type;

	Ogre::Entity* Imported_Ogre_Ent;
	Ogre::SceneNode* Imported_Ogre_Node;

	void Reset_Model();
};


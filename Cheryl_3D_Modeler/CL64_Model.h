#pragma once
class CL64_Model
{
public:
	CL64_Model(void);
	~CL64_Model(void);

	int Model_Type;
	int TextureCount;
	int GroupCount;
	int VerticeCount;
	int FaceCount;

	Ogre::Entity* Imported_Ogre_Ent;
	Ogre::SceneNode* Imported_Ogre_Node;

	void Reset_Model();
	void Clear_Model();

	// Show Hide the Imported Ogre Model (Imported_Ogre_Ent)
	void Show_Model(bool Show); 

	bool Ogre_Model_Visible; //Is the Imported Ogre Model (Imported_Ogre_Ent) Visibile

};


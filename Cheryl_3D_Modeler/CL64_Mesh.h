/*
Copyright (c) 2024 - 2027 HGT_Software W.T.Flanigan H.C.Flanigan

Cheryl 3D Modeler

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
*/

#pragma once

#include "Base_Group.h"

class CL64_Mesh
{
public:
	CL64_Mesh(void);
	~CL64_Mesh(void);

	void Ogre_To_Mesh_Groups(Ogre::Entity* Ogre_Entity);
	void Create_Mesh_Group(int Index);
	void Mesh_Group_To_Ogre3D(bool Create);

	Base_Group* Mesh_Group[5000];

private:
	void Ogre_Convert_To_Mesh_Groups(Ogre::Entity* Ogre_Entity);
	void Ogre_Create_MeshGroups(Ogre::Entity* Ogre_Entity);

	void Ogre_Get_Mesh(Ogre::MeshPtr mesh,
		size_t& vertex_count, Ogre::Vector3*& vertices,
		size_t& index_count, unsigned long*& indices,
		int SubMesh, Ogre::int16*& BoneIndices);

	bool Ogre_Get_Texture_UV(Ogre::MeshPtr mesh, int SubMesh);
	bool Ogre_Get_Normals(Ogre::MeshPtr mesh, size_t& vertex_count, Ogre::Vector3*& Normals, int SubMesh);
	void Get_Data(int Index, int FaceIndex);
	void Set_World_Paths(void);
	void CreateMaterialFile();

	bool flag_Has_Shared_Vertices;

	bool Ogre_Face_Count;

	int NameIndex;
	int m_Total_Faces;

	Ogre::ManualObject* Export_Manual;
	Ogre::ManualObject* World_Manual;
	Ogre::SceneNode* World_Node;
	Ogre::Entity* World_Ent;

	Ogre::String World_Resource_Group;

	float nx;
	float ny;
	float nz;

	float u;
	float v;

	float x;
	float y;
	float z;

	//char mJustName[MAX_PATH];
	//char mFolder_Path[MAX_PATH];
	//char mSelected_Directory[MAX_PATH];
	//char mDirectory_Name[MAX_PATH];
	//char mExport_Path[MAX_PATH];
	//char mExport_PathAndFile_Mesh[MAX_PATH];
	//char mExport_PathAndFile_Material[MAX_PATH];

	char mWorld_Mesh_JustName[MAX_PATH];
	char mWorld_File_PathAndFile[MAX_PATH];
	char mWorld_File_Path[MAX_PATH];
	char mExport_Just_Name[MAX_PATH];
	char Material_PathAndFile[MAX_PATH];

	std::vector<Ogre::Vector2> MeshTextureCoords;
};


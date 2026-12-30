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

#include "pch.h"
#include "CL64_App.h"
#include "CL64_Assimp.h"

CL64_Assimp::CL64_Assimp(void)
{
	Options.SelectedPreset = 8 + 8388608 + 64 + aiProcess_PreTransformVertices;

	mTotalVertices = 0;
}

CL64_Assimp::~CL64_Assimp(void)
{
}

// *************************************************************************
// *				LoadFile:- Terry and Hazel Flanigan 2024	  	 	   *
// *************************************************************************
bool CL64_Assimp::LoadFile(const char* pFile)
{
	const aiScene* scene = aiImportFile(pFile, Options.SelectedPreset);

	if (!scene)
	{
		char buf[1024];
		strcpy(buf, aiGetErrorString());
		App->Say_Win(buf);
		return false;
	}
	else
	{
		App->Say_Win("Done");;
		GetBasicInfo(scene);

		Create_MeshGroups(scene);

		Get_Group_VertCount(scene);

		StoreMeshData(scene);

		App->CL_Ogre->Listener_OGL->flag_Render_Groups = true;
		LoadTextures();

		//App->CL_Model->Set_BondingBox_Model(); // Create

		///*if (Options.Model_Type == Enums::Model_Type_3ds)
		//{
		//	App->CL_Dimensions->Centre_Model_Mid_Assimp();
		//	App->CL_Dimensions->Rotate_Z_Assimp(90);
		//	App->CL_Dimensions->Centre_Model_Mid_Assimp();
		//}*/

	}

	///*aiString texture_file;
	//if (auto texture = scene->GetEmbeddedTexture(texture_file.C_Str()))
	//{
	//	App->Say(texture->mFilename.C_Str());
	//}
	//else
	//{

	//}*/

	//aiReleaseImport(scene);

	return 1;
}

// *************************************************************************
// *			GetBasicInfo:- Terry and Hazel Flanigan 2023	  	 	   *
// *************************************************************************
void CL64_Assimp::GetBasicInfo(const aiScene* pScene)
{

	bool test = pScene->HasMeshes();
	if (test == true)
	{
		App->CL_Model->GroupCount = pScene->mNumMeshes;
	}

	test = pScene->HasMaterials();
	if (test == true)
	{
		int Mat = 0;

		Mat = pScene->mNumMaterials;

		if (Mat > 0)
		{
			App->CL_Model->TextureCount = pScene->mNumMaterials;
		}
		else
		{
			App->CL_Model->TextureCount = -1;
		}
	}

	test = pScene->HasAnimations();
	if (test == true)
	{
		//App->CL_Model->MotionCount = pScene->mNumAnimations;
	}
}

// *************************************************************************
// *		Create_MeshGroups_ByIndex:- Terry and Hazel Flanigan 2024	   *
// *************************************************************************
void CL64_Assimp::Create_MeshGroups(const aiScene* pScene)
{
	int Count = 0;

	char GroupName[255];
	char MaterialName[255];
	char GroupNum[255];

	int mGroupCount = App->CL_Model->GroupCount;

	while (Count < mGroupCount)
	{
		aiMesh* mesh = pScene->mMeshes[Count];

		App->CL_Mesh->Create_Mesh_Group(Count);

		_itoa(Count, GroupNum, 10);
		strcpy(GroupName, "Group_");
		strcat(GroupName, GroupNum);
		strcpy(App->CL_Mesh->Mesh_Group[Count]->GroupName, GroupName);

		strcpy(MaterialName, "Material_");
		strcat(MaterialName, GroupNum);
		strcpy(App->CL_Mesh->Mesh_Group[Count]->MaterialName, MaterialName);

		////---------------

		App->CL_Mesh->Mesh_Group[Count]->GroupVertCount = 0;
		App->CL_Mesh->Mesh_Group[Count]->MaterialIndex = -1;

		App->CL_Mesh->Mesh_Group[Count]->MaterialIndex = Count;

		strcpy(App->CL_Mesh->Mesh_Group[Count]->Assimp_Text_FileName, "No_Texture");

		// Get Texture Path/Name
		//strcpy(App->CL_Mesh->Mesh_Group[Count]->Assimp_Texture_FolderPath, App->CL_File->Model_FolderPath); // Back Slash remains

		aiString texPath;
		aiMaterial* mtl = pScene->mMaterials[mesh->mMaterialIndex];

		strcpy(App->CL_Mesh->Mesh_Group[Count]->MaterialName, mtl->GetName().C_Str());

		if (AI_SUCCESS == mtl->GetTexture(aiTextureType_DIFFUSE, 0, &texPath))
		{
			//		App->Say(texPath.C_Str());
			strcpy(App->CL_Mesh->Mesh_Group[Count]->Assimp_Text_FileName, texPath.C_Str());
			strcpy(App->CL_Mesh->Mesh_Group[Count]->Equity_Text_FileName, texPath.C_Str());
		}
		else
		{
			//		App->Say(texPath.C_Str());
			strcpy(App->CL_Mesh->Mesh_Group[Count]->Assimp_Text_FileName, "No_Texture");
			App->CL_Mesh->Mesh_Group[Count]->MaterialIndex = -1;
		}

		Count++;
	}
}

// *************************************************************************
// *		Get_Group_VertCount:- Terry and Hazel Flanigan 2024		   	   *
// *************************************************************************
void CL64_Assimp::Get_Group_VertCount(const aiScene* pScene)
{
	int Count = 0;
	unsigned int t = 0;
	unsigned int i = 0;
	int VC = 0;
	int mTotalVertices = 0;
	int mTotalFaces = 0;

	int mGroupCount = App->CL_Model->GroupCount;

	while (Count < mGroupCount)
	{
		aiMesh* mesh = pScene->mMeshes[Count];

		VC = 0;
		t = 0;

		mTotalFaces = mTotalFaces + mesh->mNumFaces;

		App->CL_Mesh->Mesh_Group[Count]->GroupFaceCount = mesh->mNumFaces;

		while (t < mesh->mNumFaces)
		{
			aiFace* face = &mesh->mFaces[t];

			i = 0;
			while (i < face->mNumIndices)
			{
				VC++;
				i++;
			}

			t++;
		}

		App->CL_Mesh->Mesh_Group[Count]->vertex_Data.resize(VC);
		App->CL_Mesh->Mesh_Group[Count]->Normal_Data.resize(VC);
		App->CL_Mesh->Mesh_Group[Count]->MapCord_Data.resize(VC);
		App->CL_Mesh->Mesh_Group[Count]->Face_Data.resize(VC);

		mTotalVertices = mTotalVertices + mesh->mNumVertices;
		Count++;
	}

	App->CL_Model->VerticeCount = mTotalVertices;
	App->CL_Model->FaceCount = mTotalFaces;
}

// *************************************************************************
// *			StoreMeshData:- Terry and Hazel Flanigan 2024		   	   *
// *************************************************************************
void CL64_Assimp::StoreMeshData(const aiScene* pScene)
{
	int FaceNum = 0;
	int FaceIndexNum = 0;
	mTotalVertices = 0;
	int GroupCount = 0;
	unsigned int t = 0;
	unsigned int i = 0;
	int VC = 0;

	int mGroupCount = App->CL_Model->GroupCount;

	while (GroupCount < mGroupCount)
	{
		aiMesh* mesh = pScene->mMeshes[GroupCount];

		VC = 0;
		t = 0;

		App->CL_Mesh->Mesh_Group[GroupCount]->GroupFaceCount = mesh->mNumFaces;
		App->CL_Mesh->Mesh_Group[GroupCount]->FaceIndex_Data.resize(mesh->mNumFaces * 3);
		App->CL_Mesh->Mesh_Group[GroupCount]->Face_Data.resize(mesh->mNumFaces);

		while (t < mesh->mNumFaces)
		{
			aiFace* face = &mesh->mFaces[t];

			i = 0;
			while (i < face->mNumIndices) // Triangulated Each face has 3 Indices
			{
				int vertexIndex = face->mIndices[i];

				App->CL_Mesh->Mesh_Group[GroupCount]->vertex_Data[vertexIndex].x = mesh->mVertices[vertexIndex].x;
				App->CL_Mesh->Mesh_Group[GroupCount]->vertex_Data[vertexIndex].y = mesh->mVertices[vertexIndex].y;
				App->CL_Mesh->Mesh_Group[GroupCount]->vertex_Data[vertexIndex].z = mesh->mVertices[vertexIndex].z;


				if (mesh->HasNormals())
				{
					App->CL_Mesh->Mesh_Group[GroupCount]->Normal_Data[vertexIndex].x = mesh->mNormals[vertexIndex].x;
					App->CL_Mesh->Mesh_Group[GroupCount]->Normal_Data[vertexIndex].y = mesh->mNormals[vertexIndex].y;
					App->CL_Mesh->Mesh_Group[GroupCount]->Normal_Data[vertexIndex].z = mesh->mNormals[vertexIndex].z;
				}

				//		App->CL_Scene_Data->S_MeshMesh_Group[Count]->FaceIndices[VC] = FaceNum;

				if (mesh->HasTextureCoords(0))
				{
					App->CL_Mesh->Mesh_Group[GroupCount]->MapCord_Data[vertexIndex].u = mesh->mTextureCoords[0][vertexIndex].x;
					App->CL_Mesh->Mesh_Group[GroupCount]->MapCord_Data[vertexIndex].v = 1 - mesh->mTextureCoords[0][vertexIndex].y;
				}

				VC++;
				i++;
				FaceNum++;
			}

			App->CL_Mesh->Mesh_Group[GroupCount]->Face_Data[t].a = face->mIndices[0];
			App->CL_Mesh->Mesh_Group[GroupCount]->Face_Data[t].b = face->mIndices[1];
			App->CL_Mesh->Mesh_Group[GroupCount]->Face_Data[t].c = face->mIndices[2];

			App->CL_Mesh->Mesh_Group[GroupCount]->FaceIndex_Data[t].Index = FaceIndexNum;

			FaceIndexNum++;

			t++;
		}

		App->CL_Mesh->Mesh_Group[GroupCount]->GroupVertCount = mesh->mNumVertices;

		mTotalVertices = mTotalVertices + mesh->mNumVertices;
		GroupCount++;
	}
}

// *************************************************************************
// *			LoadTextures:- Terry and Hazel Flanigan 2024	 	 	   *
// *************************************************************************
void CL64_Assimp::LoadTextures()
{
	//App->CL_Textures->Load_Textures_Assimp();
}

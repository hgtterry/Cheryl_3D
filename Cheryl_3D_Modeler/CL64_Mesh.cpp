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
#include "CL64_Mesh.h"

CL64_Mesh::CL64_Mesh(void)
{
	flag_Has_Shared_Vertices = false;
}

CL64_Mesh::~CL64_Mesh(void)
{
}

// *************************************************************************
// *			Ogre_To_Mesh_Data:- Terry and Hazel Flanigan 2026	   	   *
// *************************************************************************
void CL64_Mesh::Ogre_To_Mesh_Data(Ogre::Entity* Ogre_Entity)
{
	Ogre_Convert_To_Mesh_Data(Ogre_Entity);

	//App->CL_Model->Set_BondingBox_Model();


	//Get_SkeletonInstance(Ogre_Entity);
	//Get_Ogre_Mesh_Data(Ogre_Entity);

	//App->CL_ImGui->flag_Show_Model_Data = 1;
	//App->CL_ImGui->flag_Show_Ogre_Data = 1;
}

// *************************************************************************
// *	Ogre_Convert_To_Mesh_Data:- Terry and Hazel Flanigan 2026	   	   *
// *************************************************************************
void CL64_Mesh::Ogre_Convert_To_Mesh_Data(Ogre::Entity* Ogre_Entity)
{
	flag_Has_Shared_Vertices = false;
	int SubMeshCount = Ogre_Entity->getNumSubEntities();

	// Check for shared vertices across submeshes
	for (int Count = 0; Count < SubMeshCount; ++Count)
	{
		if (Ogre_Entity->getSubEntity(Count)->getSubMesh()->useSharedVertices)
		{
			flag_Has_Shared_Vertices = true;
			//App->Say("Shared_Vertices");

			return;
		}
	}

	Ogre_Create_MeshGroups(Ogre_Entity);

	//if (!flag_Has_Shared_Vertices)
	//{
	//	size_t vertex_count = 0;
	//	size_t index_count = 0;

	//	Vector3* vertices = nullptr;
	//	Vector3* normals = nullptr;
	//	unsigned long* indices = nullptr;
	//	Ogre::int16* BoneIndices = nullptr; // Bone Index

	//	for (int Count = 0; Count < SubMeshCount; ++Count)
	//	{
	//		Ogre_Get_SubPose_MeshInstance(Ogre_Entity->getMesh(), vertex_count, vertices, index_count, indices, Count, BoneIndices);
	//		int mUVTest = Ogre_Get_SubPoseTextureUV(Ogre_Entity->getMesh(), Count);
	//		Ogre_Get_SubPoseNormals(Ogre_Entity->getMesh(), vertex_count, normals, Count);

	//		// Resize data structures for the current submesh
	//		auto& group = App->CL_Mesh->Group[Count];

	//		group->vertex_Data.resize(vertex_count);
	//		group->Normal_Data.resize(vertex_count);
	//		group->MapCord_Data.resize(vertex_count);
	//		group->Face_Data.resize(index_count);
	//		group->FaceIndex_Data.resize(index_count);
	//		group->BoneIndex_Data.resize(vertex_count);

	//		// Process Vertices
	//		for (size_t Vertloop = 0; Vertloop < vertex_count; ++Vertloop)
	//		{
	//			group->vertex_Data[Vertloop].x = vertices[Vertloop].x;
	//			group->vertex_Data[Vertloop].y = vertices[Vertloop].y;
	//			group->vertex_Data[Vertloop].z = vertices[Vertloop].z;

	//			group->BoneIndex_Data[Vertloop].Index = BoneIndices[Vertloop];

	//			if (mUVTest)
	//			{
	//				group->MapCord_Data[Vertloop].u = MeshTextureCoords[Vertloop].x;
	//				group->MapCord_Data[Vertloop].v = 1 - MeshTextureCoords[Vertloop].y;
	//			}

	//			group->Normal_Data[Vertloop].x = normals[Vertloop].x;
	//			group->Normal_Data[Vertloop].y = normals[Vertloop].y;
	//			group->Normal_Data[Vertloop].z = normals[Vertloop].z;
	//		}

	//		// Process Faces
	//		for (size_t Faceloop = 0, FaceIndexNum = 0; Faceloop < index_count; Faceloop += 3, ++FaceIndexNum)
	//		{
	//			group->Face_Data[FaceIndexNum].a = indices[Faceloop];
	//			group->Face_Data[FaceIndexNum].b = indices[Faceloop + 1];
	//			group->Face_Data[FaceIndexNum].c = indices[Faceloop + 2];
	//			group->FaceIndex_Data[FaceIndexNum].Index = FaceIndexNum;
	//		}

	//		group->GroupFaceCount = index_count / 3; // Assuming each face consists of 3 indices
	//		group->GroupVertCount = vertex_count;
	//		group->IndicesCount = vertex_count;

	//		App->CL_Model->VerticeCount += vertex_count;
	//		App->CL_Model->FaceCount += group->GroupFaceCount;

	//		//GetBoneAssignment(Ogre_Entity->getMesh(), Count, 0);
	//	}
	//}
}

// *************************************************************************
// *		Ogre_Create_MeshGroups:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Mesh::Ogre_Create_MeshGroups(Ogre::Entity* Ogre_Entity)
{
	//const int SubMeshCount = Ogre_Entity->getNumSubEntities();

	//for (int Count = 0; Count < SubMeshCount; ++Count)
	//{
	//	App->CL_Scene->Create_Mesh_Group(Count); // Create new Mesh Group
	//	auto& meshGroup = App->CL_Mesh->Group[Count];

	//	// Initialize mesh group properties
	//	meshGroup->GroupVertCount = 0;
	//	meshGroup->MaterialIndex = -1;
	//	strcpy(meshGroup->Assimp_Text_FileName, "No_Texture");

	//	// Construct group name
	//	snprintf(meshGroup->GroupName, sizeof(meshGroup->GroupName), "Group_%d", Count);

	//	// Retrieve subMesh and set material name
	//	const Ogre::SubMesh* subMesh = Ogre_Entity->getSubEntity(Count)->getSubMesh();
	//	strcpy(meshGroup->MaterialName, subMesh->getMaterialName().c_str());

	//	// Set vertex and indices count if shared vertices flag is false
	//	if (flag_Has_Shared_Vertices == false)
	//	{
	//		meshGroup->GroupVertCount = subMesh->vertexData->vertexCount;
	//		meshGroup->IndicesCount = subMesh->vertexData->vertexCount;
	//	}
	//}

	//// Update texture and group counts
	//App->CL_Model->TextureCount = SubMeshCount;
	//App->CL_Model->GroupCount = SubMeshCount;
}

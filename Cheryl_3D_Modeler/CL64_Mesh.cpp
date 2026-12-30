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

	int Count = 0;
	while (Count < 4999)
	{
		Mesh_Group[Count] = nullptr;
		Count++;
	}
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

	if (!flag_Has_Shared_Vertices)
	{
		size_t vertex_count = 0;
		size_t index_count = 0;

		Vector3* vertices = nullptr;
		Vector3* normals = nullptr;
		unsigned long* indices = nullptr;
		Ogre::int16* BoneIndices = nullptr; // Bone Index

		for (int Count = 0; Count < SubMeshCount; ++Count)
		{
			Ogre_Get_Mesh(Ogre_Entity->getMesh(), vertex_count, vertices, index_count, 
				indices, Count, BoneIndices);
			
			int mUVTest = Ogre_Get_Texture_UV(Ogre_Entity->getMesh(), Count);

			Ogre_Get_Normals(Ogre_Entity->getMesh(), vertex_count, normals, Count);

			// Resize data structures for the current submesh
			auto& group = App->CL_Mesh->Mesh_Group[Count];

			group->vertex_Data.resize(vertex_count);
			group->Normal_Data.resize(vertex_count);
			group->MapCord_Data.resize(vertex_count);
			group->Face_Data.resize(index_count);
			group->FaceIndex_Data.resize(index_count);
			group->BoneIndex_Data.resize(vertex_count);

			// Process Vertices
			for (size_t Vertloop = 0; Vertloop < vertex_count; ++Vertloop)
			{
				group->vertex_Data[Vertloop].x = vertices[Vertloop].x;
				group->vertex_Data[Vertloop].y = vertices[Vertloop].y;
				group->vertex_Data[Vertloop].z = vertices[Vertloop].z;

				group->BoneIndex_Data[Vertloop].Index = BoneIndices[Vertloop];

				if (mUVTest)
				{
					group->MapCord_Data[Vertloop].u = MeshTextureCoords[Vertloop].x;
					group->MapCord_Data[Vertloop].v = 1 - MeshTextureCoords[Vertloop].y;
				}

				group->Normal_Data[Vertloop].x = normals[Vertloop].x;
				group->Normal_Data[Vertloop].y = normals[Vertloop].y;
				group->Normal_Data[Vertloop].z = normals[Vertloop].z;
			}

			// Process Faces
			for (size_t Faceloop = 0, FaceIndexNum = 0; Faceloop < index_count; Faceloop += 3, ++FaceIndexNum)
			{
				group->Face_Data[FaceIndexNum].a = indices[Faceloop];
				group->Face_Data[FaceIndexNum].b = indices[Faceloop + 1];
				group->Face_Data[FaceIndexNum].c = indices[Faceloop + 2];
				group->FaceIndex_Data[FaceIndexNum].Index = FaceIndexNum;
			}

			group->GroupFaceCount = index_count / 3; // Assuming each face consists of 3 indices
			group->GroupVertCount = vertex_count;
			group->IndicesCount = vertex_count;

			App->CL_Model->VerticeCount += vertex_count;
			App->CL_Model->FaceCount += group->GroupFaceCount;

			//GetBoneAssignment(Ogre_Entity->getMesh(), Count, 0);
		}
	}
}

// *************************************************************************
// *			 Ogre_Get_Mesh:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
void CL64_Mesh::Ogre_Get_Mesh(Ogre::MeshPtr mesh,
	size_t& vertex_count, Ogre::Vector3*& vertices,
	size_t& index_count, unsigned long*& indices,
	int SubMesh, Ogre::int16*& BoneIndices)
{
	//#pragma warning(disable : 4996) // Nightmare why

	bool added_shared = false;
	size_t current_offset = 0;
	size_t shared_offset = 0;
	size_t next_offset = 0;
	size_t index_offset = 0;


	const Vector3& position = Vector3::ZERO;
	const Quaternion& orient = Quaternion::IDENTITY;
	const Vector3& scale = Vector3::UNIT_SCALE;

	vertex_count = index_count = 0;
	Ogre::SubMesh* submesh = mesh->getSubMesh(SubMesh);

	vertex_count = submesh->vertexData->vertexCount;
	Ogre::SubMesh::VertexBoneAssignmentList plist = submesh->getBoneAssignments();

	index_count = submesh->indexData->indexCount;

	// Allocate space for the vertices and indices
	vertices = new Ogre::Vector3[vertex_count];
	BoneIndices = new Ogre::int16[vertex_count]; // Create Space for Bone Indexs 
	indices = new unsigned long[index_count];

	//-------------------- Get Data
	Ogre::VertexData* vertex_data = submesh->useSharedVertices ? mesh->sharedVertexData : submesh->vertexData;

	if ((!submesh->useSharedVertices) || (submesh->useSharedVertices && !added_shared))
	{
		if (submesh->useSharedVertices)
		{
			added_shared = true;
			shared_offset = current_offset;
		}

		const Ogre::VertexElement* posElem =
			vertex_data->vertexDeclaration->findElementBySemantic(Ogre::VES_POSITION);

		Ogre::HardwareVertexBufferSharedPtr vbuf =
			vertex_data->vertexBufferBinding->getBuffer(posElem->getSource());

		unsigned char* vertex =
			static_cast<unsigned char*>(vbuf->lock(Ogre::HardwareBuffer::HBL_READ_ONLY));

		float* pReal;

		if (mesh->hasSkeleton() == 1)
		{
#pragma warning(disable : 4996) // Nightmare why

			Ogre::SubMesh::BoneAssignmentIterator itor = submesh->getBoneAssignmentIterator();

			for (size_t j = 0; j < vertex_data->vertexCount; ++j, vertex += vbuf->getVertexSize())
			{
				Ogre::VertexBoneAssignment bb = itor.getNext();
				posElem->baseVertexPointerToElement(vertex, &pReal);
				Ogre::Vector3 pt(pReal[0], pReal[1], pReal[2]);
				vertices[current_offset + j] = (orient * (pt * scale)) + position;
				BoneIndices[j] = bb.boneIndex;
			}
		}
		else
		{
			for (size_t j = 0; j < vertex_data->vertexCount; ++j, vertex += vbuf->getVertexSize())
			{
				posElem->baseVertexPointerToElement(vertex, &pReal);
				Ogre::Vector3 pt(pReal[0], pReal[1], pReal[2]);
				vertices[current_offset + j] = (orient * (pt * scale)) + position;
			}
		}

		vbuf->unlock();
		next_offset += vertex_data->vertexCount;
	}

	Ogre::IndexData* index_data = submesh->indexData;
	size_t numTris = index_data->indexCount / 3;
	Ogre::HardwareIndexBufferSharedPtr ibuf = index_data->indexBuffer;

	bool use32bitindexes = (ibuf->getType() == Ogre::HardwareIndexBuffer::IT_32BIT);

	unsigned long* pLong = static_cast<unsigned long*>(ibuf->lock(Ogre::HardwareBuffer::HBL_READ_ONLY));
	unsigned short* pShort = reinterpret_cast<unsigned short*>(pLong);

	size_t offset = (submesh->useSharedVertices) ? shared_offset : current_offset;

	if (use32bitindexes)
	{
		for (size_t k = 0; k < numTris * 3; ++k)
		{
			indices[index_offset++] = pLong[k] + static_cast<unsigned long>(offset);
		}
	}
	else
	{
		for (size_t k = 0; k < numTris * 3; ++k)
		{
			indices[index_offset++] = static_cast<unsigned long>(pShort[k]) +
				static_cast<unsigned long>(offset);
		}
	}

	ibuf->unlock();
	current_offset = next_offset;
}

// *************************************************************************
// *		Get_SubPoseTextureUV:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
bool CL64_Mesh::Ogre_Get_Texture_UV(Ogre::MeshPtr mesh, int SubMesh)
{
	Ogre::SubMesh* submesh = mesh->getSubMesh(SubMesh);
	int m_iCoordSet = 0;

	//// Get vertex UV coordinates
	//std::vector<Vector2> MeshTextureCoords;
	{
		Ogre::VertexData* vertex_data = submesh->useSharedVertices ? mesh->sharedVertexData : submesh->vertexData;
		// Get last set of texture coordinates
		int i = 0;
		const VertexElement* texcoordElem;
		const VertexElement* pCurrentElement = NULL;
		do
		{
			texcoordElem = pCurrentElement;
			pCurrentElement = vertex_data->vertexDeclaration->findElementBySemantic(Ogre::VES_TEXTURE_COORDINATES, i++);
		} while (pCurrentElement);
		m_iCoordSet = i - 2;
		if (!texcoordElem)
		{
			//App->Say("no TextCords");
			return false;
		}
		HardwareVertexBufferSharedPtr vbuf = vertex_data->vertexBufferBinding->getBuffer(texcoordElem->getSource());
		unsigned char* vertex = static_cast<unsigned char*>(vbuf->lock(Ogre::HardwareBuffer::HBL_READ_ONLY));

		float* pReal;

		MeshTextureCoords.resize(vertex_data->vertexCount);

		for (size_t j = 0; j < vertex_data->vertexCount; ++j, vertex += vbuf->getVertexSize())
		{
			texcoordElem->baseVertexPointerToElement(vertex, &pReal);
			MeshTextureCoords[j] = Vector2(pReal[0], pReal[1]);
		}

		vbuf->unlock();
	}

	return true;
}

// *************************************************************************
// *				Get_Normals:- Terry and Hazel Flanigan 2026			   *
// *************************************************************************
bool CL64_Mesh::Ogre_Get_Normals(Ogre::MeshPtr mesh, size_t& vertex_count, Ogre::Vector3*& Normals, int SubMesh)
{

	bool added_shared = false;
	size_t current_offset = 0;
	size_t shared_offset = 0;
	size_t next_offset = 0;
	size_t index_offset = 0;

	const Vector3& position = Vector3::ZERO;
	const Quaternion& orient = Quaternion::IDENTITY;
	const Vector3& scale = Vector3::UNIT_SCALE;

	vertex_count = 0;

	Ogre::SubMesh* submesh = mesh->getSubMesh(SubMesh);

	vertex_count = submesh->vertexData->vertexCount;

	Normals = new Ogre::Vector3[vertex_count];

	//-------------------- Get Data
	Ogre::VertexData* vertex_data = submesh->useSharedVertices ? mesh->sharedVertexData : submesh->vertexData;

	if ((!submesh->useSharedVertices) || (submesh->useSharedVertices && !added_shared))
	{
		if (submesh->useSharedVertices)
		{
			added_shared = true;
			shared_offset = current_offset;
		}

		const Ogre::VertexElement* posElem =
			vertex_data->vertexDeclaration->findElementBySemantic(Ogre::VES_NORMAL);

		Ogre::HardwareVertexBufferSharedPtr vbuf =
			vertex_data->vertexBufferBinding->getBuffer(posElem->getSource());

		unsigned char* vertex =
			static_cast<unsigned char*>(vbuf->lock(Ogre::HardwareBuffer::HBL_READ_ONLY));

		float* pReal;

		for (size_t j = 0; j < vertex_data->vertexCount; ++j, vertex += vbuf->getVertexSize())
		{
			posElem->baseVertexPointerToElement(vertex, &pReal);
			Ogre::Vector3 pt(pReal[0], pReal[1], pReal[2]);
			Normals[current_offset + j] = (orient * (pt * scale)) + position;
		}

		vbuf->unlock();
	}
	return 1;
}

// *************************************************************************
// *		Ogre_Create_MeshGroups:- Terry and Hazel Flanigan 2026		   *
// *************************************************************************
void CL64_Mesh::Ogre_Create_MeshGroups(Ogre::Entity* Ogre_Entity)
{
	const int SubMeshCount = Ogre_Entity->getNumSubEntities();

	for (int Count = 0; Count < SubMeshCount; ++Count)
	{
		Create_Mesh_Group(Count); // Create new Mesh Group
		auto& meshGroup = Mesh_Group[Count];

		// Initialize mesh group properties
		meshGroup->GroupVertCount = 0;
		meshGroup->MaterialIndex = -1;
		strcpy(meshGroup->Assimp_Text_FileName, "No_Texture");

		// Construct group name
		snprintf(meshGroup->GroupName, sizeof(meshGroup->GroupName), "Group_%d", Count);

		// Retrieve subMesh and set material name
		const Ogre::SubMesh* subMesh = Ogre_Entity->getSubEntity(Count)->getSubMesh();
		strcpy(meshGroup->MaterialName, subMesh->getMaterialName().c_str());

		// Set vertex and indices count if shared vertices flag is false
		if (flag_Has_Shared_Vertices == false)
		{
			meshGroup->GroupVertCount = subMesh->vertexData->vertexCount;
			meshGroup->IndicesCount = subMesh->vertexData->vertexCount;
		}
	}

	// Update texture and group counts
	App->CL_Model->TextureCount = SubMeshCount;
	App->CL_Model->GroupCount = SubMeshCount;
}

// *************************************************************************
// *		Create_Mesh_Group:- Terry and Hazel Flanigan 2026		  	   *
// *************************************************************************
void CL64_Mesh::Create_Mesh_Group(int Index)
{
	if (Mesh_Group[Index] != nullptr)
	{
		delete Mesh_Group[Index];
		Mesh_Group[Index] = nullptr;
	}

	Mesh_Group[Index] = new Base_Group();
}


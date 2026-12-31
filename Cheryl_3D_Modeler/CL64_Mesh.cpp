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
	World_Node = nullptr;
	World_Ent = nullptr;
	Export_Manual = nullptr;
	World_Manual = nullptr;

	flag_Has_Shared_Vertices = false;

	Ogre_Face_Count = 0;
	NameIndex = 0;
	m_Total_Faces = 0;

	World_Resource_Group = "World_Resource_Group";

	x, y, z = 0;
	nx, ny, nz = 0;
	u, v = 0;

	//mJustName[0] = 0;
	//mFolder_Path[0] = 0;
	//mSelected_Directory[0] = 0;
	//mDirectory_Name[0] = 0;
	//mExport_Path[0] = 0;
	//mExport_PathAndFile_Mesh[0] = 0;
	//mExport_PathAndFile_Material[0] = 0;

	mWorld_Mesh_JustName[0] = 0;
	mWorld_File_PathAndFile[0] = 0;
	mWorld_File_Path[0] = 0;
	mExport_Just_Name[0] = 0;
	Material_PathAndFile[0] = 0;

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
void CL64_Mesh::Ogre_To_Mesh_Groups(Ogre::Entity* Ogre_Entity)
{
	Ogre_Convert_To_Mesh_Groups(Ogre_Entity);

	//App->CL_Model->Set_BondingBox_Model();


	//Get_SkeletonInstance(Ogre_Entity);
	//Get_Ogre_Mesh_Data(Ogre_Entity);

	//App->CL_ImGui->flag_Show_Model_Data = 1;
	//App->CL_ImGui->flag_Show_Ogre_Data = 1;
}

// *************************************************************************
// *	Ogre_Convert_To_Mesh_Groups:- Terry and Hazel Flanigan 2026	   	   *
// *************************************************************************
void CL64_Mesh::Ogre_Convert_To_Mesh_Groups(Ogre::Entity* Ogre_Entity)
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

// *************************************************************************
// *	  		Mesh_Group_To_Ogre3D:- Terry and Hazel Flanigan 2026	   *
// *************************************************************************
void CL64_Mesh::Mesh_Group_To_Ogre3D(bool Create)
{
	Ogre_Face_Count = 0;

	Ogre::Quaternion Saved_Rotation(Ogre::Quaternion::IDENTITY);

	if (World_Ent)
	{
		Saved_Rotation = World_Node->getOrientation();
		App->CL_Ogre->mSceneMgr->destroyEntity(World_Ent);
		World_Ent = nullptr;
	}

	if (Ogre::ResourceGroupManager::getSingleton().resourceGroupExists(World_Resource_Group))
	{
		Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup(World_Resource_Group);
	}

	Ogre::ResourceGroupManager::getSingleton().createResourceGroup(World_Resource_Group);
	Ogre::ResourceGroupManager::getSingleton().initialiseResourceGroup(World_Resource_Group);

	Set_World_Paths();

	CreateMaterialFile();

	if (Create == 1)
	{
		World_Manual = App->CL_Ogre->mSceneMgr->createManualObject("OgreManual2");
		World_Manual->setRenderQueueGroup(2);
	}

	int A = 0;
	int B = 0;
	int C = 0;

	World_Manual->setDynamic(false);
	World_Manual->setCastShadows(false);

	World_Manual->estimateVertexCount(App->CL_Model->VerticeCount);
	World_Manual->estimateIndexCount(App->CL_Model->FaceCount);

	char MaterialNumber[255];
	char MatName[255];

	int GroupCountTotal = App->CL_Model->GroupCount;
	int Count = 0;
	int FaceCount = 0;
	int FaceIndex = 0;
	m_Total_Faces = 0;

	if (App->CL_Model->GroupCount == 0)
	{
		App->Say("No Groups");
		return;
	}

	while (Count < GroupCountTotal)
	{
		_itoa(Count, MaterialNumber, 10);
		strcpy(MatName, mWorld_Mesh_JustName);
		strcat(MatName, "_Material_");
		strcat(MatName, MaterialNumber);

		World_Manual->begin(MatName, Ogre::RenderOperation::OT_TRIANGLE_LIST, World_Resource_Group);

		FaceCount = 0;
		FaceIndex = 0;

		m_Total_Faces = m_Total_Faces + App->CL_Mesh->Mesh_Group[Count]->GroupFaceCount;

		if (App->CL_Mesh->Mesh_Group[Count]->GroupFaceCount == 0)
		{
			//App->Say("No Faces"); hgtterry Debug
		}

		while (FaceCount < App->CL_Mesh->Mesh_Group[Count]->GroupFaceCount)
		{
			A = App->CL_Mesh->Mesh_Group[Count]->Face_Data[FaceCount].a;
			B = App->CL_Mesh->Mesh_Group[Count]->Face_Data[FaceCount].b;
			C = App->CL_Mesh->Mesh_Group[Count]->Face_Data[FaceCount].c;

			// --------------------------------------------------

			Get_Data(Count, A);

			World_Manual->position(Ogre::Vector3(x, y, z));
			World_Manual->textureCoord(Ogre::Vector2(u, 1 - v));
			World_Manual->normal(Ogre::Vector3(nx, ny, nz));
			World_Manual->index(FaceIndex);
			FaceIndex++;

			Get_Data(Count, B);

			World_Manual->position(Ogre::Vector3(x, y, z));
			World_Manual->textureCoord(Ogre::Vector2(u, 1 - v));
			World_Manual->normal(Ogre::Vector3(nx, ny, nz));
			World_Manual->index(FaceIndex);
			FaceIndex++;

			Get_Data(Count, C);

			World_Manual->position(Ogre::Vector3(x, y, z));
			World_Manual->textureCoord(Ogre::Vector2(u, 1 - v));
			World_Manual->normal(Ogre::Vector3(nx, ny, nz));
			World_Manual->index(FaceIndex);

			FaceIndex++;
			FaceCount++;
		}

		World_Manual->end();

		Count++;
	}

	Ogre_Face_Count = m_Total_Faces;

	if (World_Manual->getNumSections() == 0)
	{
		App->Say("Can not create Ogre Sections");
		App->CL_Ogre->mSceneMgr->destroyManualObject(World_Manual);
		return;
	}


	Ogre::MeshPtr mesh = World_Manual->convertToMesh("TestMesh", World_Resource_Group);

	mesh->setAutoBuildEdgeLists(true);
	mesh->buildEdgeList();

	App->CL_Ogre->mSceneMgr->destroyManualObject(World_Manual);

	Ogre::MeshSerializer* ms = new Ogre::MeshSerializer();
	ms->exportMesh(mesh.get(), mWorld_File_PathAndFile);
	delete(ms);

	char OutputFolder[MAX_PATH];
	strcpy(OutputFolder, mWorld_File_Path);
	strcat(OutputFolder, "\\");

	char Name[MAX_PATH];
	strcpy(Name, mWorld_Mesh_JustName);
	strcat(Name, ".mesh");

	char BufPath[MAX_PATH];
	strcpy(BufPath, App->CL_File->Model_FolderPath);

	Debug
	//strcat(BufPath, "\\Data\\Room_Builder\\Default.zip");

	if (World_Ent)
	{
		World_Node->detachAllObjects();

		App->CL_Ogre->mSceneMgr->destroySceneNode(World_Node);
		App->CL_Ogre->mSceneMgr->destroyEntity(World_Ent);

		World_Node = NULL;
		World_Ent = NULL;

		Ogre::ResourceGroupManager::getSingleton().destroyResourceGroup(World_Resource_Group);
		Ogre::ResourceGroupManager::getSingleton().createResourceGroup(World_Resource_Group);

		Ogre::ResourceGroupManager::getSingleton().addResourceLocation(BufPath, "FileSystem", World_Resource_Group);
		Ogre::ResourceGroupManager::getSingleton().addResourceLocation(mWorld_File_Path, "FileSystem", World_Resource_Group);

		Ogre::ResourceGroupManager::getSingleton().addResourceLocation(BufPath, "Zip", World_Resource_Group);

		Ogre::ResourceGroupManager::getSingleton().clearResourceGroup(World_Resource_Group);
		Ogre::ResourceGroupManager::getSingleton().initialiseResourceGroup(World_Resource_Group);

	}
	else
	{
		Ogre::ResourceGroupManager::getSingleton().addResourceLocation(BufPath, "FileSystem", World_Resource_Group);
		Ogre::ResourceGroupManager::getSingleton().addResourceLocation(mWorld_File_Path, "FileSystem", World_Resource_Group);
		Ogre::ResourceGroupManager::getSingleton().addResourceLocation(BufPath, "Zip", World_Resource_Group);
	}

	Debug
	World_Ent = App->CL_Ogre->mSceneMgr->createEntity(Name);
	World_Node = App->CL_Ogre->mSceneMgr->getRootSceneNode()->createChildSceneNode();

	World_Node->attachObject(World_Ent);

	World_Node->setPosition(0, 0, 0);
	World_Node->setVisible(true);
	World_Node->setScale(1, 1, 1);
	World_Node->setOrientation(Saved_Rotation);

	//App->CL_Ogre->OGL_Listener->RX = 0;
	//App->CL_Ogre->OGL_Listener->RZ = 0;

	remove(mWorld_File_PathAndFile);
	remove(Material_PathAndFile);

	//Get_Timer
}

// *************************************************************************
// *		Set_World_Paths:- Terry and Hazel Flanigan 2026			 	   *
// *************************************************************************
void CL64_Mesh::Set_World_Paths(void)
{
	char Num[100];
	_itoa(NameIndex, Num, 10);

	strcpy(mWorld_Mesh_JustName, "World");
	strcat(mWorld_Mesh_JustName, Num);

	strcpy(mWorld_File_PathAndFile, App->App_Directory_FullPath);
	strcat(mWorld_File_PathAndFile, "\\");
	strcat(mWorld_File_PathAndFile, "Media");
	strcat(mWorld_File_PathAndFile, "\\");
	strcat(mWorld_File_PathAndFile, "World_Test");

	strcpy(mWorld_File_Path, mWorld_File_PathAndFile);

	strcat(mWorld_File_PathAndFile, "\\");
	strcat(mWorld_File_PathAndFile, mWorld_Mesh_JustName);
	strcat(mWorld_File_PathAndFile, ".mesh");

	strcpy(mExport_Just_Name, mWorld_Mesh_JustName);

	NameIndex++;

	x, y, z = 0;
	nx, ny, nz = 0;
	u, v = 0;
}

// *************************************************************************
// *		CreateMaterialFile:- Terry and Hazel Flanigan 2025		   	   *
// *************************************************************************
void CL64_Mesh::CreateMaterialFile()
{
	Material_PathAndFile[0] = 0;

	strcpy(Material_PathAndFile, mWorld_File_Path);
	strcat(Material_PathAndFile, "\\");
	strcat(Material_PathAndFile, mWorld_Mesh_JustName);
	strcat(Material_PathAndFile, ".material");

	char MatName[255];
	char File[255];
	char MaterialNumber[255];

	Ogre::String OMatFileName = Material_PathAndFile;
	Ogre::String OFile;
	Ogre::String OMatName;

	int numMaterials = App->CL_Model->GroupCount;

	Ogre::MaterialManager& matMgrSgl = Ogre::MaterialManager::getSingleton();

	Ogre::MaterialSerializer matSer;

	for (int i = 0; i < numMaterials; ++i)
	{
		_itoa(i, MaterialNumber, 10);
		strcpy(MatName, mExport_Just_Name);
		strcat(MatName, "_Material_");
		strcat(MatName, MaterialNumber);

		strcpy(File, App->CL_Mesh->Mesh_Group[i]->Assimp_Text_FileName);
		//App->Say_Win(File);

		OMatName = MatName;
		OFile = File;

		Ogre::MaterialPtr ogremat = matMgrSgl.create(OMatName, World_Resource_Group);


		if (0 < strlen(File))
		{
			ogremat->getTechnique(0)->getPass(0)->createTextureUnitState(File);

			if (App->CL_Mesh->Mesh_Group[i]->Has_Alpha == 1)
			{
				ogremat->getTechnique(0)->getPass(0)->setAlphaRejectSettings(Ogre::CMPF_GREATER, 128);
			}
		}

		matSer.queueForExport(ogremat);
	}

	matSer.exportQueued(OMatFileName);
}

// *************************************************************************
// *			Get_Data:- Terry and Hazel Flanigan 2026  			   	   *
// *************************************************************************
void CL64_Mesh::Get_Data(int Index, int FaceIndex)
{
	x = App->CL_Mesh->Mesh_Group[Index]->vertex_Data[FaceIndex].x;
	y = App->CL_Mesh->Mesh_Group[Index]->vertex_Data[FaceIndex].y;
	z = App->CL_Mesh->Mesh_Group[Index]->vertex_Data[FaceIndex].z;

	u = App->CL_Mesh->Mesh_Group[Index]->MapCord_Data[FaceIndex].u;
	v = App->CL_Mesh->Mesh_Group[Index]->MapCord_Data[FaceIndex].v;

	nx = App->CL_Mesh->Mesh_Group[Index]->Normal_Data[FaceIndex].x;
	ny = App->CL_Mesh->Mesh_Group[Index]->Normal_Data[FaceIndex].y;
	nz = App->CL_Mesh->Mesh_Group[Index]->Normal_Data[FaceIndex].z;
}


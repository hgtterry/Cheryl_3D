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
		//GetBasicInfo(scene);

		//Create_MeshGroups(scene);

		//Get_Group_VertCount(scene);

		//StoreMeshData(scene);

		//LoadTextures();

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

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

#include "cimport.h"
//#include "Importer.hpp"
#include "PostProcess.h"
#include "Scene.h"
#include "DefaultLogger.hpp"
#include "LogStream.hpp"
#include "matrix4x4.h"

#pragma once

struct Assimp_Options
{
	long int SelectedPreset;	// Switchs 
	int Model_Type;
};

class CL64_Assimp
{
public:
	CL64_Assimp(void);
	~CL64_Assimp(void);

	bool LoadFile(const char* pFile);
	int mTotalVertices;			// Total Vertice Count of Model
	Assimp_Options Options;

private:
	void GetBasicInfo(const aiScene* pScene);
	void Create_MeshGroups(const aiScene* pScene);
	void Get_Group_VertCount(const aiScene* pScene);
	void StoreMeshData(const aiScene* pScene);
	void LoadTextures();

};


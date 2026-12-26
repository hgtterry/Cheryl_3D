/*
Copyright (c) 2024 - 2025 TMH_Software W.T.Flanigan M.Habib H.C.Flanigan

TMH_SceneBuilder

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
#include "structs.h"
#include "CX_FaceList.h"


CX_FaceList::CX_FaceList(void)
{
}

CX_FaceList::~CX_FaceList(void)
{
}

// *************************************************************************
// *				Ram_Allocate:- Terry Mo and Hazel 2026				   *
// *************************************************************************
void* CX_FaceList::Ram_Allocate(size_t size, const char* Description)
{
	// Allocate memory of the specified size
	void* p = malloc(size);

	// Check if memory allocation was successful
	if (p != nullptr)
	{
		//if (flag_3D_Started == true)
		//{
		//	char buff[MAX_PATH];
		//	sprintf(buff, "Allocated %zu bytes   %s", size, Description);
		//	// Log the size of the allocated memory
		//	App->CL_Ogre->Log_Message_To_File((LPSTR)buff);
		//}

		return p; // Return the allocated memory pointer
	}

	// Return nullptr if allocation failed
	return nullptr;
}

// *************************************************************************
// *				Ram_Free:- Terry Mo and Hazel 2026				 	   *
// *************************************************************************
void CX_FaceList::Ram_Free(void* ptr)
{
	/*if (ptr == NULL)
	{
		return;
	}

	free(ptr);*/
}

// *************************************************************************
// *							FaceList_Create						 	   *
// *************************************************************************
FaceList* CX_FaceList::FaceList_Create(int NumFaces)
{
	FaceList* pList;

	// allocate the structure
	pList = (FaceList*)Ram_Allocate(sizeof(FaceList), "FaceList_Create");
	if (pList != NULL)
	{
		pList->NumFaces = 0;
		pList->Limit = NumFaces;
		// allocate space for NumFaces pointers
		pList->Faces = (struct FaceTag**)Ram_Allocate(NumFaces * sizeof(Face*), "Create Faces");
		if (pList->Faces != NULL)
		{
			int i;
			// set the pointers to NULL
			for (i = 0; i < pList->Limit; i++)
			{
				pList->Faces[i] = NULL;
			}
		}
		pList->Dirty = true;
	}

	return pList;
}

// *************************************************************************
// *						FaceList_AddFace						 	   *
// *************************************************************************
void CX_FaceList::FaceList_AddFace(FaceList* pList, Face* pFace)
{
	pList->Faces[pList->NumFaces] = pFace;
	++(pList->NumFaces);
	pList->Dirty = true;
}

#include "CX_Face.h"
// *************************************************************************
// *						FaceList_GetBounds						 	   *
// *************************************************************************
void CX_FaceList::FaceList_GetBounds(const FaceList* pList, Box3d* pBounds)
{
	auto p_Face = CX_Face();
	auto p_Box = CX_Box();

	int i;

	if (pList->Dirty)
	{
		Box3d	Bounds;

		p_Face.Face_GetBounds(pList->Faces[0], &Bounds);

		for (i = 1; i < pList->NumFaces; i++)
		{
			Box3d FaceBounds;

			p_Face.Face_GetBounds(pList->Faces[i], &FaceBounds);
			p_Box.Box3d_Union(&Bounds, &FaceBounds, &Bounds);
		}


		((FaceList*)pList)->Bounds = Bounds;
		((FaceList*)pList)->Dirty = false;
	}

	*pBounds = pList->Bounds;
}


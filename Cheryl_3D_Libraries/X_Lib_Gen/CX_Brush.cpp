#include "pch.h"
#include "structs.h"
#include "CX_Brush.h"

CX_Brush::CX_Brush(void)
{
}

CX_Brush::~CX_Brush(void)
{
}

// *************************************************************************
// *				Ram_Allocate:- Terry Mo and Hazel 2026				   *
// *************************************************************************
void* CX_Brush::Ram_Allocate(size_t size, const char* Description)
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
void CX_Brush::Ram_Free(void* ptr)
{
	/*if (ptr == NULL)
	{
		return;
	}

	free(ptr);*/
}

// *************************************************************************
// *							Brush_Create							   *
// *************************************************************************
Brush* CX_Brush::Brush_Create(int Type, const FaceList* fl, const BrushList* BList)
{
	Brush* pBrush;

	pBrush = (Brush*)Ram_Allocate(sizeof(Brush), "Brush_Create");
	if (pBrush != NULL)
	{
		pBrush->Prev = NULL;
		pBrush->Next = NULL;
		pBrush->ModelId = 0;
		pBrush->GroupId = 0;
		pBrush->HullSize = 1.0f;
		pBrush->Color = 0;
		strcpy(pBrush->Name, "NoName");
		pBrush->Type = Type;
		pBrush->Centre_Marker = 0;
		pBrush->Has_Been_Cut = 0;
		pBrush->Last_Rotation = { 0, 0, 0 };

		switch (Type)
		{
		case	BRUSH_MULTI:
			assert(fl == NULL);
			assert(BList);

			pBrush->Faces = NULL;
			pBrush->BList = (BrushList*)BList;
			pBrush->Flags = BRUSH_SOLID;
			//BrushList_GetBounds(BList, &pBrush->BoundingBox);
			break;

		case	BRUSH_LEAF:
		case	BRUSH_CSG:
			assert(fl);
			assert(BList == NULL);	//shouldn't create leaf from multiple

			pBrush->Faces = (FaceList*)fl;
			pBrush->BList = NULL;
			pBrush->Flags = BRUSH_SOLID;
			//App->CL_X_FaceList->FaceList_GetBounds(fl, &pBrush->BoundingBox);
			break;

		default:
			assert(0);
		}
	}

	return pBrush;
}

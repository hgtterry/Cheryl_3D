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

#include "CX_FaceList.h"

// *************************************************************************
// *							Brush_Create							   *
// *************************************************************************
Brush* CX_Brush::Brush_Create(int Type, const FaceList* fl, const BrushList* BList)
{
	auto p_FaceList = CX_FaceList();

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
			BrushList_GetBounds(BList, &pBrush->BoundingBox);
			break;

		case	BRUSH_LEAF:
		case	BRUSH_CSG:
			assert(fl);
			assert(BList == NULL);	//shouldn't create leaf from multiple

			pBrush->Faces = (FaceList*)fl;
			pBrush->BList = NULL;
			pBrush->Flags = BRUSH_SOLID;
			p_FaceList.FaceList_GetBounds(fl, &pBrush->BoundingBox);
			break;

		default:
			assert(0);
		}
	}

	return pBrush;
}

// *************************************************************************
// *							BrushList_Create						   *
// *************************************************************************
BrushList* CX_Brush::BrushList_Create(void)
{
	BrushList* pList;

	pList = (BrushList*)Ram_Allocate(sizeof(BrushList), "BrushList_Create");
	if (pList != NULL)
	{
		pList->First = NULL;
		pList->Last = NULL;
	}
	return pList;
}

// *************************************************************************
// *						BrushList_GetBounds							   *
// *************************************************************************
void CX_Brush::BrushList_GetBounds(const BrushList* BList, Box3d* pBounds)
{
	auto p_Box = CX_Box();

	Box3d	Bounds;
	Box3d	BrushBounds;
	Brush* b;

	assert(BList != NULL);
	assert(pBounds != NULL);

	b = BList->First;
	Brush_Bound(b);
	Bounds = b->BoundingBox;

	for (; b; b = b->Next)
	{
		Brush_Bound(b);
		BrushBounds = b->BoundingBox;

		p_Box.Box3d_Union(&Bounds, &BrushBounds, &Bounds);
	}
	*pBounds = Bounds;
}

#include "CX_FaceList.h"
// *************************************************************************
// *							Brush_Bound								   *
// *************************************************************************
void CX_Brush::Brush_Bound(Brush* b)
{
	auto p_Box = CX_Box();
	auto p_FaceList = CX_FaceList();
	assert(b);

	p_Box.Box3d_SetBogusBounds(&b->BoundingBox);

	if (b->Type == BRUSH_MULTI)
	{
		BrushList_GetBounds(b->BList, &b->BoundingBox);
	}
	else
	{
		p_FaceList.FaceList_GetBounds(b->Faces, &b->BoundingBox);
	}
}

// *************************************************************************
// *						BrushList_Append							   *
// *************************************************************************
void CX_Brush::BrushList_Append(BrushList* pList, Brush* pBrush)
{
	if (pList->First == NULL)
	{
		pList->First = pBrush;
		pList->Last = pBrush;
		pBrush->Next = NULL;
		pBrush->Prev = NULL;
	}
	else
	{
		pBrush->Next = NULL;			// it's the end of the list
		pBrush->Prev = pList->Last;		// point back to previous end
		pList->Last->Next = pBrush;		// previous end points to me
		pList->Last = pBrush;			// and we're now the list end
	}
}

// *************************************************************************
// *						BrushList_Remove							   *
// *************************************************************************
void CX_Brush::BrushList_Remove(BrushList* pList, Brush* pBrush)
{
	Brush* pPrev;
	Brush* pNext;

	pPrev = pBrush->Prev;
	pNext = pBrush->Next;

	pBrush->Prev = NULL;
	pBrush->Next = NULL;

	if (pPrev != NULL)
	{
		pPrev->Next = pNext;
	}
	if (pNext != NULL)
	{
		pNext->Prev = pPrev;
	}

	if (pList->First == pBrush)
	{
		assert(pPrev == NULL);
		pList->First = pNext;
	}

	if (pList->Last == pBrush)
	{
		assert(pNext == NULL);
		pList->Last = pPrev;
	}
}


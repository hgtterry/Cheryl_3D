#pragma once

enum BrushTypeFlags
{
	BRUSH_MULTI = 0x0001,
	BRUSH_LEAF = 0x0002,
	BRUSH_CSG = 0x0004
};

class CX_Brush
{
public:
	CX_Brush(void);
	~CX_Brush(void);

	void* Ram_Allocate(size_t size, const char* Description);
	void Ram_Free(void* ptr);

	BrushList* BrushList_Create(void);

	Brush* Brush_Create(int Type, const FaceList* fl, const BrushList* BList);
	void BrushList_GetBounds(const BrushList* BList, Box3d* pBounds);
	void Brush_Bound(Brush* b);

	void BrushList_Append(BrushList* pList, Brush* pBrush);
	void BrushList_Remove(BrushList* pList, Brush* pBrush);

};


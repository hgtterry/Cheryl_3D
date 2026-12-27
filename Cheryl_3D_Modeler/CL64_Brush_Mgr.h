#pragma once

#include "Structs.h"

typedef struct tag_Level Level;

class CL64_Brush_Mgr
{
public:
	CL64_Brush_Mgr();
	~CL64_Brush_Mgr();

	void Init_Brush_System();
	Level* Level_Create();

	void RemoveBrush(Brush* pBrush);
	void Create_Brush_Test();
	int Get_Brush_Count(void);
	Brush* Get_Brush_ByIndex(int Index);
	signed int Brush_IsMulti(const Brush* b);
	signed int	BrushList_EnumLeafBrushes(const BrushList* pList, void* pVoid, BrushList_CB	CallBack);

	void Level_AppendBrush(Brush* pBrush);
	void UpdateAllViews(int Update_Mode);
	void Redraw_Grid_Views();
	void Update3DView();

	char LastTemplateTypeName[MAX_PATH];

	Brush* CurBrush;
	Brush* Model_Brush;
	Level* Current_Level;
};


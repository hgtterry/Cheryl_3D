#pragma once
class CX_Face
{
public:
	CX_Face(void);
	~CX_Face(void);

	void* Ram_Allocate(size_t size, const char* Description);
	void Ram_Free(void* ptr);

	void Face_SetVisible(Face* f, const signed int bState);
	Face* Face_Create(int NumPnts, const T_Vec3* pnts, int DibId);
	void Face_SetTextureDibId(Face* f, const int Dib);
	void Face_InitTexInfo(TexInfo* t, T_Vec3 const* pNormal);
	void Face_InitFaceAngle(TexInfo* t, T_Vec3 const* pNormal);
	void Face_SetTexturePos(Face* f);
	signed int Face_SetPlaneFromFace(Face* f);
	void Face_SetTexInfoPlane(TexInfo* t, T_Vec3 const* pNormal);
	void Face_GetBounds(const Face* f, Box3d* b);
};


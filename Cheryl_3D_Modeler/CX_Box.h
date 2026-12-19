#pragma once

struct tag_Box3d
{
	T_Vec3 Min;
	T_Vec3 Max;
};

typedef struct tag_Box3d Box3d;

class CX_Box
{
public:
	CX_Box(void);
	~CX_Box(void);

	void Box3d_Set(Box3d* b, float x1, float y1, float z1, float x2, float y2, float z2);
};


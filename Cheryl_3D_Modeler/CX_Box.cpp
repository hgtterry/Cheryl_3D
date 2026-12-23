#include "pch.h"
#include "CL64_App.h"
#include "CX_Box.h"

#define max(a,b) (((a) > (b)) ? (a) : (b))
#define min(a,b) (((a) < (b)) ? (a) : (b))

CX_Box::CX_Box(void)
{
}

CX_Box::~CX_Box(void)
{
}

// *************************************************************************
// *				Box3d_Set:- Terry and Hazel Flanigan 2026     	 	   *
// *************************************************************************
void CX_Box::Box3d_Set(Box3d* b, float x1, float y1, float z1, float x2, float y2, float z2)
{
	App->CL_X_Maths->Vector3_Set(&b->Min, min(x1, x2), min(y1, y2), min(z1, z2));
	App->CL_X_Maths->Vector3_Set(&b->Max, max(x1, x2), max(y1, y2), max(z1, z2));
}

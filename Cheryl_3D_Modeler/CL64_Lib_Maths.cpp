#include "pch.h"
#include "CL64_Lib_Maths.h"

CL64_Lib_Maths::CL64_Lib_Maths()
{
}

CL64_Lib_Maths::~CL64_Lib_Maths()
{
}

// *************************************************************************
// *							Vector3_Copy						 	   *
// *************************************************************************
void CL64_Lib_Maths::Vector3_Copy(const T_Vec3* VSrc, T_Vec3* VDst)
{
	*VDst = *VSrc;
}

// *************************************************************************
// *								Vector3_Add						 	   *
// *************************************************************************
void CL64_Lib_Maths::Vector3_Add(const T_Vec3* V1, const T_Vec3* V2, T_Vec3* V1PlusV2)
{
	V1PlusV2->x = V1->x + V2->x;
	V1PlusV2->y = V1->y + V2->y;
	V1PlusV2->z = V1->z + V2->z;
}

// *************************************************************************
// *							Vector3_Set								   *
// *************************************************************************
void CL64_Lib_Maths::Vector3_Set(T_Vec3* V, float X, float Y, float Z)
{
	V->x = X;
	V->y = Y;
	V->z = Z;
}

// *************************************************************************
// *							Vector3_Scale						 	   *
// *************************************************************************
void CL64_Lib_Maths::Vector3_Scale(const T_Vec3* VSrc, float Scale, T_Vec3* VDst)
{
	VDst->x = VSrc->x * Scale;
	VDst->y = VSrc->y * Scale;
	VDst->z = VSrc->z * Scale;
}

// *************************************************************************
// *							Vector3_Normalize					 	   *
// *************************************************************************
float CL64_Lib_Maths::Vector3_Normalize(T_Vec3* V1)
{
	float OneOverDist;
	float Dist;

	Dist = (float)sqrt(Vector3_DotProduct(V1, V1));

	if (Dist == 0.0)
		return 0.0f;
	OneOverDist = 1.0f / Dist;

	V1->x *= OneOverDist;
	V1->y *= OneOverDist;
	V1->z *= OneOverDist;

	return Dist;
}

// *************************************************************************
// *						Vector3_DotProduct						 	   *
// *************************************************************************
float CL64_Lib_Maths::Vector3_DotProduct(const T_Vec3* V1, const T_Vec3* V2)
{
	return(V1->x * V2->x + V1->y * V2->y + V1->z * V2->z);
}

// *************************************************************************
// *						Vector3_Subtract							   *
// *************************************************************************
void CL64_Lib_Maths::Vector3_Subtract(const T_Vec3* V1, const T_Vec3* V2, T_Vec3* V1MinusV2)
{
	if (V1MinusV2 == NULL)
	{
		return;
	}

	V1MinusV2->x = V1->x - V2->x;
	V1MinusV2->y = V1->y - V2->y;
	V1MinusV2->z = V1->z - V2->z;
}

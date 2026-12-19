#pragma once

typedef struct
{
	float x, y, z;
} T_Vec3;

class CL64_Lib_Maths
{
public:
	CL64_Lib_Maths();
	~CL64_Lib_Maths();

	void Vector3_Copy(const T_Vec3* VSrc, T_Vec3* VDst);
	void Vector3_Add(const T_Vec3* V1, const T_Vec3* V2, T_Vec3* V1PlusV2);
	void Vector3_Set(T_Vec3* V, float X, float Y, float Z);
	void Vector3_Scale(const T_Vec3* VSrc, float Scale, T_Vec3* VDst);
	float Vector3_Normalize(T_Vec3* V1);
	float Vector3_DotProduct(const T_Vec3* V1, const T_Vec3* V2);
	void Vector3_Subtract(const T_Vec3* V1, const T_Vec3* V2, T_Vec3* V1MinusV2);

};


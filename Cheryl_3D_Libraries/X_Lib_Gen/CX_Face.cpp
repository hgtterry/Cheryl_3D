#include "pch.h"
#include "structs.h"
#include "CX_Face.h"

const T_Vec3 VecOrigin = { 0.0f, 0.0f, 0.0f };

#define	VCOMPARE_EPSILON			(0.00001f)

CX_Face::CX_Face(void)
{
}

CX_Face::~CX_Face(void)
{
}

// *************************************************************************
// *				Ram_Allocate:- Terry Mo and Hazel 2026				   *
// *************************************************************************
void* CX_Face::Ram_Allocate(size_t size, const char* Description)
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
void CX_Face::Ram_Free(void* ptr)
{
	/*if (ptr == NULL)
	{
		return;
	}

	free(ptr);*/
}

// *************************************************************************
// *							Face_SetVisible							   *
// *************************************************************************
void CX_Face::Face_SetVisible(Face* f, const signed int bState)
{
	f->Flags = (bState) ? (f->Flags | FACE_VISIBLE) : (f->Flags & ~FACE_VISIBLE);
}

// *************************************************************************
// *							Face_Create								   *
// *************************************************************************
Face* CX_Face::Face_Create(int NumPnts, const T_Vec3* pnts, int DibId)
{
	Face* f = nullptr;

	f = (Face*)Ram_Allocate(sizeof(Face), "Face_Create");
	if (f)
	{
		memset(f, 0, sizeof(Face));

		f->NumPoints = NumPnts;
		f->Selected = 0;
		f->Real_Brush_Face_Index = -1;
		f->Cut_Brush_Index = 0; // TODO does this need to be -1
		f->Inwards_Faces = false;

		strcpy(f->Brush_Name, "No_Brush");
		Face_SetVisible(f, true);

		f->Points = (T_Vec3*)Ram_Allocate(sizeof(T_Vec3) * NumPnts, "Face_Points");
		if (f->Points)
		{
			memcpy(f->Points, pnts, sizeof(Ogre::Vector3) * NumPnts);

			if (Face_SetPlaneFromFace(f))
			{
				Face_InitTexInfo(&f->Tex, &f->Face_Plane.Normal);
				Face_SetTextureDibId(f, DibId);
				Face_SetTexturePos(f);
			}
			else
			{
				Ram_Free(f->Points); //hgtterry Debug
				Ram_Free(f);
				f = nullptr;
			}
		}
		else
		{
			Ram_Free(f);
			f = nullptr;
		}
	}

	return	f;
}

// *************************************************************************
// *						Face_SetTexturePos							   *
// *************************************************************************
void CX_Face::Face_SetTexturePos(Face* f)
{
	auto Maths_Lib = CL64_Lib_Maths();
	//	Face_GetCenter (f, &f->Tex.Pos);
	Maths_Lib.Vector3_Clear(&f->Tex.Pos);
	f->Tex.DirtyFlag = true;
}

// *************************************************************************
// *						Face_InitTexInfo							   *
// *************************************************************************
void CX_Face::Face_SetTextureDibId(Face* f, const int Dib)
{
	assert(f != NULL);

	f->Tex.Dib = Dib;
}

// *************************************************************************
// *						Face_InitTexInfo							   *
// *************************************************************************
void CX_Face::Face_InitTexInfo(TexInfo* t, T_Vec3 const* pNormal)
{
	auto Maths_Lib = CL64_Lib_Maths();

	t->Name[0] = '\0';
	t->xScale = 0.50f;
	t->yScale = 0.50f;
	t->xShift = 0;
	t->yShift = 0;
	t->Rotate = 0.0f;
	t->Dib = 10;
	t->DirtyFlag = false;
	t->txSize = 0;
	t->tySize = 0;

	Maths_Lib.Vector3_Clear(&t->Pos);
	Face_SetTexInfoPlane(t, pNormal);
	Face_InitFaceAngle(t, pNormal);
}

// *************************************************************************
// *						Face_InitFaceAngle							   *
// *************************************************************************
void CX_Face::Face_InitFaceAngle(TexInfo* t, T_Vec3 const* pNormal)
{
	auto Maths_Lib = CL64_Lib_Maths();

	T_Vec3 VecDest;
	T_Vec3 VecAxis;
	float cosv, Theta;
	T_Vec3		PosNormal;

	PosNormal = *pNormal;

	if (fabs(pNormal->x) > fabs(pNormal->y))
	{
		if (fabs(pNormal->x) > fabs(pNormal->z))
		{
			if (pNormal->x > 0)
				Maths_Lib.Vector3_Inverse(&PosNormal);
		}
		else
		{
			if (pNormal->z > 0)
				Maths_Lib.Vector3_Inverse(&PosNormal);
		}

	}
	else
	{
		if (fabs(pNormal->y) > fabs(pNormal->z))
		{
			if (pNormal->y > 0)
				Maths_Lib.Vector3_Inverse(&PosNormal);
		}
		else
		{
			if (pNormal->z > 0)
				Maths_Lib.Vector3_Inverse(&PosNormal);
		}
	}

	// Create rotation matrix that will put this face into the X,Y plane.
	Maths_Lib.Vector3_Set(&VecDest, 0.0f, 0.0f, 1.0f);
	Maths_Lib.Vector3_CrossProduct(&VecDest, &PosNormal, &VecAxis);
	cosv = Maths_Lib.Vector3_DotProduct(&VecDest, &PosNormal);
	if (cosv > 1.0f)
	{
		cosv = 1.0f;
	}

	Theta = (float)acos(cosv);

	if (Maths_Lib.Vector3_Normalize(&VecAxis) == 0.0f)
	{
		// If the resulting vector is 0 length, 
		// then a rotation about X will put us where we need to be.
		Maths_Lib.XForm3d_SetIdentity(&t->XfmFaceAngle);
		Maths_Lib.XForm3d_RotateX(&t->XfmFaceAngle, -Theta);
	}
	else
	{
		Ogre::Quaternion QRot;

		Maths_Lib.Quaternion_SetFromAxisAngle(&QRot, &VecAxis, -Theta);
		Maths_Lib.Quaternion_ToMatrix(&QRot, &t->XfmFaceAngle);
	}
}

// *************************************************************************
// *						Face_SetPlaneFromFace						   *
// *************************************************************************
signed int CX_Face::Face_SetPlaneFromFace(Face* f)
{
	auto Maths_Lib = CL64_Lib_Maths();

	int		i;
	T_Vec3 v1, v2;

	assert(f != NULL);

	//catches colinear points now
	for (i = 0; i < f->NumPoints; i++)
	{
		//gen a plane normal from the cross of edge vectors
		Maths_Lib.Vector3_Subtract(&f->Points[i], &f->Points[(i + 1) % f->NumPoints], &v1);
		Maths_Lib.Vector3_Subtract(&f->Points[(i + 2) % f->NumPoints], &f->Points[(i + 1) % f->NumPoints], &v2);
		Maths_Lib.Vector3_CrossProduct(&v1, &v2, &f->Face_Plane.Normal);

		if (!Maths_Lib.Vector3_Compare(&f->Face_Plane.Normal, &VecOrigin, VCOMPARE_EPSILON))
		{
			break;
		}

		//try the next three if there are three
	}
	if (i >= f->NumPoints)
	{
		return	false;
	}

	Maths_Lib.Vector3_Normalize(&f->Face_Plane.Normal);
	f->Face_Plane.Dist = Maths_Lib.Vector3_DotProduct(&f->Points[1], &f->Face_Plane.Normal);

	Face_SetTexInfoPlane(&f->Tex, &f->Face_Plane.Normal);
	return	true;
}

// *************************************************************************
// *						Face_SetTexInfoPlane						   *
// *************************************************************************
void CX_Face::Face_SetTexInfoPlane(TexInfo* t, T_Vec3 const* pNormal)
{
	t->VecNormal = *pNormal;

	t->DirtyFlag = true;
}

// *************************************************************************
// *						Face_GetBounds								   *
// *************************************************************************
void CX_Face::Face_GetBounds(const Face* f, Box3d* b)
{
	auto p_Box = CX_Box();

	int i;

	assert(f != NULL);
	assert(b != NULL);

	p_Box.Box3d_SetBogusBounds(b);
	for (i = 0; i < f->NumPoints; i++)
	{
		p_Box.Box3d_AddPoint(b, f->Points[i].x, f->Points[i].y, f->Points[i].z);
	}
}
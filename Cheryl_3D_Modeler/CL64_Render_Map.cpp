/*
Copyright (c) 2024 - 2027 HGT_Software W.T.Flanigan H.C.Flanigan

Cheryl 3D Modeler

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in
all copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
THE SOFTWARE.
*/

#include "pch.h"
#include "CL64_App.h"
#include "CL64_Render_Map.h"

CL64_Render_Map::CL64_Render_Map(void)
{
}

CL64_Render_Map::~CL64_Render_Map(void)
{
}

static const T_Vec3	VecOrigin = { 0.0f, 0.0f, 0.0f };

#define PI2				((geFloat)(2.0f * (M_PI)))
#define ONE_OVER_2PI	((geFloat)(1.0f/(PI2)))
#define Units_Round(n) ((int)Units_FRound((n)))
#define Units_Trunc(n) ((int)(n))
#define Units_FRound(n)	((float)floor((n)+0.5f))
#define	VectorToSUB(a, b) (*((((float *)(&a))) + (b)))

#pragma warning(disable : 6385)

// *************************************************************************
// *	  					Render_Grid_FromSize						   *
// *************************************************************************
void CL64_Render_Map::Render_Grid_FromSize(ViewVars* cv, int Interval, HDC hDC, RECT Rect)
{
	auto& m_Maths = App->CL_X_Maths; // Maths Library

	cv->Width = Rect.right;
	cv->Height = Rect.bottom;

	T_Vec3 ystep, xstep, Delt, Delt2;
	static int axidx[3][2] = { 2, 1, 0, 2, 0, 1 };
	
	int inidx = (cv->ViewType >> 3) & 0x3;

	int xaxis = axidx[inidx][0];
	int yaxis = axidx[inidx][1];

	Render_ViewToWorld(cv, Units_Round(-Interval), Units_Round(-Interval), &Delt);
	Render_ViewToWorld(cv, Units_Round(cv->Width + Interval), Units_Round(cv->Height + Interval), &Delt2);

	Box3d ViewBox;
	App->CL_X_Box->Box3d_Set(&ViewBox, Delt.x, Delt.y, Delt.z, Delt2.x, Delt2.y, Delt2.z);

	VectorToSUB(ViewBox.Min, inidx) = -FLT_MAX;
	VectorToSUB(ViewBox.Max, inidx) = FLT_MAX;

	// Adjust the bounding box to the nearest grid lines
	float gsinv = 1.0f / (float)Interval;
	for (int i = 0; i < 3; i++)
	{
		VectorToSUB(ViewBox.Min, i) = (float)((int)(VectorToSUB(ViewBox.Min, i) * gsinv)) * Interval;
		VectorToSUB(ViewBox.Max, i) = (float)((int)(VectorToSUB(ViewBox.Max, i) * gsinv)) * Interval;
	}

	// Initialize step vectors for grid lines
	m_Maths->Vector3_Copy(&VecOrigin, &xstep);
	m_Maths->Vector3_Copy(&VecOrigin, &ystep);
	VectorToSUB(ystep, yaxis) = static_cast<float>(Interval);
	VectorToSUB(xstep, xaxis) = static_cast<float>(Interval);

	POINT sp{ 0, 0 };

	//                                                 Draw horizontal lines
	m_Maths->Vector3_Copy(&ViewBox.Min, &Delt);
	m_Maths->Vector3_Copy(&ViewBox.Min, &Delt2);
	VectorToSUB(Delt2, xaxis) = VectorToSUB(ViewBox.Max, xaxis);
	int cnt_horiz = Units_Round((VectorToSUB(ViewBox.Max, yaxis) - VectorToSUB(ViewBox.Min, yaxis)) * gsinv);

	for (int count = 0; count < cnt_horiz; count++)
	{
		sp = App->CL_Render_Map->Render_OrthoWorldToView(cv, &Delt);
		MoveToEx(hDC, 0, sp.y, NULL);

		sp = App->CL_Render_Map->Render_OrthoWorldToView(cv, &Delt2);
		LineTo(hDC, cv->Width, sp.y);

		m_Maths->Vector3_Add(&Delt, &ystep, &Delt);
		m_Maths->Vector3_Add(&Delt2, &ystep, &Delt2);
		
	}

	//Sleep(100);
	//                                                 Draw vertical lines
	m_Maths->Vector3_Copy(&ViewBox.Min, &Delt);
	m_Maths->Vector3_Copy(&ViewBox.Min, &Delt2);
	VectorToSUB(Delt2, yaxis) = VectorToSUB(ViewBox.Max, yaxis);
	int cnt_vert = Units_Round((VectorToSUB(ViewBox.Max, xaxis) - VectorToSUB(ViewBox.Min, xaxis)) * gsinv);

	for (int count = 0; count < cnt_vert; count++)
	{
		sp = Render_OrthoWorldToView(cv, &Delt);
		MoveToEx(hDC, sp.x, 0, NULL);

		sp = Render_OrthoWorldToView(cv, &Delt2);
		LineTo(hDC, sp.x, cv->Height);

		m_Maths->Vector3_Add(&Delt, &xstep, &Delt);
		m_Maths->Vector3_Add(&Delt2, &xstep, &Delt2);
	}
}

// *************************************************************************
// *						Render_ViewToWorld							   *
// *************************************************************************
void CL64_Render_Map::Render_ViewToWorld(const ViewVars* cv, const int x, const int y, T_Vec3* wp)
{
	float	ZoomInv = 1.0f / cv->ZoomFactor;

	switch (cv->ViewType)
	{
	case TOP_LEFT_VIEW:
	{
		App->CL_X_Maths->Vector3_Set(wp, (x - cv->XCenter), 0.0f, (y - cv->YCenter));
		App->CL_X_Maths->Vector3_Scale(wp, ZoomInv, wp);
		App->CL_X_Maths->Vector3_Add(wp, &cv->CamPos, wp);
		break;
	}
	case BOTTOM_LEFT_VIEW:
	{

		App->CL_X_Maths->Vector3_Set(wp, (x - cv->XCenter), -(y - cv->YCenter), 0.0f);
		App->CL_X_Maths->Vector3_Scale(wp, ZoomInv, wp);
		App->CL_X_Maths->Vector3_Add(wp, &cv->CamPos, wp);
		break;
	}
	case TOP_RIGHT_VIEW:
	{
		App->CL_X_Maths->Vector3_Set(wp, 0.0f, -(y - cv->YCenter), (x - cv->XCenter));
		App->CL_X_Maths->Vector3_Scale(wp, ZoomInv, wp);
		App->CL_X_Maths->Vector3_Add(wp, &cv->CamPos, wp);
		break;
	}
	default:
	{
		App->CL_X_Maths->Vector3_Set
		(
			wp,
			-(x - cv->XCenter) * (cv->MaxScreenScaleInv),
			-(y - cv->YCenter) * (cv->MaxScreenScaleInv),
			1.0f
		);

		//App->CL_X_Maths->Vector3_Normalize(wp);

		break;
	}

	App->CL_X_Maths->Vector3_Normalize(wp);

	}
}

// *************************************************************************
// *	  			Render_OrthoWorldToView								   *
// *************************************************************************
POINT CL64_Render_Map::Render_OrthoWorldToView(const ViewVars* cv, T_Vec3 const* wp)
{
	POINT	sc = { 0, 0 };
	T_Vec3 ptView;

	switch (cv->ViewType)
	{
	case TOP_LEFT_VIEW:
	{
		App->CL_X_Maths->Vector3_Subtract(wp, &cv->CamPos, &ptView);
		App->CL_X_Maths->Vector3_Scale(&ptView, cv->ZoomFactor, &ptView);

		sc.x = (int)(cv->XCenter + ptView.x);
		sc.y = (int)(cv->YCenter + ptView.z);
		break;
	}
	case BOTTOM_LEFT_VIEW:
	{
		App->CL_X_Maths->Vector3_Subtract(wp, &cv->CamPos, &ptView);
		App->CL_X_Maths->Vector3_Scale(&ptView, cv->ZoomFactor, &ptView);

		sc.x = (int)(cv->XCenter + ptView.x);
		sc.y = (int)(cv->YCenter - ptView.y);
		break;
	}
	case TOP_RIGHT_VIEW:
	{
		App->CL_X_Maths->Vector3_Subtract(wp, &cv->CamPos, &ptView);
		App->CL_X_Maths->Vector3_Scale(&ptView, cv->ZoomFactor, &ptView);

		sc.x = (int)(cv->XCenter + ptView.z);
		sc.y = (int)(cv->YCenter - ptView.y);
		break;
	}
	default:

		break;
	}

	return sc;
}
